# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A71D8 StepFortCursorGlide
# WHAT IT DOES: Lets the cursor walk one step on its way to a place.
# HOW: Adds the step in both directions to rests in 256ths. When one is over a pixel, the arrow button for that way is
#      made up, and the distance left goes down by one. The made-up buttons then move the cursor.
# Entry: nothing. Exit: fort_state is 0 when no distance is left.
.section .text.StepFortCursorGlide, "ax", @progbits
.globl StepFortCursorGlide
StepFortCursorGlide:
    lui $a0, %hi(fort_walk_rest_x)
    lw $a0, %lo(fort_walk_rest_x)($a0)
    lui $a1, %hi(fort_walk_step_x)
    lw $a1, %lo(fort_walk_step_x)($a1)
    lui $v0, %hi(fort_walk_rest_y)
    lw $v0, %lo(fort_walk_rest_y)($v0)
    lui $v1, %hi(fort_walk_step_y)
    lw $v1, %lo(fort_walk_step_y)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(fort_buttons_made_up)
    sw $zero, %lo(fort_buttons_made_up)($at)
    addu $a0, $a0, $a1
    addu $v0, $v0, $v1
    lui $at, %hi(fort_walk_rest_x)
    sw $a0, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_rest_y)
    sw $v0, %lo(fort_walk_rest_y)($at)
    bne $a1, $zero, .L800A7238
     andi $v0, $a0, 0xFF00
    lui $at, %hi(fort_walk_left_x)
    sw $zero, %lo(fort_walk_left_x)($at)
    j .L800A7294
     nop
.L800A7238:
    beq $v0, $zero, .L800A7294
     nop
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    bne $v0, $zero, .L800A7258
     ori $v0, $zero, 0x8000
    ori $v0, $zero, 0x2000
.L800A7258:
    lui $at, %hi(fort_buttons_made_up)
    sw $v0, %lo(fort_buttons_made_up)($at)
    lui $v0, %hi(fort_walk_left_x)
    lw $v0, %lo(fort_walk_left_x)($v0)
    nop
    beq $v0, $zero, .L800A7284
     addiu $v0, $v0, -0x1
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
    j .L800A7294
     nop
.L800A7284:
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_step_x)
    sw $zero, %lo(fort_walk_step_x)($at)
.L800A7294:
    lui $v0, %hi(fort_walk_step_y)
    lw $v0, %lo(fort_walk_step_y)($v0)
    nop
    bne $v0, $zero, .L800A72B8
     nop
    lui $at, %hi(fort_walk_left_y)
    sw $zero, %lo(fort_walk_left_y)($at)
    j .L800A7340
     nop
.L800A72B8:
    lui $v0, %hi(fort_walk_rest_y)
    lw $v0, %lo(fort_walk_rest_y)($v0)
    nop
    andi $v0, $v0, 0xFF00
    beq $v0, $zero, .L800A7340
     nop
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800A72F4
     nop
    lui $v0, %hi(fort_buttons_made_up)
    lw $v0, %lo(fort_buttons_made_up)($v0)
    j .L800A7304
     ori $v0, $v0, 0x1000
.L800A72F4:
    lui $v0, %hi(fort_buttons_made_up)
    lw $v0, %lo(fort_buttons_made_up)($v0)
    nop
    ori $v0, $v0, 0x4000
.L800A7304:
    lui $at, %hi(fort_buttons_made_up)
    sw $v0, %lo(fort_buttons_made_up)($at)
    lui $v0, %hi(fort_walk_left_y)
    lw $v0, %lo(fort_walk_left_y)($v0)
    nop
    beq $v0, $zero, .L800A7330
     addiu $v0, $v0, -0x1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
    j .L800A7340
     nop
.L800A7330:
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_step_y)
    sw $zero, %lo(fort_walk_step_y)($at)
.L800A7340:
    lui $v0, %hi(fort_walk_rest_x)
    lbu $v0, %lo(fort_walk_rest_x)($v0)
    lui $v1, %hi(fort_walk_rest_y)
    lbu $v1, %lo(fort_walk_rest_y)($v1)
    lui $a0, %hi(fort_buttons_made_up)
    lw $a0, %lo(fort_buttons_made_up)($a0)
    lui $at, %hi(fort_walk_rest_x)
    sw $v0, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_rest_y)
    sw $v1, %lo(fort_walk_rest_y)($at)
    jal MoveFortCursor
     nop
    lui $v0, %hi(fort_walk_left_x)
    lw $v0, %lo(fort_walk_left_x)($v0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    or $v0, $v0, $v1
    andi $v0, $v0, 0xFFFF
    bne $v0, $zero, .L800A739C
     nop
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
.L800A739C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine condor 800A73AC SetFortStep
# WHAT IT DOES: Works out the step per frame that leads from one place to another.
# HOW: The longer way gets a step of one pixel, 256, and the shorter one its part of that, but at least 1. The original
#      has this both as a routine and copied into the last routine of this file.
# Entry: the two places. Exit: fort_step_x and fort_step_y are the step, fort_walk_left_x and fort_walk_left_y the distances,
#      fort_walk_goes_left and fort_walk_goes_up tell which way goes back.
.section .text.SetFortStep, "ax", @progbits
.globl SetFortStep
SetFortStep:
    subu $a2, $a2, $a0
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $a2, %lo(fort_walk_left_x)($at)
    bgez $a2, .L800A73F8
     subu $a1, $a3, $a1
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $a2
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800A73F8:
    lui $at, %hi(fort_walk_left_y)
    sw $a1, %lo(fort_walk_left_y)($at)
    bgez $a1, .L800A741C
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $a1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800A741C:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A74B4
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800A7458
     nop
    j .L800A7484
     ori $v0, $zero, 0x1
.L800A7458:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A7468
     nop
    break 7
.L800A7468:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A7480
     lui $at, 0x8000
    bne $v0, $at, .L800A7480
     nop
    break 6
.L800A7480:
    mflo $v0
.L800A7484:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800A7524
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800A7524
     nop
.L800A74B4:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800A74D0
     nop
    j .L800A74FC
     ori $v0, $zero, 0x1
.L800A74D0:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A74E0
     nop
    break 7
.L800A74E0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A74F8
     lui $at, 0x8000
    bne $v0, $at, .L800A74F8
     nop
    break 6
.L800A74F8:
    mflo $v0
.L800A74FC:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800A7524
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800A7524:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800A7550
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800A7550:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800A757C
     nop
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800A757C:
    jr $ra
     nop

# @routine condor 800A7584 GetFortStepAngle
# WHAT IT DOES: Gives the angle of a step.
# HOW: One of the two parts of a step is always 256. In each quarter of the circle the other part gives the angle
#      without a table: two parts of the angle for each.
# Entry: the step. Exit: the angle, 4096 to the circle, 0 or 4096 going down the map.
.section .text.GetFortStepAngle, "ax", @progbits
.globl GetFortStepAngle
GetFortStepAngle:
    addiu $sp, $sp, -0x10
    addu $a2, $zero, $zero
    lh $v0, 0x0($a0)
    addu $v1, $zero, $zero
    bgez $v0, .L800A75A4
     addu $a1, $v0, $zero
    subu $a1, $zero, $a1
    ori $v1, $zero, 0x1
.L800A75A4:
    lh $v0, 0x2($a0)
    nop
    bgez $v0, .L800A75BC
     addu $a0, $v0, $zero
    subu $a0, $zero, $a0
    ori $a2, $zero, 0x2
.L800A75BC:
    or $v0, $v1, $a2
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800A7630
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800A75EC
     nop
    beq $v1, $zero, .L800A7608
     sll $v0, $a1, 16
    j .L800A76A8
     addu $v1, $zero, $zero
.L800A75EC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800A7658
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800A7684
     sll $v0, $a1, 16
    j .L800A76A8
     addu $v1, $zero, $zero
.L800A7608:
    sra $v0, $v0, 16
    ori $v1, $zero, 0x100
    bne $v0, $v1, .L800A7624
     sll $v1, $a1, 1
    sll $v0, $a0, 1
    j .L800A76A8
     addiu $v1, $v0, 0xC00
.L800A7624:
    ori $v0, $zero, 0x1000
    j .L800A76A8
     subu $v1, $v0, $v1
.L800A7630:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x100
    bne $v0, $v1, .L800A764C
     sll $v1, $a0, 1
    j .L800A76A8
     sll $v1, $a1, 1
.L800A764C:
    ori $v0, $zero, 0x400
    j .L800A76A8
     subu $v1, $v0, $v1
.L800A7658:
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x100
    bne $v0, $v1, .L800A7678
     sll $v1, $a0, 1
    sll $v0, $a1, 1
    j .L800A76A8
     addiu $v1, $v0, 0x800
.L800A7678:
    ori $v0, $zero, 0xC00
    j .L800A76A8
     subu $v1, $v0, $v1
.L800A7684:
    sra $v0, $v0, 16
    ori $v1, $zero, 0x100
    bne $v0, $v1, .L800A76A0
     sll $v1, $a1, 1
    sll $v0, $a0, 1
    j .L800A76A8
     addiu $v1, $v0, 0x400
.L800A76A0:
    ori $v0, $zero, 0x800
    subu $v1, $v0, $v1
.L800A76A8:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine condor 800A76BC SetFortStepFromAngle
# WHAT IT DOES: Works out the step per frame that goes in an angle.
# HOW: The other way round: in each eighth of the circle one part of the step is 256 and the other half the rest of the
#      angle.
# Entry: the angle, 4096 to the circle. Exit: fort_step_x and fort_step_y are the step.
.section .text.SetFortStepFromAngle, "ax", @progbits
.globl SetFortStepFromAngle
SetFortStepFromAngle:
    andi $v0, $a0, 0x1FF
    srl $v1, $v0, 1
    andi $a0, $a0, 0xE00
    ori $v0, $zero, 0x600
    beq $a0, $v0, .L800A7780
     addiu $v0, $v1, -0xFF
    slti $v0, $a0, 0x601
    beq $v0, $zero, .L800A7718
     ori $v0, $zero, 0x200
    beq $a0, $v0, .L800A775C
     addiu $v0, $zero, -0x100
    slti $v0, $a0, 0x201
    beq $v0, $zero, .L800A7704
     nop
    beq $a0, $zero, .L800A77D0
     subu $v0, $zero, $v1
    j .L800A77E4
     nop
.L800A7704:
    ori $v0, $zero, 0x400
    beq $a0, $v0, .L800A7770
     addiu $v0, $zero, -0x100
    j .L800A77E4
     nop
.L800A7718:
    ori $v0, $zero, 0xA00
    beq $a0, $v0, .L800A77A0
     ori $v0, $zero, 0x100
    slti $v0, $a0, 0xA01
    beq $v0, $zero, .L800A7740
     ori $v0, $zero, 0x800
    beq $a0, $v0, .L800A7790
     nop
    j .L800A77E4
     nop
.L800A7740:
    ori $v0, $zero, 0xC00
    beq $a0, $v0, .L800A77B0
     ori $v0, $zero, 0xE00
    beq $a0, $v0, .L800A77CC
     ori $v0, $zero, 0xFF
    j .L800A77E4
     nop
.L800A775C:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    ori $v0, $zero, 0xFF
    j .L800A77DC
     subu $v0, $v0, $v1
.L800A7770:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    j .L800A77DC
     subu $v0, $zero, $v1
.L800A7780:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    j .L800A77DC
     addiu $v0, $zero, -0x100
.L800A7790:
    lui $at, %hi(fort_step_x)
    sw $v1, %lo(fort_step_x)($at)
    j .L800A77DC
     addiu $v0, $zero, -0x100
.L800A77A0:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    j .L800A77DC
     addiu $v0, $v1, -0xFF
.L800A77B0:
    ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $v1, %lo(fort_step_y)($at)
    j .L800A77E4
     nop
.L800A77CC:
    subu $v0, $v0, $v1
.L800A77D0:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    ori $v0, $zero, 0x100
.L800A77DC:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800A77E4:
    jr $ra
     nop

# @routine condor 800A77EC RunFortState
# WHAT IT DOES: Runs the state the battle is in, while the units wait.
# HOW: One case for each state; the short ones are done here. State 0 is the battle itself and does nothing here, nor
#      does the open list of units.
# Entry: nothing. Exit: fort_state is 0 when the state is over; fort_way_out is 4 or 5 when the battle is lost or won.
.section .text.RunFortState, "ax", @progbits
.globl RunFortState
RunFortState:
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    addiu $sp, $sp, -0x48
    sw $ra, 0x44($sp)
    sw $s2, 0x40($sp)
    sw $s1, 0x3C($sp)
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x11
    beq $v0, $zero, .L800A7BD8
     sw $s0, 0x38($sp)
    sll $v0, $v1, 2
    lui $at, %hi(D_800A00B0)
    addiu $at, $at, %lo(D_800A00B0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A7834:
    jal GlideFortCursorToNotice
     nop
    j .L800A7BD8
     nop
.L800A7844:
    jal GlideFortCursorHome
     nop
    j .L800A7BD8
     nop
.L800A7854:
    jal RunFortOpening
     nop
    j .L800A7BD8
     nop
.L800A7864:
    lui $s0, %hi(fort_fight_unit)
    lh $s0, %lo(fort_fight_unit)($s0)
    lui $a0, %hi(fort_units)
    addiu $a0, $a0, %lo(fort_units)
    lui $at, %hi(fort_notice)
    sh $zero, %lo(fort_notice)($at)
    sll $v0, $s0, 4
    subu $v0, $v0, $s0
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE901)
    addiu $at, $at, %lo(D_800BE901)
    addu $at, $at, $v0
    lbu $s2, 0x0($at)
    jal CanFortUnitFight
     addu $a0, $v0, $a0
    sll $v0, $v0, 16
    beq $v0, $zero, .L800A78BC
     addu $a0, $s0, $zero
    jal RunFortHit
     addu $a1, $s2, $zero
    j .L800A78C4
     sll $v0, $v0, 16
.L800A78BC:
    ori $v0, $zero, 0x1
    sll $v0, $v0, 16
.L800A78C4:
    sra $s1, $v0, 16
    ori $v0, $zero, 0x2
    bne $s1, $v0, .L800A78E4
     ori $v0, $zero, 0x1
    addu $a0, $s0, $zero
    jal EndFortFight
     addu $a1, $s2, $zero
    ori $v0, $zero, 0x1
.L800A78E4:
    bne $s1, $v0, .L800A7BD8
     ori $v0, $zero, 0x6
    lui $v1, %hi(fort_fight_unit)
    lh $v1, %lo(fort_fight_unit)($v1)
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE901)
    addiu $at, $at, %lo(D_800BE901)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800BE8ED)
    addiu $at, $at, %lo(D_800BE8ED)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800A7BD8
     nop
.L800A7944:
    lui $s1, %hi(fort_fight_unit)
    lh $s1, %lo(fort_fight_unit)($s1)
    lui $a0, %hi(fort_units)
    addiu $a0, $a0, %lo(fort_units)
    sll $v0, $s1, 4
    subu $v0, $v0, $s1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE901)
    addiu $at, $at, %lo(D_800BE901)
    addu $at, $at, $v0
    lbu $s0, 0x0($at)
    jal CanFortUnitFight
     addu $a0, $v0, $a0
    sll $v0, $v0, 16
    beq $v0, $zero, .L800A79B8
     addu $a0, $s0, $zero
    jal RunFortHit
     addu $a1, $s1, $zero
    sll $v0, $v0, 16
    sra $s2, $v0, 16
    ori $v0, $zero, 0x2
    bne $s2, $v0, .L800A79B0
     ori $v0, $zero, 0x1
    addu $a0, $s0, $zero
    jal EndFortFight
     addu $a1, $s1, $zero
    ori $v0, $zero, 0x1
.L800A79B0:
    bne $s2, $v0, .L800A7BD8
     nop
.L800A79B8:
    addu $a0, $s0, $zero
    jal EndFortFight
     addu $a1, $s1, $zero
    j .L800A7BD8
     nop
.L800A79CC:
    jal RunHireWheel
     nop
    j .L800A7BD8
     nop
.L800A79DC:
    jal AimNewFortUnit
     nop
    j .L800A7BD8
     nop
.L800A79EC:
    jal RunFortPause
     nop
    j .L800A7BD8
     nop
.L800A79FC:
    jal RunFortStartQuestion
     nop
    j .L800A7BD8
     nop
.L800A7A0C:
    lui $v1, %hi(fort_state_time)
    lhu $v1, %lo(fort_state_time)($v1)
    lui $v0, 0x258
    addiu $v1, $v1, 0x1
    sll $a0, $v1, 16
    slt $a0, $v0, $a0
    lui $v0, %hi(fort_message_y)
    lhu $v0, %lo(fort_message_y)($v0)
    lui $at, %hi(fort_state_time)
    sh $v1, %lo(fort_state_time)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800A7A78
     addu $a1, $a0, $zero
    lui $v0, %hi(fort_buttons_pressed)
    lw $v0, %lo(fort_buttons_pressed)($v0)
    ori $v1, $zero, 0x40
    lui $at, %hi(fort_message_y)
    sh $v1, %lo(fort_message_y)($at)
    andi $v0, $v0, 0x60
    beq $v0, $zero, .L800A7A78
     nop
    addiu $a1, $a0, 0x1
.L800A7A78:
    beq $a1, $zero, .L800A7BD8
     ori $v0, $zero, 0x4
    lui $at, %hi(fort_way_out)
    sw $v0, %lo(fort_way_out)($at)
    j .L800A7BD8
     nop
.L800A7A90:
    lui $v0, %hi(fort_state_time)
    lh $v0, %lo(fort_state_time)($v0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x168
    beq $v0, $zero, .L800A7AEC
     addiu $v1, $v1, 0x1
    lui $v0, %hi(fort_message_y)
    lhu $v0, %lo(fort_message_y)($v0)
    lui $at, %hi(fort_state_time)
    sh $v1, %lo(fort_state_time)($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x40
    bne $v0, $zero, .L800A7BD8
     ori $v0, $zero, 0x40
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    j .L800A7BD8
     nop
.L800A7AEC:
    ori $v0, $zero, 0x5
    lui $at, %hi(fort_way_out)
    sw $v0, %lo(fort_way_out)($at)
    j .L800A7BD8
     nop
.L800A7B00:
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    lui $v1, %hi(fort_cursor_steps_limit)
    lh $v1, %lo(fort_cursor_steps_limit)($v1)
    addu $a1, $v0, $zero
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A7B34
     addu $a0, $v1, $zero
    addiu $v0, $a1, 0x1
    lui $at, %hi(fort_cursor_steps)
    sh $v0, %lo(fort_cursor_steps)($at)
    j .L800A7B3C
     nop
.L800A7B34:
    lui $at, %hi(fort_cursor_steps)
    sh $a0, %lo(fort_cursor_steps)($at)
.L800A7B3C:
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    nop
    blez $v0, .L800A7BD8
     addu $s0, $zero, $zero
.L800A7B50:
    jal StepFortCursorGlide
     addiu $s0, $s0, 0x1
    lui $v0, %hi(fort_cursor_steps)
    lh $v0, %lo(fort_cursor_steps)($v0)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800A7BD8
     nop
    j .L800A7B50
     nop
.L800A7B78:
    jal RunFortHelp
     nop
    j .L800A7BD8
     nop
.L800A7B88:
    jal AimFortUnit
     nop
    j .L800A7BD8
     nop
.L800A7B98:
    lui $v0, %hi(fort_message_y)
    lhu $v0, %lo(fort_message_y)($v0)
    lui $v1, %hi(fort_message_rest_y)
    lh $v1, %lo(fort_message_rest_y)($v1)
    addiu $v0, $v0, 0x4
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800A7BD8
     addu $a0, $v1, $zero
    lui $at, %hi(fort_message_y)
    sh $a0, %lo(fort_message_y)($at)
.L800A7BD0:
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
.L800A7BD8:
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @table condor 800A00B0 D_800A00B0
.section .rodata.D_800A00B0, "a", @progbits
.globl D_800A00B0
D_800A00B0:
    .word .L800A7BD0
    .word .L800A7834
    .word .L800A7844
    .word .L800A7854
    .word .L800A7864
    .word .L800A7944
    .word .L800A79CC
    .word .L800A79DC
    .word .L800A79EC
    .word .L800A79FC
    .word .L800A7A0C
    .word .L800A7A90
    .word .L800A7B00
    .word .L800A7B78
    .word .L800A7BD8
    .word .L800A7B88
    .word .L800A7B98

# @routine condor 800A7BF4 GetFortDirection
# WHAT IT DOES: Gives the angle from one place on the map to another.
# HOW: Works out the step between them, with 16384 added to all four values, and takes its angle.
# Entry: the two places. Exit: the angle; fort_step_x and fort_step_y are the step.
.section .text.GetFortDirection, "ax", @progbits
.globl GetFortDirection
GetFortDirection:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    lh $v1, 0x0($a0)
    lh $v0, 0x0($a1)
    nop
    subu $a2, $v0, $v1
    lh $v0, 0x2($a0)
    lh $v1, 0x2($a1)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $a2, %lo(fort_walk_left_x)($at)
    addiu $a0, $v0, 0x4000
    bgez $a2, .L800A7C60
     addiu $v1, $v1, 0x4000
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $a2
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800A7C60:
    subu $v1, $v1, $a0
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800A7C88
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800A7C88:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800A7D20
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800A7CC4
     nop
    j .L800A7CF0
     ori $v0, $zero, 0x1
.L800A7CC4:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800A7CD4
     nop
    break 7
.L800A7CD4:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800A7CEC
     lui $at, 0x8000
    bne $v0, $at, .L800A7CEC
     nop
    break 6
.L800A7CEC:
    mflo $v0
.L800A7CF0:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800A7D90
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800A7D90
     nop
.L800A7D20:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800A7D3C
     nop
    j .L800A7D68
     ori $v0, $zero, 0x1
.L800A7D3C:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A7D4C
     nop
    break 7
.L800A7D4C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A7D64
     lui $at, 0x8000
    bne $v0, $at, .L800A7D64
     nop
    break 6
.L800A7D64:
    mflo $v0
.L800A7D68:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800A7D90
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800A7D90:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800A7DBC
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800A7DBC:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800A7DE8
     addiu $a0, $sp, 0x10
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800A7DE8:
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    sh $zero, 0x14($sp)
    sh $v0, 0x10($sp)
    jal GetFortStepAngle
     sh $v1, 0x12($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
