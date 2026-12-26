# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A5258 UpdateFortUnitList
# WHAT IT DOES: Runs the list of units.
# HOW: Three parts. The units walk to their places in the list. Then the buttons for left and right go through it, and
#      one of the two others chooses the unit or gives up. At last the units walk home, get their places back exactly,
#      and the game goes on with the unit that was chosen.
# Entry: nothing; fort_paused is the part. Exit: chosen_fort_unit is the chosen unit, fort_list_answer is 1 when one was taken.
.section .text.UpdateFortUnitList, "ax", @progbits
.globl UpdateFortUnitList
UpdateFortUnitList:
    addiu $sp, $sp, -0x30
    lui $v1, %hi(fort_paused)
    lh $v1, %lo(fort_paused)($v1)
    ori $v0, $zero, 0x2
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    beq $v1, $v0, .L800A542C
     sw $s0, 0x20($sp)
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800A5298
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A52AC
     addu $s2, $zero, $zero
    j .L800A5B48
     nop
.L800A5298:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A57C4
     addu $s2, $zero, $zero
    j .L800A5B48
     nop
.L800A52AC:
    lui $a3, %hi(fort_list)
    addiu $a3, $a3, %lo(fort_list)
    lui $v0, %hi(fort_list_count)
    lh $v0, %lo(fort_list_count)($v0)
    nop
    blez $v0, .L800A540C
     addu $t0, $v0, $zero
    addiu $a0, $a3, 0x2
.L800A52CC:
    lhu $v0, 0x22($a0)
    lhu $v1, 0x24($a0)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800A52EC
     addu $a2, $zero, $zero
    j .L800A53E4
     addiu $t0, $t0, -0x1
.L800A52EC:
    lh $t1, 0xE($a0)
.L800A52F0:
    lh $v0, 0x0($a3)
    nop
    bne $v0, $t1, .L800A5308
     nop
    j .L800A5350
     sh $zero, 0x22($a0)
.L800A5308:
    lhu $v0, 0x22($a0)
    lbu $v1, 0x26($a0)
    nop
    addu $v1, $v0, $v1
    andi $v0, $v1, 0xFFFF
    srl $a1, $v0, 8
    sb $v1, 0x26($a0)
    addu $v1, $a1, $zero
    andi $v0, $v1, 0xFFFF
    beq $v0, $zero, .L800A5350
     sltiu $v0, $v0, 0x80
    bne $v0, $zero, .L800A5340
     nop
    ori $v1, $a1, 0xFF00
.L800A5340:
    lhu $v0, 0x0($a3)
    nop
    addu $v0, $v1, $v0
    sh $v0, 0x0($a3)
.L800A5350:
    lh $v1, 0x0($a0)
    lh $v0, 0x10($a0)
    nop
    bne $v1, $v0, .L800A536C
     nop
    j .L800A53B4
     sh $zero, 0x24($a0)
.L800A536C:
    lhu $v0, 0x24($a0)
    lbu $v1, 0x27($a0)
    nop
    addu $v1, $v0, $v1
    andi $v0, $v1, 0xFFFF
    srl $a1, $v0, 8
    sb $v1, 0x27($a0)
    addu $v1, $a1, $zero
    andi $v0, $v1, 0xFFFF
    beq $v0, $zero, .L800A53B4
     sltiu $v0, $v0, 0x80
    bne $v0, $zero, .L800A53A4
     nop
    ori $v1, $a1, 0xFF00
.L800A53A4:
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v1, $v0
    sh $v0, 0x0($a0)
.L800A53B4:
    addiu $a2, $a2, 0x1
    andi $v0, $a2, 0xFFFF
    sltiu $v0, $v0, 0x8
    bne $v0, $zero, .L800A52F0
     nop
    lw $s1, 0x16($a0)
    lhu $v0, 0x0($a3)
    nop
    sh $v0, 0x50($s1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x52($s1)
.L800A53E4:
    addiu $a0, $a0, 0x2C
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(fort_list_count)
    lh $v1, %lo(fort_list_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A52CC
     addiu $a3, $a3, 0x2C
.L800A540C:
    sll $v0, $t0, 16
    bne $v0, $zero, .L800A5B48
     nop
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_paused)
    sh $v0, %lo(fort_paused)($at)
    j .L800A5B48
     nop
.L800A542C:
    lui $v0, %hi(fort_buttons_repeated)
    lw $v0, %lo(fort_buttons_repeated)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A553C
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
    lui $v0, %hi(fort_list_choice)
    lhu $v0, %lo(fort_list_choice)($v0)
    lui $v1, %hi(fort_list_count)
    lh $v1, %lo(fort_list_count)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_list_choice)
    sh $v0, %lo(fort_list_choice)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A54A4
     nop
    lui $at, %hi(fort_list_choice)
    sh $zero, %lo(fort_list_choice)($at)
.L800A54A4:
    lui $v1, %hi(fort_list_choice)
    lh $v1, %lo(fort_list_choice)($v1)
    nop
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
.L800A553C:
    lui $v0, %hi(fort_buttons_repeated)
    lw $v0, %lo(fort_buttons_repeated)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A5650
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
    lui $v0, %hi(fort_list_choice)
    lhu $v0, %lo(fort_list_choice)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_list_choice)
    sh $v0, %lo(fort_list_choice)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800A55B8
     nop
    lui $v0, %hi(fort_list_count)
    lhu $v0, %lo(fort_list_count)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_list_choice)
    sh $v0, %lo(fort_list_choice)($at)
.L800A55B8:
    lui $v1, %hi(fort_list_choice)
    lh $v1, %lo(fort_list_choice)($v1)
    nop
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
.L800A5650:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v1, $v0, 0x60
    beq $v1, $zero, .L800A5784
     andi $v0, $v0, 0x20
    beq $v0, $zero, .L800A5698
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_list_answer)
    sh $v0, %lo(fort_list_answer)($at)
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    j .L800A56C0
     ori $v0, $zero, 0x1
.L800A5698:
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_list_answer)
    sh $v0, %lo(fort_list_answer)($at)
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x4
.L800A56C0:
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     addu $s2, $zero, $zero
    lui $a3, %hi(fort_list)
    addiu $a3, $a3, %lo(fort_list)
    lui $v0, %hi(fort_list_count)
    lh $v0, %lo(fort_list_count)($v0)
    nop
    blez $v0, .L800A5770
     addiu $s0, $a3, 0xC
.L800A56EC:
    lw $s1, 0xC($s0)
    lh $a2, -0x4($s0)
    lh $a3, -0x2($s0)
    lh $a0, 0x50($s1)
    lh $a1, 0x52($s1)
    jal SetFortStep
     nop
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $a0, %hi(fort_step_y)
    lhu $a0, %lo(fort_step_y)($a0)
    lhu $a1, -0x4($s0)
    lhu $a2, -0x2($s0)
    lhu $a3, 0x0($s0)
    sll $v1, $v1, 16
    sh $v0, 0x18($s0)
    lhu $v0, 0x0($s0)
    sra $v1, $v1, 16
    sb $zero, 0x1D($s0)
    sb $zero, 0x1C($s0)
    sh $a0, 0x1A($s0)
    sh $a1, 0x4($s0)
    sh $a2, 0x6($s0)
    sh $a3, 0x8($s0)
    sh $v0, 0x54($s1)
    lui $v0, %hi(fort_list_count)
    lh $v0, %lo(fort_list_count)($v0)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800A56EC
     addiu $s0, $s0, 0x2C
.L800A5770:
    ori $v0, $zero, 0x3
    lui $at, %hi(fort_paused)
    sh $v0, %lo(fort_paused)($at)
    j .L800A5B48
     nop
.L800A5784:
    lui $a0, %hi(fort_list_count)
    lh $a0, %lo(fort_list_count)($a0)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L800A5B48
     addu $s2, $zero, $zero
    addu $v1, $a0, $zero
    addiu $v0, $s2, 0x1
.L800A57A4:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5B48
     nop
    j .L800A57A4
     addiu $v0, $s2, 0x1
.L800A57C4:
    lui $a3, %hi(fort_list)
    addiu $a3, $a3, %lo(fort_list)
    lui $v0, %hi(fort_list_count)
    lh $v0, %lo(fort_list_count)($v0)
    nop
    blez $v0, .L800A5924
     addu $t0, $v0, $zero
    addiu $a0, $a3, 0x2
.L800A57E4:
    lhu $v0, 0x22($a0)
    lhu $v1, 0x24($a0)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800A5804
     addu $a2, $zero, $zero
    j .L800A58FC
     addiu $t0, $t0, -0x1
.L800A5804:
    lh $t1, 0xE($a0)
.L800A5808:
    lh $v0, 0x0($a3)
    nop
    bne $v0, $t1, .L800A5820
     nop
    j .L800A5868
     sh $zero, 0x22($a0)
.L800A5820:
    lhu $v0, 0x22($a0)
    lbu $v1, 0x26($a0)
    nop
    addu $v1, $v0, $v1
    andi $v0, $v1, 0xFFFF
    srl $a1, $v0, 8
    sb $v1, 0x26($a0)
    addu $v1, $a1, $zero
    andi $v0, $v1, 0xFFFF
    beq $v0, $zero, .L800A5868
     sltiu $v0, $v0, 0x80
    bne $v0, $zero, .L800A5858
     nop
    ori $v1, $a1, 0xFF00
.L800A5858:
    lhu $v0, 0x0($a3)
    nop
    addu $v0, $v1, $v0
    sh $v0, 0x0($a3)
.L800A5868:
    lh $v1, 0x0($a0)
    lh $v0, 0x10($a0)
    nop
    bne $v1, $v0, .L800A5884
     nop
    j .L800A58CC
     sh $zero, 0x24($a0)
.L800A5884:
    lhu $v0, 0x24($a0)
    lbu $v1, 0x27($a0)
    nop
    addu $v1, $v0, $v1
    andi $v0, $v1, 0xFFFF
    srl $a1, $v0, 8
    sb $v1, 0x27($a0)
    addu $v1, $a1, $zero
    andi $v0, $v1, 0xFFFF
    beq $v0, $zero, .L800A58CC
     sltiu $v0, $v0, 0x80
    bne $v0, $zero, .L800A58BC
     nop
    ori $v1, $a1, 0xFF00
.L800A58BC:
    lhu $v0, 0x0($a0)
    nop
    addu $v0, $v1, $v0
    sh $v0, 0x0($a0)
.L800A58CC:
    addiu $a2, $a2, 0x1
    andi $v0, $a2, 0xFFFF
    sltiu $v0, $v0, 0x8
    bne $v0, $zero, .L800A5808
     nop
    lw $s1, 0x16($a0)
    lhu $v0, 0x0($a3)
    nop
    sh $v0, 0x50($s1)
    lhu $v0, 0x0($a0)
    nop
    sh $v0, 0x52($s1)
.L800A58FC:
    addiu $a0, $a0, 0x2C
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    lui $v1, %hi(fort_list_count)
    lh $v1, %lo(fort_list_count)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A57E4
     addiu $a3, $a3, 0x2C
.L800A5924:
    sll $v0, $t0, 16
    sra $v0, $v0, 16
    bne $v0, $zero, .L800A5B48
     nop
    lui $a3, %hi(fort_list)
    addiu $a3, $a3, %lo(fort_list)
    lui $v1, %hi(fort_list_count)
    lh $v1, %lo(fort_list_count)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A59B0
     addu $s2, $zero, $zero
    addu $a0, $v1, $zero
    addiu $a3, $a3, 0x22
.L800A595C:
    lw $s1, -0xA($a3)
    lhu $v0, -0x1A($a3)
    nop
    sh $v0, 0x50($s1)
    lhu $v0, -0x18($a3)
    nop
    sh $v0, 0x52($s1)
    lhu $v0, -0x16($a3)
    nop
    sh $v0, 0x54($s1)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lhu $v1, -0x2($a3)
    slt $v0, $v0, $a0
    sh $v1, 0x62($s1)
    lhu $v1, 0x0($a3)
    addiu $a3, $a3, 0x2C
    bne $v0, $zero, .L800A595C
     sh $v1, 0x34($s1)
.L800A59B0:
    lui $v1, %hi(fort_list_answer)
    lh $v1, %lo(fort_list_answer)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A59FC
     nop
    lui $v0, %hi(fort_list_choice)
    lh $v0, %lo(fort_list_choice)($v0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8012BAA6)
    addiu $at, $at, %lo(D_8012BAA6)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    j .L800A5A04
     nop
.L800A59FC:
    lui $v0, %hi(fort_unit_before_list)
    lhu $v0, %lo(fort_unit_before_list)($v0)
.L800A5A04:
    nop
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    lui $a1, %hi(chosen_fort_unit)
    lh $a1, %lo(chosen_fort_unit)($a1)
    nop
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    jal SetFortUnitTitle
     nop
    jal UpdateFortUnitHealth
     nop
    lui $v1, %hi(fort_cursor_mode)
    lw $v1, %lo(fort_cursor_mode)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    bne $v1, $v0, .L800A5AE0
     nop
    lui $v0, %hi(fort_list_answer)
    lh $v0, %lo(fort_list_answer)($v0)
    nop
    bne $v0, $v1, .L800A5AC8
     ori $v0, $zero, 0x1
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800A5AC8
     ori $v0, $zero, 0x1
    jal OpenFortOrders
     nop
    j .L800A5AE0
     nop
.L800A5AC8:
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
.L800A5AE0:
    lui $v1, %hi(fort_cursor_mode)
    lw $v1, %lo(fort_cursor_mode)($v1)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800A5B30
     ori $v0, $zero, 0x1
    lui $v1, %hi(fort_list_answer)
    lh $v1, %lo(fort_list_answer)($v1)
    nop
    bne $v1, $v0, .L800A5B1C
     nop
    lui $v0, %hi(chosen_fort_unit)
    lhu $v0, %lo(chosen_fort_unit)($v0)
    nop
    lui $at, %hi(fort_target_unit)
    sh $v0, %lo(fort_target_unit)($at)
.L800A5B1C:
    lui $v0, %hi(fort_unit_before_list)
    lhu $v0, %lo(fort_unit_before_list)($v0)
    nop
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
.L800A5B30:
    lui $v0, %hi(fort_list_closed)
    lhu $v0, %lo(fort_list_closed)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_list_closed)
    sh $v0, %lo(fort_list_closed)($at)
.L800A5B48:
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
