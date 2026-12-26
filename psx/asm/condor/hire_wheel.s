# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800AD73C OpenHireWheel
# WHAT IT DOES: Opens the ring of units that can be hired.
# HOW: Two bits of the battle's settings choose one of four lists with 8, 9 or 10 kinds, which also gives the angle
#      between two units of the ring. The first unit is made at the cursor, which tests the place, and moved to the
#      ring afterwards. Kinds that are too dear are tinted blue. Three small pictures stand beside the ring.
# Entry: nothing. Exit: 1 when the place cannot be used, else 0 and fort_state is the state of hiring.
.section .text.OpenHireWheel, "ax", @progbits
.globl OpenHireWheel
OpenHireWheel:
    addiu $sp, $sp, -0x80
    sw $ra, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    lui $a1, %hi(D_800A01BC)
    addiu $a1, $a1, %lo(D_800A01BC)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lb $a0, 0x8($a1)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    sb $a0, 0x20($sp)
    lb $v0, 0x9($a1)
    lb $v1, 0xA($a1)
    sb $v0, 0x21($sp)
    sb $v1, 0x22($sp)
    lui $a1, %hi(D_800A01C8)
    addiu $a1, $a1, %lo(D_800A01C8)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lb $a0, 0x8($a1)
    swl $v0, 0x2B($sp)
    swr $v0, 0x28($sp)
    swl $v1, 0x2F($sp)
    swr $v1, 0x2C($sp)
    sb $a0, 0x30($sp)
    lb $v0, 0x9($a1)
    lb $v1, 0xA($a1)
    sb $v0, 0x31($sp)
    sb $v1, 0x32($sp)
    lui $a1, %hi(D_800A01D4)
    addiu $a1, $a1, %lo(D_800A01D4)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lb $a0, 0x8($a1)
    swl $v0, 0x3B($sp)
    swr $v0, 0x38($sp)
    swl $v1, 0x3F($sp)
    swr $v1, 0x3C($sp)
    sb $a0, 0x40($sp)
    lb $v0, 0x9($a1)
    lb $v1, 0xA($a1)
    sb $v0, 0x41($sp)
    sb $v1, 0x42($sp)
    lui $a1, %hi(D_800A01E0)
    addiu $a1, $a1, %lo(D_800A01E0)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lb $a0, 0x8($a1)
    swl $v0, 0x4B($sp)
    swr $v0, 0x48($sp)
    swl $v1, 0x4F($sp)
    swr $v1, 0x4C($sp)
    sb $a0, 0x50($sp)
    lb $v0, 0x9($a1)
    lb $v1, 0xA($a1)
    sb $v0, 0x51($sp)
    sb $v1, 0x52($sp)
    addiu $a2, $sp, 0x18
    addiu $a0, $sp, 0x28
    lui $v0, %hi(fort_hire_choice)
    lhu $v0, %lo(fort_hire_choice)($v0)
    nop
    andi $v1, $v0, 0x3
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AD8C0
     addiu $a1, $sp, 0x38
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800AD898
     nop
    beq $v1, $zero, .L800AD8AC
     ori $v0, $zero, 0x8
    j .L800AD8E8
     addiu $a1, $sp, 0x48
.L800AD898:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800AD8D8
     ori $v0, $zero, 0x9
    j .L800AD8E8
     addiu $a1, $sp, 0x48
.L800AD8AC:
    addu $a1, $a2, $zero
    lui $at, %hi(hire_kind_count)
    sh $v0, %lo(hire_kind_count)($at)
    j .L800AD8F8
     ori $v0, $zero, 0x200
.L800AD8C0:
    addu $a1, $a0, $zero
    ori $v0, $zero, 0x9
    lui $at, %hi(hire_kind_count)
    sh $v0, %lo(hire_kind_count)($at)
    j .L800AD8F8
     ori $v0, $zero, 0x1C7
.L800AD8D8:
    lui $at, %hi(hire_kind_count)
    sh $v0, %lo(hire_kind_count)($at)
    j .L800AD8F8
     ori $v0, $zero, 0x1C7
.L800AD8E8:
    ori $v0, $zero, 0xA
    lui $at, %hi(hire_kind_count)
    sh $v0, %lo(hire_kind_count)($at)
    ori $v0, $zero, 0x199
.L800AD8F8:
    lui $at, %hi(hire_kind_angle)
    sh $v0, %lo(hire_kind_angle)($at)
    addu $s1, $zero, $zero
.L800AD904:
    lbu $a0, 0x0($a1)
    sll $v1, $s1, 16
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sra $v1, $v1, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xB
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    bne $v0, $zero, .L800AD904
     addiu $a1, $a1, 0x1
    lui $a0, %hi(fort_draw_buffer)
    lw $a0, %lo(fort_draw_buffer)($a0)
    ori $a1, $zero, 0x1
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
    bne $v0, $zero, .L800AD9A4
     ori $v0, $zero, 0x3
    lui $at, %hi(last_fort_fade)
    sh $a1, %lo(last_fort_fade)($at)
    j .L800AD9B0
     addu $s3, $zero, $zero
.L800AD9A4:
    lui $at, %hi(last_fort_fade)
    sh $v0, %lo(last_fort_fade)($at)
    addu $s3, $zero, $zero
.L800AD9B0:
    ori $s4, $zero, 0x34
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    ori $v0, $zero, 0xB8
    lui $at, %hi(hire_ring_turn)
    sh $v0, %lo(hire_ring_turn)($at)
    sll $v0, $v1, 1
    lui $at, %hi(D_8012C73C)
    sw $v0, %lo(D_8012C73C)($at)
    lui $v0, %hi(hire_first_kind)
    lh $v0, %lo(hire_first_kind)($v0)
    lui $s0, %hi(fort_units)
    addiu $s0, $s0, %lo(fort_units)
    lui $at, %hi(hire_wheel_choice)
    sh $zero, %lo(hire_wheel_choice)($at)
    lui $at, %hi(hire_wheel_angle)
    sh $zero, %lo(hire_wheel_angle)($at)
    lui $at, %hi(hire_wheel_speed)
    sh $zero, %lo(hire_wheel_speed)($at)
    lui $at, %hi(hire_marker_turn)
    sh $zero, %lo(hire_marker_turn)($at)
    lui $at, %hi(hire_unit_turn)
    sh $zero, %lo(hire_unit_turn)($at)
    lui $at, %hi(hire_group)
    sh $zero, %lo(hire_group)($at)
    lui $at, %hi(hire_unread_turn)
    sh $zero, %lo(hire_unread_turn)($at)
    lui $at, %hi(D_8012C726)
    sh $zero, %lo(D_8012C726)($at)
    lui $at, %hi(D_8012C728)
    sh $zero, %lo(D_8012C728)($at)
    lui $at, %hi(hire_unread_place)
    sw $zero, %lo(hire_unread_place)($at)
    lui $at, %hi(D_8012C738)
    sw $zero, %lo(D_8012C738)($at)
    lui $at, %hi(D_8012C72E)
    sh $zero, %lo(D_8012C72E)($at)
    lui $at, %hi(D_8012C730)
    sh $zero, %lo(D_8012C730)($at)
    lui $at, %hi(hire_ring_scale)
    sw $v1, %lo(hire_ring_scale)($at)
    lui $at, %hi(D_8012C748)
    sw $v1, %lo(D_8012C748)($at)
    lui $at, %hi(D_8012C74C)
    sw $v1, %lo(D_8012C74C)($at)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $s2, $s0, 0x1860
    sb $v0, 0x0($v1)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    addu $a0, $s2, $zero
    sb $zero, 0x3($v0)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    ori $a2, $zero, 0xB4
    sh $zero, 0x4($a1)
    lui $v0, %hi(fort_cursor)
    lhu $v0, %lo(fort_cursor)($v0)
    lui $v1, %hi(D_8012C3A6)
    lhu $v1, %lo(D_8012C3A6)($v1)
    addiu $a3, $sp, 0x10
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x400
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    addiu $v0, $zero, -0x28
    jal CreateFortUnit
     sh $v0, 0x14($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L800ADB3C
     ori $v0, $zero, 0x2B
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
    ori $v0, $zero, 0x1
    j .L800AE0AC
     sh $zero, 0x1860($s0)
.L800ADB3C:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v1, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    lui $v1, %hi(D_80180000)
    lhu $v1, %lo(D_80180000)($v1)
    lui $a0, 0x8018
    lui $at, %hi(D_800C017A)
    sh $zero, %lo(D_800C017A)($at)
    lui $at, %hi(D_800C0178)
    sh $zero, %lo(D_800C0178)($at)
    lui $at, %hi(D_800C0184)
    sh $zero, %lo(D_800C0184)($at)
    lui $at, %hi(D_800C0180)
    sh $zero, %lo(D_800C0180)($at)
    lui $at, %hi(D_800C014B)
    sb $zero, %lo(D_800C014B)($at)
    lbu $v0, 0x0($v0)
    addu $v1, $v1, $a0
    sll $v0, $v0, 5
    addu $v1, $v1, $v0
    lhu $v1, 0x0($v1)
    lui $v0, %hi(fort_money)
    lw $v0, %lo(fort_money)($v0)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800ADBCC
     ori $v0, $zero, 0x1
    addu $v0, $zero, $zero
.L800ADBCC:
    lui $at, %hi(fort_unit_too_dear)
    sh $v0, %lo(fort_unit_too_dear)($at)
    jal SetFortUnitModel
     addu $a0, $s2, $zero
    lui $v0, %hi(hire_kind_angle)
    lhu $v0, %lo(hire_kind_angle)($v0)
    nop
    mult $s3, $v0
    lhu $v0, 0x50($s2)
    nop
    lui $at, %hi(hire_ring_place)
    sh $v0, %lo(hire_ring_place)($at)
    lhu $v0, 0x52($s2)
    ori $a1, $zero, 0x8C
    lui $at, %hi(D_8012C756)
    sh $v0, %lo(D_8012C756)($at)
    lhu $v0, 0x54($s2)
    addiu $s4, $s4, 0x1
    lui $at, %hi(fort_unit_too_dear)
    sh $zero, %lo(fort_unit_too_dear)($at)
    addiu $v0, $v0, -0x118
    lui $at, %hi(hire_ring_height)
    sh $v0, %lo(hire_ring_height)($at)
    mflo $a0
    subu $a0, $zero, $a0
    jal SetFortWayFromAngle
     andi $a0, $a0, 0xFFF
    lui $a0, %hi(fort_step_x)
    lhu $a0, %lo(fort_step_x)($a0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    ori $v0, $zero, 0x7
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    lui $a1, %hi(hired_fort_slot)
    lhu $a1, %lo(hired_fort_slot)($a1)
    ori $s1, $zero, 0x1
    sh $zero, 0x52($s2)
    subu $v1, $zero, $v1
    addiu $a1, $a1, 0x1
    sll $a1, $a1, 16
    sh $a0, 0x50($s2)
    sh $v1, 0x54($s2)
    lbu $a0, 0x0($v0)
    jal SetFortUnitTitle
     sra $a1, $a1, 16
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    addiu $s3, $s3, 0x1
    lbu $a0, 0x0($v0)
    jal SetHireNumbers
     addiu $s2, $s2, 0x78
    ori $v0, $zero, 0x1
    lui $v1, %hi(hire_kind_count)
    lh $v1, %lo(hire_kind_count)($v1)
    lui $a2, %hi(hire_kind_count)
    lhu $a2, %lo(hire_kind_count)($a2)
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800ADE1C
     addiu $s0, $s2, 0x54
.L800ADCC4:
    lui $v0, %hi(hire_first_kind)
    lhu $v0, %lo(hire_first_kind)($v0)
    nop
    addu $a0, $s1, $v0
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800ADCF4
     addu $a1, $a0, $zero
    subu $a1, $a0, $a2
.L800ADCF4:
    addu $a0, $s2, $zero
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    andi $a2, $s4, 0xFFFF
    sb $v0, 0x0($v1)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    jal CreateFortUnit
     addiu $a3, $sp, 0x10
    sb $zero, -0x29($s0)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    lui $v1, %hi(D_80180000)
    lhu $v1, %lo(D_80180000)($v1)
    lui $a0, 0x8018
    sh $zero, 0x6($s0)
    sh $zero, 0x4($s0)
    sh $zero, 0x10($s0)
    sh $zero, 0xC($s0)
    lbu $v0, 0x0($v0)
    addu $v1, $v1, $a0
    sll $v0, $v0, 5
    addu $v1, $v1, $v0
    lhu $v1, 0x0($v1)
    lui $v0, %hi(fort_money)
    lw $v0, %lo(fort_money)($v0)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800ADD88
     ori $v0, $zero, 0x1
    addu $v0, $zero, $zero
.L800ADD88:
    lui $at, %hi(fort_unit_too_dear)
    sh $v0, %lo(fort_unit_too_dear)($at)
    jal SetFortUnitModel
     addu $a0, $s2, $zero
    lui $v0, %hi(hire_kind_angle)
    lhu $v0, %lo(hire_kind_angle)($v0)
    nop
    mult $s3, $v0
    ori $a1, $zero, 0x8C
    addiu $s2, $s2, 0x78
    addiu $s4, $s4, 0x1
    lui $at, %hi(fort_unit_too_dear)
    sh $zero, %lo(fort_unit_too_dear)($at)
    addiu $s3, $s3, 0x1
    mflo $a0
    subu $a0, $zero, $a0
    jal SetFortWayFromAngle
     andi $a0, $a0, 0xFFF
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    lui $a2, %hi(hire_kind_count)
    lhu $a2, %lo(hire_kind_count)($a2)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    lui $a0, %hi(fort_step_x)
    lhu $a0, %lo(fort_step_x)($a0)
    subu $v1, $zero, $v1
    sh $v1, 0x0($s0)
    lui $v1, %hi(hire_kind_count)
    lh $v1, %lo(hire_kind_count)($v1)
    sra $v0, $v0, 16
    sh $zero, -0x2($s0)
    sh $a0, -0x4($s0)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800ADCC4
     addiu $s0, $s0, 0x78
.L800ADE1C:
    lui $s0, %hi(fort_units)
    addiu $s0, $s0, %lo(fort_units)
    addiu $a0, $s0, 0x1EF0
    ori $a2, $zero, 0x42
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    ori $v0, $zero, 0x11
    sb $v0, 0x0($v1)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    jal CreateFortUnit
     addiu $a3, $sp, 0x10
    lui $v0, %hi(fort_model_divisor)
    lhu $v0, %lo(fort_model_divisor)($v0)
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800ADE70
     nop
    break 7
.L800ADE70:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800ADE88
     lui $at, 0x8000
    bne $v1, $at, .L800ADE88
     nop
    break 6
.L800ADE88:
    mflo $v1
    addiu $a0, $s0, 0x1E78
    ori $a2, $zero, 0x41
    ori $s2, $zero, 0x18
    addiu $s1, $zero, -0x40
    lui $at, %hi(D_800C0802)
    sh $s2, %lo(D_800C0802)($at)
    lui $at, %hi(D_800C0804)
    sh $s1, %lo(D_800C0804)($at)
    lui $at, %hi(D_800C080A)
    sh $zero, %lo(D_800C080A)($at)
    lui $at, %hi(D_800C0808)
    sh $zero, %lo(D_800C0808)($at)
    lui $at, %hi(D_800C0814)
    sh $zero, %lo(D_800C0814)($at)
    lui $at, %hi(D_800C0810)
    sh $zero, %lo(D_800C0810)($at)
    lui $at, %hi(D_800C07DB)
    sb $zero, %lo(D_800C07DB)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_800C0800)
    sh $v0, %lo(D_800C0800)($at)
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    lui $at, %hi(D_800C0820)
    sw $v1, %lo(D_800C0820)($at)
    lui $at, %hi(D_800C081C)
    sw $v1, %lo(D_800C081C)($at)
    lui $at, %hi(D_800C0818)
    sw $v1, %lo(D_800C0818)($at)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    ori $v0, $zero, 0x12
    sb $v0, 0x0($v1)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    jal CreateFortUnit
     addiu $a3, $sp, 0x10
    lui $v1, %hi(fort_model_divisor)
    lhu $v1, %lo(fort_model_divisor)($v1)
    lui $v0, %hi(fort_camera_distance)
    lw $v0, %lo(fort_camera_distance)($v0)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L800ADF48
     nop
    break 7
.L800ADF48:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800ADF60
     lui $at, 0x8000
    bne $v0, $at, .L800ADF60
     nop
    break 6
.L800ADF60:
    mflo $v0
    addiu $a0, $s0, 0x1E00
    ori $a2, $zero, 0x40
    lui $at, %hi(D_800C078A)
    sh $s2, %lo(D_800C078A)($at)
    lui $at, %hi(D_800C078C)
    sh $s1, %lo(D_800C078C)($at)
    lui $at, %hi(D_800C0792)
    sh $zero, %lo(D_800C0792)($at)
    lui $at, %hi(D_800C0790)
    sh $zero, %lo(D_800C0790)($at)
    lui $at, %hi(D_800C079C)
    sh $zero, %lo(D_800C079C)($at)
    lui $at, %hi(D_800C0798)
    sh $zero, %lo(D_800C0798)($at)
    lui $at, %hi(D_800C0763)
    sb $zero, %lo(D_800C0763)($at)
    ori $v1, $zero, 0x22
    lui $at, %hi(D_800C0788)
    sh $v1, %lo(D_800C0788)($at)
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    sra $v0, $v0, 1
    lui $at, %hi(D_800C07A8)
    sw $v0, %lo(D_800C07A8)($at)
    lui $at, %hi(D_800C07A4)
    sw $v0, %lo(D_800C07A4)($at)
    lui $at, %hi(D_800C07A0)
    sw $v0, %lo(D_800C07A0)($at)
    ori $v0, $zero, 0x13
    sb $v0, 0x0($v1)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    jal CreateFortUnit
     addiu $a3, $sp, 0x10
    lui $v0, %hi(fort_model_divisor)
    lhu $v0, %lo(fort_model_divisor)($v0)
    lui $a0, %hi(fort_camera_distance)
    lw $a0, %lo(fort_camera_distance)($a0)
    nop
    div $zero, $a0, $v0
    bne $v0, $zero, .L800AE018
     nop
    break 7
.L800AE018:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800AE030
     lui $at, 0x8000
    bne $a0, $at, .L800AE030
     nop
    break 6
.L800AE030:
    mflo $a0
    ori $v1, $zero, 0x38
    lui $at, %hi(D_800C0710)
    sh $v1, %lo(D_800C0710)($at)
    ori $v1, $zero, 0x7
    lui $at, %hi(D_800C0712)
    sh $s2, %lo(D_800C0712)($at)
    lui $at, %hi(D_800C0714)
    sh $s1, %lo(D_800C0714)($at)
    lui $at, %hi(D_800C071A)
    sh $zero, %lo(D_800C071A)($at)
    lui $at, %hi(D_800C0718)
    sh $zero, %lo(D_800C0718)($at)
    lui $at, %hi(D_800C0724)
    sh $zero, %lo(D_800C0724)($at)
    lui $at, %hi(D_800C0720)
    sh $zero, %lo(D_800C0720)($at)
    lui $at, %hi(D_800C06EB)
    sb $zero, %lo(D_800C06EB)($at)
    lui $at, %hi(fort_state)
    sw $v1, %lo(fort_state)($at)
    addu $v0, $zero, $zero
    srl $v1, $a0, 31
    addu $a0, $a0, $v1
    sra $a0, $a0, 1
    lui $at, %hi(D_800C0730)
    sw $a0, %lo(D_800C0730)($at)
    lui $at, %hi(D_800C072C)
    sw $a0, %lo(D_800C072C)($at)
    lui $at, %hi(D_800C0728)
    sw $a0, %lo(D_800C0728)($at)
.L800AE0AC:
    lw $ra, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine condor 800AE0D0 HireFortUnit
# WHAT IT DOES: Puts a hired unit on the field and takes its price.
# HOW: Takes the first free slot of the player's twenty. A unit that shoots is turned by the player next; for any other
#      the battle goes on. Without a free slot the role is read from a record that was never set.
# Entry: the kind. Exit: 1 when the place cannot be used, else 0; chosen_fort_unit is the new unit.
.section .text.HireFortUnit, "ax", @progbits
.globl HireFortUnit
HireFortUnit:
    addiu $sp, $sp, -0x30
    lui $a1, %hi(fort_units)
    addiu $a1, $a1, %lo(fort_units)
    addu $v1, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
.L800AE0EC:
    lhu $v0, 0x0($a1)
    nop
    beq $v0, $zero, .L800AE110
     addu $s1, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L800AE0EC
     addiu $a1, $a1, 0x78
    ori $s1, $zero, 0xFFFF
.L800AE110:
    andi $a2, $s1, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $a2, $v0, .L800AE2AC
     ori $v0, $zero, 0x8
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    lui $at, %hi(hired_fort_slot)
    sh $s1, %lo(hired_fort_slot)($at)
    sb $a0, 0x0($v1)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $zero, 0x3($v0)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    addiu $a3, $sp, 0x10
    sh $zero, 0x4($a1)
    lui $v1, %hi(fort_cursor)
    lhu $v1, %lo(fort_cursor)($v1)
    ori $v0, $zero, 0x28
    sh $v0, 0x14($sp)
    sh $v1, 0x10($sp)
    lui $v1, %hi(D_8012C3A6)
    lhu $v1, %lo(D_8012C3A6)($v1)
    ori $v0, $zero, 0x400
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    sll $v0, $a2, 4
    subu $v0, $v0, $a2
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    addu $s0, $v0, $v1
    jal CreateFortUnit
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L800AE1F4
     ori $v0, $zero, 0x2B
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
    sh $zero, 0x0($s0)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    j .L800AE36C
     ori $v0, $zero, 0x1
.L800AE1F4:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v1, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(fort_money)
    lw $v0, %lo(fort_money)($v0)
    lui $v1, %hi(fort_price)
    lw $v1, %lo(fort_price)($v1)
    sh $zero, 0x5A($s0)
    sh $zero, 0x58($s0)
    subu $v0, $v0, $v1
    lui $at, %hi(fort_money)
    sw $v0, %lo(fort_money)($at)
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_ally_count)
    sw $v0, %lo(fort_ally_count)($at)
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    nop
    sb $v1, 0x21($s0)
    addiu $v1, $v1, 0x1
    andi $v0, $v1, 0xFF
    sltiu $v0, $v0, 0x64
    bne $v0, $zero, .L800AE284
     nop
    ori $v1, $zero, 0x1
.L800AE284:
    lhu $v0, 0x6($s0)
    nop
    lui $at, %hi(next_fort_unit_numbers)
    addiu $at, $at, %lo(next_fort_unit_numbers)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(chosen_fort_unit)
    sh $s1, %lo(chosen_fort_unit)($at)
    jal UpdateFortUnitHealth
     nop
.L800AE2AC:
    lbu $v0, 0x13($s0)
    nop
    addiu $v0, $v0, -0x3
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800AE2F4
     ori $v0, $zero, 0x8
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    lbu $v1, 0x14($s0)
    ori $v0, $zero, 0x200
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    lui $at, %hi(hire_wheel_choice)
    sh $zero, %lo(hire_wheel_choice)($at)
    lui $at, %hi(fort_aim_range)
    sh $v1, %lo(fort_aim_range)($at)
    j .L800AE36C
     addu $v0, $zero, $zero
.L800AE2F4:
    lui $a0, %hi(D_800C0120)
    addiu $a0, $a0, %lo(D_800C0120)
    lui $a1, %hi(hire_kind_count)
    lh $a1, %lo(hire_kind_count)($a1)
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    blez $a1, .L800AE344
     addu $v1, $zero, $zero
.L800AE330:
    sh $zero, 0x0($a0)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800AE330
     addiu $a0, $a0, 0x78
.L800AE344:
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800AE360
     ori $v0, $zero, 0xC
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
.L800AE360:
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    addu $v0, $zero, $zero
.L800AE36C:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine condor 800AE384 RunHireWheel
# WHAT IT DOES: Turns the ring of units that can be hired and hires the chosen one.
# HOW: Left and right turn the ring. When they are let go it runs on until the next unit stands in front, and stops
#      there exactly. The unit in front stands still while the others spin, and its name and values are shown. One
#      button hires it when the money is enough, another closes the ring.
# Entry: nothing. Exit: fort_state is 0 when the ring is closed, or 8 when a new unit is to be turned.
.section .text.RunHireWheel, "ax", @progbits
.globl RunHireWheel
RunHireWheel:
    addiu $sp, $sp, -0x40
    lui $a0, %hi(D_800C0120)
    addiu $a0, $a0, %lo(D_800C0120)
    lui $v1, %hi(hire_unit_turn)
    lhu $v1, %lo(hire_unit_turn)($v1)
    lui $v0, %hi(hire_marker_turn)
    lhu $v0, %lo(hire_marker_turn)($v0)
    addu $a1, $zero, $zero
    sw $s2, 0x38($sp)
    sw $ra, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    addiu $v0, $v0, 0x10
    lui $at, %hi(hire_marker_turn)
    sh $v0, %lo(hire_marker_turn)($at)
    lui $v0, %hi(hire_kind_count)
    lh $v0, %lo(hire_kind_count)($v0)
    addiu $v1, $v1, 0x20
    lui $at, %hi(hire_unit_turn)
    sh $v1, %lo(hire_unit_turn)($at)
    blez $v0, .L800AE400
     ori $s2, $zero, 0x34
    addu $a2, $v0, $zero
.L800AE3E0:
    sh $v1, 0x62($a0)
    addiu $v0, $a1, 0x1
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800AE3E0
     addiu $a0, $a0, 0x78
.L800AE400:
    lui $v0, %hi(hire_marker_turn)
    lhu $v0, %lo(hire_marker_turn)($v0)
    lui $a0, %hi(fort_buttons_held)
    lw $a0, %lo(fort_buttons_held)($a0)
    subu $v0, $zero, $v0
    lui $at, %hi(D_800C0812)
    sh $v0, %lo(D_800C0812)($at)
    lui $at, %hi(D_800C079A)
    sh $v0, %lo(D_800C079A)($at)
    lui $at, %hi(D_800C0722)
    sh $v0, %lo(D_800C0722)($at)
    andi $v0, $a0, 0x8000
    beq $v0, $zero, .L800AE440
     addiu $v0, $zero, -0x30
    lui $at, %hi(hire_wheel_speed)
    sh $v0, %lo(hire_wheel_speed)($at)
.L800AE440:
    andi $v0, $a0, 0x2000
    beq $v0, $zero, .L800AE454
     ori $v0, $zero, 0x30
    lui $at, %hi(hire_wheel_speed)
    sh $v0, %lo(hire_wheel_speed)($at)
.L800AE454:
    lui $v1, %hi(hire_wheel_speed)
    lh $v1, %lo(hire_wheel_speed)($v1)
    nop
    beq $v1, $zero, .L800AE7FC
     addu $a1, $v1, $zero
    andi $v0, $a0, 0xA000
    bne $v0, $zero, .L800AE7D4
     nop
    blez $v1, .L800AE5EC
     nop
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    nop
    andi $v0, $v0, 0xFFF
    addu $a1, $v0, $zero
    addu $v1, $v0, $zero
    bne $v1, $zero, .L800AE4A4
     addu $a2, $a1, $zero
    j .L800AE4E4
     addu $a0, $zero, $zero
.L800AE4A4:
    lui $v0, %hi(hire_kind_angle)
    lh $v0, %lo(hire_kind_angle)($v0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800AE4C0
     nop
    break 7
.L800AE4C0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800AE4D8
     lui $at, 0x8000
    bne $v1, $at, .L800AE4D8
     nop
    break 6
.L800AE4D8:
    mflo $v0
    nop
    addu $a0, $v0, $zero
.L800AE4E4:
    sll $v0, $a2, 16
    lui $v1, %hi(hire_kind_count)
    lh $v1, %lo(hire_kind_count)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L800AE500
     nop
    addu $a0, $zero, $zero
.L800AE500:
    lui $v0, %hi(hire_wheel_speed)
    lhu $v0, %lo(hire_wheel_speed)($v0)
    nop
    addu $v0, $a1, $v0
    andi $v0, $v0, 0xFFF
    addu $v1, $v0, $zero
    bne $v1, $zero, .L800AE528
     addu $a2, $v0, $zero
    j .L800AE568
     addu $v1, $zero, $zero
.L800AE528:
    lui $v0, %hi(hire_kind_angle)
    lh $v0, %lo(hire_kind_angle)($v0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800AE544
     nop
    break 7
.L800AE544:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800AE55C
     lui $at, 0x8000
    bne $v1, $at, .L800AE55C
     nop
    break 6
.L800AE55C:
    mflo $v0
    nop
    addu $v1, $v0, $zero
.L800AE568:
    lui $v0, %hi(hire_kind_count)
    lhu $v0, %lo(hire_kind_count)($v0)
    nop
    bne $a2, $v0, .L800AE584
     sll $v0, $v1, 16
    addu $v1, $zero, $zero
    sll $v0, $v1, 16
.L800AE584:
    sra $v0, $v0, 16
    sll $v1, $a0, 16
    sra $a0, $v1, 16
    beq $a0, $v0, .L800AE708
     addiu $v0, $a0, 0x1
    lui $v1, %hi(hire_kind_angle)
    lh $v1, %lo(hire_kind_angle)($v1)
    nop
    mult $v0, $v1
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    mflo $a0
    subu $a0, $a0, $a1
    lui $a1, %hi(D_8012C72E)
    addiu $a1, $a1, %lo(D_8012C72E)
    lhu $v1, 0x0($a1)
    addu $v0, $v0, $a0
    lui $at, %hi(hire_wheel_speed)
    sh $a0, %lo(hire_wheel_speed)($at)
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    lui $at, %hi(hire_wheel_speed)
    sh $zero, %lo(hire_wheel_speed)($at)
    addu $v1, $v1, $a0
    j .L800AE7FC
     sh $v1, 0x0($a1)
.L800AE5EC:
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    nop
    andi $v0, $v0, 0xFFF
    addu $a1, $v0, $zero
    addu $v1, $v0, $zero
    bne $v1, $zero, .L800AE614
     addu $a2, $a1, $zero
    j .L800AE654
     addu $a0, $zero, $zero
.L800AE614:
    lui $v0, %hi(hire_kind_angle)
    lh $v0, %lo(hire_kind_angle)($v0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800AE630
     nop
    break 7
.L800AE630:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800AE648
     lui $at, 0x8000
    bne $v1, $at, .L800AE648
     nop
    break 6
.L800AE648:
    mflo $v0
    nop
    addu $a0, $v0, $zero
.L800AE654:
    sll $v0, $a2, 16
    lui $v1, %hi(hire_kind_count)
    lh $v1, %lo(hire_kind_count)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L800AE670
     nop
    addu $a0, $zero, $zero
.L800AE670:
    lui $v0, %hi(hire_wheel_speed)
    lhu $v0, %lo(hire_wheel_speed)($v0)
    nop
    addu $v0, $a1, $v0
    andi $v0, $v0, 0xFFF
    addu $v1, $v0, $zero
    bne $v1, $zero, .L800AE698
     addu $a2, $v0, $zero
    j .L800AE6D8
     addu $v1, $zero, $zero
.L800AE698:
    lui $v0, %hi(hire_kind_angle)
    lh $v0, %lo(hire_kind_angle)($v0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800AE6B4
     nop
    break 7
.L800AE6B4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800AE6CC
     lui $at, 0x8000
    bne $v1, $at, .L800AE6CC
     nop
    break 6
.L800AE6CC:
    mflo $v0
    nop
    addu $v1, $v0, $zero
.L800AE6D8:
    lui $v0, %hi(hire_kind_count)
    lhu $v0, %lo(hire_kind_count)($v0)
    nop
    bne $a2, $v0, .L800AE6F4
     sll $v0, $v1, 16
    addu $v1, $zero, $zero
    sll $v0, $v1, 16
.L800AE6F4:
    sra $v0, $v0, 16
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    bne $v1, $v0, .L800AE73C
     nop
.L800AE708:
    lui $a1, %hi(D_8012C72E)
    addiu $a1, $a1, %lo(D_8012C72E)
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    lui $a0, %hi(hire_wheel_speed)
    lhu $a0, %lo(hire_wheel_speed)($a0)
    lhu $v1, 0x0($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a0
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    j .L800AE7FC
     sh $v1, 0x0($a1)
.L800AE73C:
    beq $v1, $zero, .L800AE7B4
     sll $v0, $a1, 16
    lui $v1, %hi(hire_kind_angle)
    lh $v1, %lo(hire_kind_angle)($v1)
    sra $v0, $v0, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AE760
     nop
    break 7
.L800AE760:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AE778
     lui $at, 0x8000
    bne $v0, $at, .L800AE778
     nop
    break 6
.L800AE778:
    mfhi $a0
    lui $a1, %hi(D_8012C72E)
    addiu $a1, $a1, %lo(D_8012C72E)
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    lhu $v1, 0x0($a1)
    subu $a0, $zero, $a0
    addu $v0, $v0, $a0
    addu $v1, $v1, $a0
    lui $at, %hi(hire_wheel_speed)
    sh $a0, %lo(hire_wheel_speed)($at)
    lui $at, %hi(hire_wheel_angle)
    sh $v0, %lo(hire_wheel_angle)($at)
    j .L800AE7C4
     sh $v1, 0x0($a1)
.L800AE7B4:
    lui $at, %hi(hire_wheel_angle)
    sh $zero, %lo(hire_wheel_angle)($at)
    lui $at, %hi(D_8012C72E)
    sh $zero, %lo(D_8012C72E)($at)
.L800AE7C4:
    lui $at, %hi(hire_wheel_speed)
    sh $zero, %lo(hire_wheel_speed)($at)
    j .L800AE7FC
     nop
.L800AE7D4:
    lui $v0, %hi(D_8012C72E)
    addiu $v0, $v0, %lo(D_8012C72E)
    lui $v1, %hi(hire_wheel_angle)
    lhu $v1, %lo(hire_wheel_angle)($v1)
    lhu $a0, 0x0($v0)
    addu $v1, $v1, $a1
    addu $a0, $a0, $a1
    lui $at, %hi(hire_wheel_angle)
    sh $v1, %lo(hire_wheel_angle)($at)
    sh $a0, 0x0($v0)
.L800AE7FC:
    lui $v0, %hi(hire_wheel_angle)
    lhu $v0, %lo(hire_wheel_angle)($v0)
    lui $v1, %hi(hire_kind_angle)
    lh $v1, %lo(hire_kind_angle)($v1)
    andi $v0, $v0, 0xFFF
    div $zero, $v0, $v1
    bne $v1, $zero, .L800AE820
     nop
    break 7
.L800AE820:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800AE838
     lui $at, 0x8000
    bne $v0, $at, .L800AE838
     nop
    break 6
.L800AE838:
    mflo $v0
    lui $v1, %hi(hire_kind_count)
    lh $v1, %lo(hire_kind_count)($v1)
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800AE860
     sll $v0, $s1, 16
    addu $s1, $zero, $zero
    sll $v0, $s1, 16
.L800AE860:
    lui $v1, %hi(hire_wheel_choice)
    lh $v1, %lo(hire_wheel_choice)($v1)
    sra $v0, $v0, 16
    beq $v0, $v1, .L800AE91C
     ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(hire_wheel_choice)
    sh $s1, %lo(hire_wheel_choice)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(hire_first_kind)
    lhu $v0, %lo(hire_first_kind)($v0)
    lui $v1, %hi(hire_kind_count)
    lh $v1, %lo(hire_kind_count)($v1)
    addu $a0, $s1, $v0
    addu $s1, $a0, $zero
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AE8D4
     addu $a1, $v1, $zero
    subu $s1, $a0, $a1
.L800AE8D4:
    sll $s0, $s1, 16
    sra $s0, $s0, 16
    lui $a1, %hi(hired_fort_slot)
    lhu $a1, %lo(hired_fort_slot)($a1)
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    addiu $a1, $a1, 0x1
    sll $a1, $a1, 16
    jal SetFortUnitTitle
     sra $a1, $a1, 16
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal SetHireNumbers
     nop
.L800AE91C:
    lui $v0, %hi(fort_buttons_held)
    lw $v0, %lo(fort_buttons_held)($v0)
    nop
    andi $v0, $v0, 0xA000
    bne $v0, $zero, .L800AE9A8
     sll $v0, $s1, 16
    sra $a0, $v0, 16
    addu $v1, $s2, $a0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE922)
    addiu $at, $at, %lo(D_800BE922)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L800AE9A8
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800AE9A8
     nop
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(hire_group)
    sh $v0, %lo(hire_group)($at)
    j .L800AE9B0
     nop
.L800AE9A8:
    lui $at, %hi(hire_group)
    sh $zero, %lo(hire_group)($at)
.L800AE9B0:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800AEAB4
     sll $v0, $s1, 16
    sra $v0, $v0, 16
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x9
    beq $v1, $v0, .L800AEA8C
     ori $v0, $zero, 0x2B
    lui $v0, %hi(fort_money)
    lw $v0, %lo(fort_money)($v0)
    lui $v1, %hi(fort_price)
    lw $v1, %lo(fort_price)($v1)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800AEA8C
     ori $v0, $zero, 0x2B
    lui $a0, %hi(D_800C0120)
    addiu $a0, $a0, %lo(D_800C0120)
    lui $v0, %hi(hire_kind_count)
    lh $v0, %lo(hire_kind_count)($v0)
    nop
    blez $v0, .L800AEA3C
     addu $v1, $zero, $zero
    addu $a1, $v0, $zero
.L800AEA28:
    sh $zero, 0x0($a0)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800AEA28
     addiu $a0, $a0, 0x78
.L800AEA3C:
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800AEA60
     sll $v0, $s1, 16
    ori $v0, $zero, 0xC
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
    sll $v0, $s1, 16
.L800AEA60:
    sra $v0, $v0, 16
    lui $at, %hi(hire_kinds)
    addiu $at, $at, %lo(hire_kinds)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    jal HireFortUnit
     nop
    jal UpdateFortUnitCounts
     nop
    j .L800AEAB4
     nop
.L800AEA8C:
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
.L800AEAB4:
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800AEB74
     ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x4
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $a0, %hi(D_800C0120)
    addiu $a0, $a0, %lo(D_800C0120)
    lui $v0, %hi(hire_kind_count)
    lh $v0, %lo(hire_kind_count)($v0)
    nop
    blez $v0, .L800AEB28
     addu $v1, $zero, $zero
    addu $a1, $v0, $zero
.L800AEB14:
    sh $zero, 0x0($a0)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800AEB14
     addiu $a0, $a0, 0x78
.L800AEB28:
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800AEB4C
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0xC
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
    ori $v0, $zero, 0x1
.L800AEB4C:
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
.L800AEB74:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
