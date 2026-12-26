# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800B9668 DrawFortPanels
# WHAT IT DOES: Draws one frame of the battle.
# HOW: First the panels that belong to the state and to what the cursor does: the message, the cursor, the window of
#      the chosen unit with its markers, the menu of orders. Then the status, the damage numbers, the map as fort_ground_view
#      says (the map, the outlines of the ground, or both), the units, the ring of units and the explosions. Packets
#      that move the origin stand between the parts that go with the map and those that stay on the screen. The place
#      worked out for the windows beside the cursor is not used: they always stand at the right edge.
# Entry: nothing. Exit: fort_window_place is the place of the windows, chosen_fort_unit is -1 when the chosen unit has fallen.
.section .text.DrawFortPanels, "ax", @progbits
.globl DrawFortPanels
DrawFortPanels:
    addiu $sp, $sp, -0xC0
    lui $v1, %hi(fort_draw_buffer)
    lw $v1, %lo(fort_draw_buffer)($v1)
    ori $v0, $zero, 0x400
    sw $ra, 0xBC($sp)
    sw $s6, 0xB8($sp)
    sw $s5, 0xB4($sp)
    sw $s4, 0xB0($sp)
    sw $s3, 0xAC($sp)
    sw $s2, 0xA8($sp)
    sw $s1, 0xA4($sp)
    sw $s0, 0xA0($sp)
    lui $at, %hi(D_800C0968)
    sh $v0, %lo(D_800C0968)($at)
    lui $at, %hi(D_800C0960)
    sh $v0, %lo(D_800C0960)($at)
    lui $at, %hi(D_800C0978)
    sh $zero, %lo(D_800C0978)($at)
    lui $at, %hi(D_800C097A)
    sh $zero, %lo(D_800C097A)($at)
    lui $at, %hi(D_800C097C)
    sh $zero, %lo(D_800C097C)($at)
    lui $at, %hi(D_800C08F0)
    sh $v0, %lo(D_800C08F0)($at)
    lui $at, %hi(D_800C08E8)
    sh $v0, %lo(D_800C08E8)($at)
    lui $at, %hi(D_800C0900)
    sh $zero, %lo(D_800C0900)($at)
    lui $at, %hi(D_800C0902)
    sh $zero, %lo(D_800C0902)($at)
    lui $at, %hi(D_800C0904)
    sh $zero, %lo(D_800C0904)($at)
    lui $at, %hi(D_800C0878)
    sh $v0, %lo(D_800C0878)($at)
    lui $at, %hi(D_800C0870)
    sh $v0, %lo(D_800C0870)($at)
    lui $at, %hi(D_800C0888)
    sh $zero, %lo(D_800C0888)($at)
    lui $at, %hi(D_800C088A)
    sh $zero, %lo(D_800C088A)($at)
    lui $at, %hi(D_800C088C)
    sh $zero, %lo(D_800C088C)($at)
    bne $v1, $zero, .L800B971C
     ori $v0, $zero, 0x8
    ori $v0, $zero, 0xF8
.L800B971C:
    lui $at, %hi(fort_buffer_origin_y)
    sh $v0, %lo(fort_buffer_origin_y)($at)
    lui $v0, %hi(fort_cursor)
    lhu $v0, %lo(fort_cursor)($v0)
    lui $a1, %hi(D_8012C3A6)
    lhu $a1, %lo(D_8012C3A6)($a1)
    lui $t0, %hi(fort_view_x)
    lhu $t0, %lo(fort_view_x)($t0)
    lui $a0, %hi(fort_window_place)
    addiu $a0, $a0, %lo(fort_window_place)
    sh $v0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $v0, $t0
    slti $v0, $v0, 0x28
    beq $v0, $zero, .L800B9768
     sh $a1, 0x2($a0)
    addiu $v0, $t0, 0x28
    sh $v0, 0x0($a0)
.L800B9768:
    lh $v0, 0x0($a0)
    addu $v1, $t0, $zero
    subu $v0, $v0, $v1
    slti $v0, $v0, 0xC9
    bne $v0, $zero, .L800B978C
     sll $v0, $a1, 16
    addiu $v0, $v1, 0xC8
    sh $v0, 0x0($a0)
    sll $v0, $a1, 16
.L800B978C:
    lui $t1, %hi(fort_view_y)
    lhu $t1, %lo(fort_view_y)($t1)
    sra $v0, $v0, 16
    subu $v0, $v0, $t1
    slti $v0, $v0, 0xA0
    bne $v0, $zero, .L800B97B0
     addiu $v1, $t1, -0xE
    addiu $v0, $a1, -0x70
    sh $v0, 0x2($a0)
.L800B97B0:
    addiu $v0, $t0, 0xC6
    sh $v0, 0x0($a0)
    lui $v0, %hi(fort_warning_time)
    lw $v0, %lo(fort_warning_time)($v0)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800B97DC
     sh $v1, 0x2($a0)
    addiu $v0, $zero, -0x1
    lui $at, %hi(fort_warning_time)
    sw $v0, %lo(fort_warning_time)($at)
.L800B97DC:
    lui $v0, %hi(fort_warning_time)
    lw $v0, %lo(fort_warning_time)($v0)
    lui $v1, %hi(fort_target_mark_time)
    lhu $v1, %lo(fort_target_mark_time)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_warning_time)
    sw $v0, %lo(fort_warning_time)($at)
    beq $v1, $zero, .L800B9938
     addiu $v0, $v1, -0x1
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    lui $a2, %hi(D_8010BCB8)
    lw $a2, %lo(D_8010BCB8)($a2)
    lui $a1, %hi(D_8010BCAC)
    addiu $a1, $a1, %lo(D_8010BCAC)
    lui $at, %hi(fort_target_mark_time)
    sh $v0, %lo(fort_target_mark_time)($at)
    beq $a2, $zero, .L800B9860
     addiu $a0, $a3, 0x70
    lui $v0, %hi(D_8010BCB2)
    lhu $v0, %lo(D_8010BCB2)($v0)
    lhu $v1, 0x0($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BCB2)
    sh $v0, %lo(D_8010BCB2)($at)
    lui $v0, %hi(D_8010BCB4)
    lhu $v0, %lo(D_8010BCB4)($v0)
    lhu $v1, 0x2($a2)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_8010BCB4)
    sh $v0, %lo(D_8010BCB4)($at)
.L800B9860:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BCB0)
    lhu $v1, %lo(D_8010BCB0)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B9930
     addu $a3, $v0, $a3
    addu $t4, $t0, $zero
    addu $t3, $t1, $zero
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800B9894:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B9918
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B98A8:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B98A8
     addiu $a3, $a3, 0x10
.L800B9918:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B9894
     nop
.L800B9930:
    jal AddPrim
     addiu $a1, $a1, 0x10
.L800B9938:
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0xB
    beq $v1, $v0, .L800B9978
     slti $v0, $v1, 0xC
    beq $v0, $zero, .L800B9964
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B999C
     ori $v0, $zero, 0x1
    j .L800B99CC
     ori $v0, $zero, 0x9
.L800B9964:
    ori $v0, $zero, 0xC
    beq $v1, $v0, .L800B99B0
     nop
    j .L800B99C0
     nop
.L800B9978:
    lui $v1, %hi(fort_message_y)
    lh $v1, %lo(fort_message_y)($v1)
    ori $v0, $zero, 0x40
    bne $v1, $v0, .L800B99B0
     nop
    jal DrawFortButtonPrompt
     ori $a0, $zero, 0x4F
    j .L800B99B0
     nop
.L800B999C:
    lui $v1, %hi(fort_phase)
    lw $v1, %lo(fort_phase)($v1)
    nop
    beq $v1, $v0, .L800B99C0
     nop
.L800B99B0:
    lui $a0, %hi(fort_message_y)
    lh $a0, %lo(fort_message_y)($a0)
    jal DrawFortMessage
     nop
.L800B99C0:
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0x9
.L800B99CC:
    bne $v1, $v0, .L800B9B30
     nop
    lui $v0, %hi(fort_blink_time)
    lhu $v0, %lo(fort_blink_time)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800BA4A8
     nop
    lui $a2, %hi(D_8010C06A)
    addiu $a2, $a2, %lo(D_8010C06A)
    addiu $a1, $a2, -0x6
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
    lui $t1, %hi(fort_current_buffer)
    lw $t1, %lo(fort_current_buffer)($t1)
    addiu $t0, $t4, 0x88
    addiu $a3, $t3, 0x68
    sh $t0, 0x0($a2)
    lui $v1, %hi(D_8010C070)
    lw $v1, %lo(D_8010C070)($v1)
    lui $at, %hi(D_8010C06C)
    sh $a3, %lo(D_8010C06C)($at)
    beq $v1, $zero, .L800B9A58
     addiu $a0, $t1, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $t0, $v0
    sh $v0, 0x0($a2)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $a3, $v0
    lui $at, %hi(D_8010C06C)
    sh $v0, %lo(D_8010C06C)($at)
.L800B9A58:
    addu $t2, $zero, $zero
    lhu $v0, -0x6($a2)
    lui $v1, %hi(D_8010C068)
    lhu $v1, %lo(D_8010C068)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B9B20
     addu $a3, $v0, $t1
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
.L800B9A84:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B9B08
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B9A98:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B9A98
     addiu $a3, $a3, 0x10
.L800B9B08:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B9A84
     nop
.L800B9B20:
    jal AddPrim
     addiu $a1, $a1, 0x10
    j .L800BA4A8
     nop
.L800B9B30:
    lui $v0, %hi(D_8010BBB0)
    lhu $v0, %lo(D_8010BBB0)($v0)
    lui $v1, %hi(D_80120C2C)
    addiu $v1, $v1, %lo(D_80120C2C)
    sll $v0, $v0, 4
    addu $t1, $v0, $v1
    addiu $v1, $v1, 0x69BC
    addu $a3, $v0, $v1
    lui $v0, %hi(D_8010BBB4)
    lhu $v0, %lo(D_8010BBB4)($v0)
    lui $t2, %hi(D_8010BBB0)
    addiu $t2, $t2, %lo(D_8010BBB0)
    beq $v0, $zero, .L800B9BD4
     addu $t0, $zero, $zero
.L800B9B68:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800B9BBC
     addu $v1, $zero, $zero
    addiu $a2, $t0, 0x30
    addiu $a1, $a3, 0xD
    addiu $a0, $t1, 0xD
.L800B9B84:
    addiu $v0, $v1, 0x20
    sb $v0, -0x1($a1)
    sb $v0, -0x1($a0)
    sb $a2, 0x0($a1)
    sb $a2, 0x0($a0)
    addiu $a0, $a0, 0x10
    addiu $t1, $t1, 0x10
    addiu $a1, $a1, 0x10
    lhu $v0, 0x2($t2)
    addiu $v1, $v1, 0x10
    sll $v0, $v0, 4
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800B9B84
     addiu $a3, $a3, 0x10
.L800B9BBC:
    lhu $v0, 0x4($t2)
    addiu $t0, $t0, 0x10
    sll $v0, $v0, 4
    slt $v0, $t0, $v0
    bne $v0, $zero, .L800B9B68
     nop
.L800B9BD4:
    lui $v1, %hi(fort_cursor_mode)
    lw $v1, %lo(fort_cursor_mode)($v1)
    ori $a1, $zero, 0x1
    beq $v1, $a1, .L800B9C08
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800BA4A8
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B9F68
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B9FC4
     ori $v0, $zero, 0xF
    j .L800BA4A8
     nop
.L800B9C08:
    lui $v0, %hi(fort_outcome)
    lh $v0, %lo(fort_outcome)($v0)
    nop
    bne $v0, $zero, .L800BA4A8
     ori $v0, $zero, 0xA
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    nop
    beq $v1, $v0, .L800BA4A8
     ori $v0, $zero, 0xE
    beq $v1, $v0, .L800BA4A8
     addiu $v0, $zero, -0x1
    lui $a0, %hi(chosen_fort_unit)
    lh $a0, %lo(chosen_fort_unit)($a0)
    nop
    beq $a0, $v0, .L800B9CC0
     sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v1, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800B9C8C
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_800BE8C5)
    addiu $at, $at, %lo(D_800BE8C5)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800B9C9C
     addiu $v0, $zero, -0x1
.L800B9C8C:
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    j .L800BA4A8
     nop
.L800B9C9C:
    lui $v0, %hi(fort_notice)
    lh $v0, %lo(fort_notice)($v0)
    nop
    bne $v0, $zero, .L800BA4A8
     slti $v0, $a0, 0x14
    beq $v0, $zero, .L800BA47C
     nop
    j .L800BA48C
     nop
.L800B9CC0:
    addiu $v0, $v1, -0x5
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800BA4A0
     nop
    lui $v0, %hi(fort_target_allowed)
    lhu $v0, %lo(fort_target_allowed)($v0)
    nop
    bne $v0, $zero, .L800B9E2C
     ori $a3, $zero, 0xFFFC
    lui $a2, %hi(D_8010BC2C)
    addiu $a2, $a2, %lo(D_8010BC2C)
    lui $v0, %hi(fort_cursor)
    addiu $v0, $v0, %lo(fort_cursor)
    ori $t1, $zero, 0xFFFC
    ori $t0, $zero, 0xFFE0
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    addiu $a1, $a2, -0xC
    sw $v0, 0x0($a2)
    lui $at, %hi(D_8010BC26)
    sh $t1, %lo(D_8010BC26)($at)
    lui $at, %hi(D_8010BC28)
    sh $t0, %lo(D_8010BC28)($at)
    beq $v0, $zero, .L800B9D48
     addiu $a0, $a3, 0x70
    lhu $v0, 0x0($v0)
    lui $v1, %hi(D_8012C3A6)
    lhu $v1, %lo(D_8012C3A6)($v1)
    addu $v0, $v0, $t1
    addu $v1, $v1, $t0
    lui $at, %hi(D_8010BC26)
    sh $v0, %lo(D_8010BC26)($at)
    lui $at, %hi(D_8010BC28)
    sh $v1, %lo(D_8010BC28)($at)
.L800B9D48:
    addu $t2, $zero, $zero
    lhu $v0, -0xC($a2)
    lui $v1, %hi(D_8010BC24)
    lhu $v1, %lo(D_8010BC24)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B9E20
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B9D84:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B9E08
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B9D98:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B9D98
     addiu $a3, $a3, 0x10
.L800B9E08:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800B9D84
     nop
.L800B9E20:
    jal AddPrim
     addiu $a1, $a1, 0x10
    ori $a3, $zero, 0xFFFC
.L800B9E2C:
    ori $t0, $zero, 0xFFE0
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010BBBC)
    lw $v1, %lo(D_8010BBBC)($v1)
    lui $a1, %hi(D_8010BBB0)
    addiu $a1, $a1, %lo(D_8010BBB0)
    lui $at, %hi(D_8010BBB6)
    sh $a3, %lo(D_8010BBB6)($at)
    lui $at, %hi(D_8010BBB8)
    sh $t0, %lo(D_8010BBB8)($at)
    beq $v1, $zero, .L800B9E88
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $v0, $a3
    lui $at, %hi(D_8010BBB6)
    sh $v0, %lo(D_8010BBB6)($at)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $v0, $t0
    lui $at, %hi(D_8010BBB8)
    sh $v0, %lo(D_8010BBB8)($at)
.L800B9E88:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BBB4)
    lhu $v1, %lo(D_8010BBB4)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B9B20
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800B9EC4:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800B9F48
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800B9ED8:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B9ED8
     addiu $a3, $a3, 0x10
.L800B9F48:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    beq $v0, $zero, .L800B9B20
     nop
    j .L800B9EC4
     nop
.L800B9F68:
    lui $v0, %hi(fort_outcome)
    lh $v0, %lo(fort_outcome)($v0)
    nop
    bne $v0, $zero, .L800BA4A8
     nop
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L800B9FA4
     nop
    lui $at, %hi(chosen_fort_side)
    sw $a1, %lo(chosen_fort_side)($at)
    j .L800B9FAC
     nop
.L800B9FA4:
    lui $at, %hi(chosen_fort_side)
    sw $zero, %lo(chosen_fort_side)($at)
.L800B9FAC:
    jal PlaceFortMarkers
     nop
    jal DrawFortOrderMenu
     nop
    j .L800BA4A8
     nop
.L800B9FC4:
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    nop
    beq $v1, $v0, .L800BA460
     addiu $v0, $zero, -0x1
    lui $v0, %hi(fort_target_allowed)
    lhu $v0, %lo(fort_target_allowed)($v0)
    nop
    bne $v0, $zero, .L800BA12C
     ori $t0, $zero, 0xFFE0
    lui $a2, %hi(D_8010BC2C)
    addiu $a2, $a2, %lo(D_8010BC2C)
    lui $v0, %hi(fort_target)
    addiu $v0, $v0, %lo(fort_target)
    ori $t1, $zero, 0xFFFC
    lui $a3, %hi(fort_current_buffer)
    lw $a3, %lo(fort_current_buffer)($a3)
    addiu $a1, $a2, -0xC
    sw $v0, 0x0($a2)
    lui $at, %hi(D_8010BC26)
    sh $t1, %lo(D_8010BC26)($at)
    lui $at, %hi(D_8010BC28)
    sh $t0, %lo(D_8010BC28)($at)
    beq $v0, $zero, .L800BA04C
     addiu $a0, $a3, 0x70
    lhu $v0, 0x0($v0)
    lui $v1, %hi(D_8012C3AE)
    lhu $v1, %lo(D_8012C3AE)($v1)
    addu $v0, $v0, $t1
    addu $v1, $v1, $t0
    lui $at, %hi(D_8010BC26)
    sh $v0, %lo(D_8010BC26)($at)
    lui $at, %hi(D_8010BC28)
    sh $v1, %lo(D_8010BC28)($at)
.L800BA04C:
    addu $t2, $zero, $zero
    lhu $v0, -0xC($a2)
    lui $v1, %hi(D_8010BC24)
    lhu $v1, %lo(D_8010BC24)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BA124
     addu $a3, $v0, $a3
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BA088:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BA10C
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BA09C:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BA09C
     addiu $a3, $a3, 0x10
.L800BA10C:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BA088
     nop
.L800BA124:
    jal AddPrim
     addiu $a1, $a1, 0x10
.L800BA12C:
    lui $v0, %hi(fort_order)
    lbu $v0, %lo(fort_order)($v0)
    lui $v1, %hi(D_8010BC90)
    lhu $v1, %lo(D_8010BC90)($v1)
    sll $a0, $v0, 4
    sll $v1, $v1, 4
    lui $v0, %hi(D_80120C2C)
    addiu $v0, $v0, %lo(D_80120C2C)
    addu $t0, $v1, $v0
    addiu $v0, $v0, 0x69BC
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8010BC94)
    lhu $v0, %lo(D_8010BC94)($v0)
    lui $t2, %hi(D_8010BC90)
    addiu $t2, $t2, %lo(D_8010BC90)
    beq $v0, $zero, .L800BA1E0
     addu $t1, $zero, $zero
    addu $t3, $a0, $zero
.L800BA174:
    lhu $v0, 0x2($t2)
    nop
    beq $v0, $zero, .L800BA1C8
     addu $a0, $zero, $zero
    addu $a3, $t3, $t1
    addiu $a2, $v1, 0xD
    addiu $a1, $t0, 0xD
.L800BA190:
    addiu $v0, $a0, -0x70
    sb $v0, -0x1($a2)
    sb $v0, -0x1($a1)
    sb $a3, 0x0($a2)
    sb $a3, 0x0($a1)
    addiu $a1, $a1, 0x10
    addiu $t0, $t0, 0x10
    addiu $a2, $a2, 0x10
    lhu $v0, 0x2($t2)
    addiu $a0, $a0, 0x10
    sll $v0, $v0, 4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800BA190
     addiu $v1, $v1, 0x10
.L800BA1C8:
    lhu $v0, 0x4($t2)
    addiu $t1, $t1, 0x10
    sll $v0, $v0, 4
    slt $v0, $t1, $v0
    bne $v0, $zero, .L800BA174
     nop
.L800BA1E0:
    ori $v0, $zero, 0xE
    ori $a3, $zero, 0xFFE0
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010BC9C)
    lw $v1, %lo(D_8010BC9C)($v1)
    lui $a1, %hi(D_8010BC90)
    addiu $a1, $a1, %lo(D_8010BC90)
    lui $at, %hi(D_8010BC96)
    sh $v0, %lo(D_8010BC96)($at)
    lui $at, %hi(D_8010BC98)
    sh $a3, %lo(D_8010BC98)($at)
    beq $v1, $zero, .L800BA240
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0xE
    lui $at, %hi(D_8010BC96)
    sh $v0, %lo(D_8010BC96)($at)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $v0, $a3
    lui $at, %hi(D_8010BC98)
    sh $v0, %lo(D_8010BC98)($at)
.L800BA240:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010BC94)
    lhu $v1, %lo(D_8010BC94)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800BA318
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BA27C:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BA300
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BA290:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BA290
     addiu $a3, $a3, 0x10
.L800BA300:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BA27C
     nop
.L800BA318:
    jal AddPrim
     addiu $a1, $a1, 0x10
    ori $a3, $zero, 0xFFFC
    ori $t0, $zero, 0xFFE0
    lui $a2, %hi(fort_current_buffer)
    lw $a2, %lo(fort_current_buffer)($a2)
    lui $v1, %hi(D_8010C0A8)
    lw $v1, %lo(D_8010C0A8)($v1)
    lui $a1, %hi(D_8010C09C)
    addiu $a1, $a1, %lo(D_8010C09C)
    lui $at, %hi(D_8010C0A2)
    sh $a3, %lo(D_8010C0A2)($at)
    lui $at, %hi(D_8010C0A4)
    sh $t0, %lo(D_8010C0A4)($at)
    beq $v1, $zero, .L800BA380
     addiu $a0, $a2, 0x70
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $v0, $a3
    lui $at, %hi(D_8010C0A2)
    sh $v0, %lo(D_8010C0A2)($at)
    lhu $v0, 0x2($v1)
    nop
    addu $v0, $v0, $t0
    lui $at, %hi(D_8010C0A4)
    sh $v0, %lo(D_8010C0A4)($at)
.L800BA380:
    addu $t2, $zero, $zero
    lhu $v0, 0x0($a1)
    lui $v1, %hi(D_8010C0A0)
    lhu $v1, %lo(D_8010C0A0)($v1)
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x4070
    beq $v1, $zero, .L800B9B20
     addu $a3, $v0, $a2
    lui $t1, 0xFF
    ori $t1, $t1, 0xFFFF
    lui $t5, 0xFF00
    lui $t4, %hi(fort_view_x)
    lhu $t4, %lo(fort_view_x)($t4)
    lui $t3, %hi(fort_view_y)
    lhu $t3, %lo(fort_view_y)($t3)
.L800BA3BC:
    lhu $v0, 0x2($a1)
    nop
    beq $v0, $zero, .L800BA440
     addu $a2, $zero, $zero
    addiu $t0, $a3, 0xA
.L800BA3D0:
    lhu $v0, 0x6($a1)
    nop
    addu $v0, $v0, $a2
    subu $v0, $v0, $t4
    sh $v0, -0x2($t0)
    lhu $v0, 0x8($a1)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $t2
    subu $v0, $v0, $t3
    sh $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x0($a0)
    and $v0, $v0, $t5
    and $v1, $v1, $t1
    or $v0, $v0, $v1
    sw $v0, 0x0($a3)
    lw $v0, 0x0($a0)
    and $v1, $a3, $t1
    and $v0, $v0, $t5
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($a1)
    nop
    sll $v0, $v0, 4
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BA3D0
     addiu $a3, $a3, 0x10
.L800BA440:
    lhu $v0, 0x4($a1)
    addiu $t2, $t2, 0x10
    sll $v0, $v0, 4
    slt $v0, $t2, $v0
    beq $v0, $zero, .L800B9B20
     nop
    j .L800BA3BC
     nop
.L800BA460:
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    nop
    beq $v1, $v0, .L800BA4A8
     slti $v0, $v1, 0x14
    bne $v0, $zero, .L800BA48C
     nop
.L800BA47C:
    lui $at, %hi(chosen_fort_side)
    sw $a1, %lo(chosen_fort_side)($at)
    j .L800BA498
     addiu $a0, $zero, -0x28
.L800BA48C:
    lui $at, %hi(chosen_fort_side)
    sw $zero, %lo(chosen_fort_side)($at)
    addiu $a0, $zero, -0x28
.L800BA498:
    jal DrawFortUnitWindow
     ori $a1, $zero, 0x10
.L800BA4A0:
    jal PlaceFortMarkers
     nop
.L800BA4A8:
    jal DrawFortStatus
     nop
    jal DrawDamageNumbers
     nop
    jal DrawFortLimitLine
     nop
    lui $v1, %hi(fort_view_y)
    lhu $v1, %lo(fort_view_y)($v1)
    lui $v0, %hi(fort_view_x)
    lhu $v0, %lo(fort_view_x)($v0)
    lui $at, %hi(fort_drawn_view_y)
    sh $v1, %lo(fort_drawn_view_y)($at)
    lui $v1, %hi(fort_ground_view)
    lw $v1, %lo(fort_ground_view)($v1)
    lui $at, %hi(fort_drawn_view_x)
    sh $v0, %lo(fort_drawn_view_x)($at)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800BA53C
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800BA50C
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800BA52C
     ori $s3, $zero, 0xFFA0
    j .L800BA558
     nop
.L800BA50C:
    bltz $v1, .L800BA558
     ori $s3, $zero, 0xFFA0
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    jal DrawFortMap
     addiu $a0, $a0, 0x70
    j .L800BA558
     ori $s3, $zero, 0xFFA0
.L800BA52C:
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    jal DrawFortMap
     addiu $a0, $a0, 0x70
.L800BA53C:
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    lui $a1, %hi(fort_draw_buffer)
    lw $a1, %lo(fort_draw_buffer)($a1)
    jal DrawFortGroundMarks
     addiu $a0, $a0, 0x4068
    ori $s3, $zero, 0xFFA0
.L800BA558:
    ori $s1, $zero, 0x188
    lui $v0, %hi(fort_drawn_view_x)
    lhu $v0, %lo(fort_drawn_view_x)($v0)
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    lui $v1, %hi(fort_buffer_origin_y)
    lhu $v1, %lo(fort_buffer_origin_y)($v1)
    addu $v0, $v0, $s3
    subu $v0, $zero, $v0
    addiu $s2, $s0, 0x6648
    addu $a0, $s2, $zero
    sh $v0, 0x6654($s0)
    lui $v0, %hi(fort_drawn_view_y)
    lhu $v0, %lo(fort_drawn_view_y)($v0)
    addiu $a1, $s0, 0x6654
    subu $v0, $s1, $v0
    addu $v0, $v0, $v1
    sh $v0, 0x6656($s0)
    jal SetDrawOffset
     addiu $s0, $s0, 0x78
    addu $a0, $s0, $zero
    jal AddPrim
     addu $a1, $s2, $zero
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    lui $a1, %hi(fort_draw_buffer)
    lw $a1, %lo(fort_draw_buffer)($a1)
    jal DrawFortUnits
     addiu $a0, $a0, 0x70
    lui $a1, %hi(fort_draw_buffer)
    lw $a1, %lo(fort_draw_buffer)($a1)
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    lui $at, %hi(fort_draw_depth)
    sw $zero, %lo(fort_draw_depth)($at)
    jal DrawHireWheel
     addiu $a0, $a0, 0x70
    lui $s4, %hi(fort_explosions)
    addiu $s4, $s4, %lo(fort_explosions)
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    lui $v0, %hi(fort_buffer_origin_y)
    lhu $v0, %lo(fort_buffer_origin_y)($v0)
    addiu $s2, $s0, 0x6608
    addu $a0, $s2, $zero
    addiu $a1, $s0, 0x6614
    sh $zero, 0x6614($s0)
    sh $v0, 0x6616($s0)
    jal SetDrawOffset
     addiu $s0, $s0, 0x406C
    addu $a0, $s0, $zero
    jal AddPrim
     addu $a1, $s2, $zero
    addu $s5, $zero, $zero
    lui $v0, %hi(fort_drawn_view_x)
    lhu $v0, %lo(fort_drawn_view_x)($v0)
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    lui $v1, %hi(fort_buffer_origin_y)
    lhu $v1, %lo(fort_buffer_origin_y)($v1)
    addu $v0, $v0, $s3
    subu $v0, $zero, $v0
    addiu $s2, $s0, 0x6618
    addu $a0, $s2, $zero
    sh $v0, 0x6624($s0)
    lui $v0, %hi(fort_drawn_view_y)
    lhu $v0, %lo(fort_drawn_view_y)($v0)
    addiu $a1, $s0, 0x6624
    subu $v0, $s1, $v0
    addu $v0, $v0, $v1
    sh $v0, 0x6626($s0)
    jal SetDrawOffset
     addiu $s0, $s0, 0x4068
    addu $a0, $s0, $zero
    jal AddPrim
     addu $a1, $s2, $zero
    ori $s6, $zero, 0xFF
    lui $v0, %hi(fort_drawn_view_x)
    lhu $v0, %lo(fort_drawn_view_x)($v0)
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    lui $v1, %hi(fort_buffer_origin_y)
    lhu $v1, %lo(fort_buffer_origin_y)($v1)
    addu $v0, $v0, $s3
    subu $v0, $zero, $v0
    addiu $s2, $s0, 0x6628
    addu $a0, $s2, $zero
    sh $v0, 0x6634($s0)
    lui $v0, %hi(fort_drawn_view_y)
    lhu $v0, %lo(fort_drawn_view_y)($v0)
    addiu $a1, $s0, 0x6634
    subu $s1, $s1, $v0
    addu $s1, $s1, $v1
    sh $s1, 0x6636($s0)
    jal SetDrawOffset
     addiu $s0, $s0, 0x78
    addu $a0, $s0, $zero
    jal AddPrim
     addu $a1, $s2, $zero
    ori $s2, $zero, 0x7
    lui $s0, %hi(fort_current_buffer)
    lw $s0, %lo(fort_current_buffer)($s0)
    lui $v0, %hi(fort_buffer_origin_y)
    lhu $v0, %lo(fort_buffer_origin_y)($v0)
    addiu $s1, $s0, 0x6638
    addu $a0, $s1, $zero
    addiu $a1, $s0, 0x6644
    sh $zero, 0x6644($s0)
    sh $v0, 0x6646($s0)
    jal SetDrawOffset
     addiu $s0, $s0, 0x70
    addu $a0, $s0, $zero
    jal AddPrim
     addu $a1, $s1, $zero
    lui $s0, %hi(fort_draw_depth)
    lw $s0, %lo(fort_draw_depth)($s0)
    lui $v1, %hi(fort_current_buffer)
    lw $v1, %lo(fort_current_buffer)($v1)
    lui $v0, %hi(fort_buffer_origin_y)
    lhu $v0, %lo(fort_buffer_origin_y)($v0)
    sll $s0, $s0, 2
    addu $s0, $s0, $v1
    addiu $s0, $s0, 0xF0
    addiu $s1, $v1, 0x6658
    addu $a0, $s1, $zero
    addiu $a1, $v1, 0x6664
    addiu $v0, $v0, -0x8
    sh $zero, 0x6664($v1)
    jal SetDrawOffset
     sh $v0, 0x6666($v1)
    addu $a0, $s0, $zero
    jal AddPrim
     addu $a1, $s1, $zero
    lui $v0, %hi(fort_current_buffer)
    lw $v0, %lo(fort_current_buffer)($v0)
    addiu $s1, $s4, 0xC
    addiu $s0, $v0, 0x6834
.L800BA77C:
    lbu $v0, -0x4($s1)
    nop
    beq $v0, $s6, .L800BA7B4
     nop
    lbu $v0, 0x0($s1)
    nop
    bne $v0, $s2, .L800BA7AC
     addu $a0, $s0, $zero
    jal UpdateFortExplosion
     addu $a1, $s4, $zero
    j .L800BA7B8
     addiu $s1, $s1, 0x10
.L800BA7AC:
    jal DrawFortExplosion
     addu $a1, $s4, $zero
.L800BA7B4:
    addiu $s1, $s1, 0x10
.L800BA7B8:
    addiu $s4, $s4, 0x10
    addiu $v0, $s5, 0x1
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800BA77C
     addiu $s0, $s0, 0x28
    lw $ra, 0xBC($sp)
    lw $s6, 0xB8($sp)
    lw $s5, 0xB4($sp)
    lw $s4, 0xB0($sp)
    lw $s3, 0xAC($sp)
    lw $s2, 0xA8($sp)
    lw $s1, 0xA4($sp)
    lw $s0, 0xA0($sp)
    addiu $sp, $sp, 0xC0
    jr $ra
     nop
