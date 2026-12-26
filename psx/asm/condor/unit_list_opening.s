# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A8D08 RunFortUnitList
# WHAT IT DOES: Lays the units at one place out side by side and lets the player choose one.
# HOW: Up to seven units stand in one row, more in rows of seven. The list is moved so that it stays in the view. Each
#      unit keeps its place and turn and gets a step to its place in the list. Then the frames of the battle are run
#      from here until the list is closed.
# Entry: nothing; found_fort_units holds the units. Exit: fort_list_answer is 1 when a unit was chosen and 2 when not.
.section .text.RunFortUnitList, "ax", @progbits
.globl RunFortUnitList
RunFortUnitList:
    addiu $sp, $sp, -0x20
    lui $t4, %hi(fort_list)
    addiu $t4, $t4, %lo(fort_list)
    lui $a1, %hi(found_fort_unit_count)
    lhu $a1, %lo(found_fort_unit_count)($a1)
    lui $t5, %hi(found_fort_units)
    addiu $t5, $t5, %lo(found_fort_units)
    sw $ra, 0x18($sp)
    lui $at, %hi(fort_list_closed)
    sh $zero, %lo(fort_list_closed)($at)
    lui $at, %hi(fort_list_answer)
    sh $zero, %lo(fort_list_answer)($at)
    lui $at, %hi(fort_list_choice)
    sh $zero, %lo(fort_list_choice)($at)
    sll $v1, $a1, 16
    sra $a0, $v1, 16
    slti $v0, $a0, 0x8
    lui $at, %hi(fort_list_count)
    sh $a1, %lo(fort_list_count)($at)
    bne $v0, $zero, .L800A8D98
     lui $v0, 0x9249
    ori $v0, $v0, 0x2493
    mult $a0, $v0
    ori $a2, $zero, 0x60
    ori $v0, $zero, 0x100
    sra $v1, $v1, 31
    lui $at, %hi(fort_list_width)
    sh $v0, %lo(fort_list_width)($at)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    j .L800A8DD8
     addiu $v0, $v0, 0x30
.L800A8D98:
    srl $v0, $v1, 31
    addu $v0, $a0, $v0
    sra $v0, $v0, 1
    sll $a3, $v0, 5
    sll $v1, $a0, 5
    addiu $v0, $v1, 0x20
    lui $at, %hi(fort_list_width)
    sh $v0, %lo(fort_list_width)($at)
    andi $v0, $a1, 0x1
    bne $v0, $zero, .L800A8DD4
     addu $a2, $a3, $zero
    addiu $a2, $a3, -0x10
    addiu $v0, $v1, 0x10
    lui $at, %hi(fort_list_width)
    sh $v0, %lo(fort_list_width)($at)
.L800A8DD4:
    ori $v0, $zero, 0x30
.L800A8DD8:
    lui $at, %hi(fort_list_height)
    sh $v0, %lo(fort_list_height)($at)
    lui $v1, %hi(fort_cursor_mode)
    lw $v1, %lo(fort_cursor_mode)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A8E0C
     nop
    lui $a1, %hi(fort_cursor)
    lhu $a1, %lo(fort_cursor)($a1)
    lui $t1, %hi(D_8012C3A6)
    lhu $t1, %lo(D_8012C3A6)($t1)
    j .L800A8E20
     sll $v0, $a1, 16
.L800A8E0C:
    lui $a1, %hi(fort_target)
    lhu $a1, %lo(fort_target)($a1)
    lui $t1, %hi(D_8012C3AE)
    lhu $t1, %lo(D_8012C3AE)($t1)
    sll $v0, $a1, 16
.L800A8E20:
    lui $a0, %hi(fort_view_x)
    lhu $a0, %lo(fort_view_x)($a0)
    sra $t0, $v0, 16
    sll $v1, $a2, 16
    sra $v1, $v1, 16
    subu $v0, $t0, $a0
    subu $v0, $v0, $v1
    slti $v0, $v0, 0x41
    beq $v0, $zero, .L800A8E50
     addu $v0, $a2, $a0
    j .L800A8E88
     addiu $a1, $v0, 0x40
.L800A8E50:
    lui $v0, %hi(fort_list_width)
    lh $v0, %lo(fort_list_width)($v0)
    nop
    addu $a3, $v0, $zero
    addu $v0, $t0, $v0
    subu $v0, $v0, $a0
    subu $v0, $v0, $v1
    slti $v0, $v0, 0x110
    bne $v0, $zero, .L800A8E8C
     addiu $v0, $a2, 0x100
    addiu $v0, $a0, 0x140
    subu $v0, $v0, $a3
    addu $v0, $a2, $v0
    addiu $a1, $v0, -0x8
.L800A8E88:
    addiu $v0, $a2, 0x100
.L800A8E8C:
    subu $t0, $a1, $v0
    addiu $t3, $t1, -0x1F0
    addu $t2, $zero, $zero
    subu $v0, $a1, $a2
    addiu $v0, $v0, -0x10
    lui $at, %hi(fort_list_x)
    sh $v0, %lo(fort_list_x)($at)
    addiu $v0, $t1, -0x10
    lui $at, %hi(fort_list_y)
    sh $v0, %lo(fort_list_y)($at)
    lui $v0, %hi(fort_list_count)
    lh $v0, %lo(fort_list_count)($v0)
    nop
    blez $v0, .L800A91F0
     addu $t7, $t0, $zero
    ori $t1, $zero, 0x1
    ori $t6, $zero, 0x100
    addiu $a1, $t4, 0x12
.L800A8ED4:
    lw $a3, 0x0($t5)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $a3, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    sra $a0, $v0, 3
    bne $a0, $v1, .L800A8F1C
     nop
    lui $at, %hi(fort_list_choice)
    sh $t2, %lo(fort_list_choice)($at)
.L800A8F1C:
    lhu $v0, 0x50($a3)
    nop
    sh $v0, -0xA($a1)
    sh $v0, 0x0($t4)
    lhu $v0, 0x52($a3)
    nop
    sh $v0, -0x8($a1)
    sh $v0, -0x10($a1)
    lhu $v0, 0x54($a3)
    nop
    sh $v0, -0x6($a1)
    sh $v0, -0xE($a1)
    lw $v0, 0x0($t5)
    sh $a0, 0xC($a1)
    sw $v0, 0x6($a1)
    lhu $v0, 0x62($a3)
    nop
    sh $v0, 0xE($a1)
    lhu $v0, 0x34($a3)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    sh $v0, 0x10($a1)
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    addiu $v0, $v0, 0x100
    lh $v1, 0x48($a3)
    lh $a0, 0x4A($a3)
    subu $v1, $v0, $v1
    sll $v0, $t3, 16
    sra $v0, $v0, 16
    lui $at, %hi(fort_walk_left_x)
    sw $v1, %lo(fort_walk_left_x)($at)
    bgez $v1, .L800A8FD0
     addiu $a2, $v0, 0x200
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_goes_left)
    sw $t1, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800A8FD0:
    subu $v0, $a2, $a0
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
    bgez $v0, .L800A8FF4
     subu $v0, $zero, $v0
    lui $at, %hi(fort_walk_goes_up)
    sw $t1, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800A8FF4:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A9094
     sll $v0, $a0, 8
    lui $at, %hi(fort_step_x)
    sw $t6, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800A9038
     nop
    lui $at, %hi(fort_step_y)
    sw $t1, %lo(fort_step_y)($at)
    j .L800A9070
     nop
.L800A9038:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A9048
     nop
    break 7
.L800A9048:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A9060
     lui $at, 0x8000
    bne $v0, $at, .L800A9060
     nop
    break 6
.L800A9060:
    mflo $v0
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800A9070:
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800A9108
     nop
    lui $at, %hi(fort_step_y)
    sw $t1, %lo(fort_step_y)($at)
    j .L800A9108
     nop
.L800A9094:
    lui $at, %hi(fort_step_y)
    sw $t6, %lo(fort_step_y)($at)
    bne $v0, $zero, .L800A90B4
     nop
    lui $at, %hi(fort_step_x)
    sw $t1, %lo(fort_step_x)($at)
    j .L800A90EC
     nop
.L800A90B4:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A90C4
     nop
    break 7
.L800A90C4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A90DC
     lui $at, 0x8000
    bne $v0, $at, .L800A90DC
     nop
    break 6
.L800A90DC:
    mflo $v0
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800A90EC:
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800A9108
     nop
    lui $at, %hi(fort_step_x)
    sw $t1, %lo(fort_step_x)($at)
.L800A9108:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800A9134
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800A9134:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800A9160
     nop
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800A9160:
    lui $v1, %hi(fort_step_x)
    lhu $v1, %lo(fort_step_x)($v1)
    lui $a0, %hi(fort_step_y)
    lhu $a0, %lo(fort_step_y)($a0)
    sb $zero, 0x17($a1)
    sb $zero, 0x16($a1)
    lui $v0, %hi(fort_camera_distance)
    lhu $v0, %lo(fort_camera_distance)($v0)
    sh $t0, -0x2($a1)
    addiu $t0, $t0, 0x20
    sh $t3, 0x0($a1)
    addiu $v0, $v0, -0x50
    sh $v1, 0x12($a1)
    sh $a0, 0x14($a1)
    sh $v0, 0x54($a3)
    sll $v0, $t2, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L800A91BC
     sh $zero, 0x62($a3)
    ori $v0, $zero, 0xD
    bne $v1, $v0, .L800A91C4
     nop
.L800A91BC:
    addu $t0, $t7, $zero
    addiu $t3, $t3, 0x20
.L800A91C4:
    addiu $a1, $a1, 0x2C
    addiu $t4, $t4, 0x2C
    addiu $v0, $t2, 0x1
    addu $t2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(fort_list_count)
    lh $v1, %lo(fort_list_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A8ED4
     addiu $t5, $t5, 0x8
.L800A91F0:
    ori $v0, $zero, 0xF
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    ori $a1, $zero, 0x1
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $a1, %lo(fort_paused)($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80121EF0)
    addiu $at, $at, %lo(D_80121EF0)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x51
    bne $v0, $zero, .L800A9264
     ori $v0, $zero, 0x3
    lui $at, %hi(last_fort_fade)
    sh $a1, %lo(last_fort_fade)($at)
    j .L800A926C
     nop
.L800A9264:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
.L800A926C:
    lui $a0, %hi(chosen_fort_unit)
    lhu $a0, %lo(chosen_fort_unit)($a0)
    lui $v1, %hi(fort_list_choice)
    lh $v1, %lo(fort_list_choice)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8012BAA0)
    addiu $at, $at, %lo(D_8012BAA0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    lui $at, %hi(fort_unit_before_list)
    sh $a0, %lo(fort_unit_before_list)($at)
    subu $v0, $v0, $v1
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
    lui $at, %hi(chosen_fort_unit)
    sh $v1, %lo(chosen_fort_unit)($at)
    jal SetFortUnitTitle
     nop
    jal UpdateFortUnitHealth
     nop
    lui $v0, %hi(fort_list_closed)
    lh $v0, %lo(fort_list_closed)($v0)
    nop
    bne $v0, $zero, .L800A9390
     nop
.L800A9344:
    lui $a0, %hi(fort_camera)
    addiu $a0, $a0, %lo(fort_camera)
    lui $a1, %hi(fort_view)
    addiu $a1, $a1, %lo(fort_view)
    jal ControlFortBattle
     nop
    jal BeginFortFrame
     nop
    jal UpdateFortUnitList
     nop
    jal AnimateFortUnits
     nop
    jal DrawFortPanels
     nop
    lui $v0, %hi(fort_list_closed)
    lh $v0, %lo(fort_list_closed)($v0)
    nop
    beq $v0, $zero, .L800A9344
     nop
.L800A9390:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
