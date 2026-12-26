# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A3AAC SetUpCoasterTargets
# WHAT IT DOES: Empties the table of targets and sets the sight, the beams and their power for the start.
# HOW: The free places are a chain of numbers, each with the number of the next one.
# Entry: nothing. Exit: the globals of the targets.
.section .text.SetUpCoasterTargets, "ax", @progbits
.globl SetUpCoasterTargets
SetUpCoasterTargets:
    addu $v1, $zero, $zero
    addiu $a1, $zero, -0x1
    lui $a0, %hi(coaster_targets)
    addiu $a0, $a0, %lo(coaster_targets)
.L800A3ABC:
    sh $a1, 0xD8($a0)
    sh $zero, 0xDA($a0)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L800A3ABC
     addiu $a0, $a0, 0x13C
    lui $at, %hi(coaster_first_free_target)
    sh $zero, %lo(coaster_first_free_target)($at)
    addu $v1, $zero, $zero
    lui $a0, %hi(coaster_free_targets)
    addiu $a0, $a0, %lo(coaster_free_targets)
    sll $v0, $v1, 1
.L800A3AEC:
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($v0)
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L800A3AEC
     sll $v0, $v1, 1
    ori $v0, $zero, 0x80
    lui $at, %hi(coaster_power)
    sh $v0, %lo(coaster_power)($at)
    ori $v0, $zero, 0xA0
    lui $at, %hi(coaster_sight_x)
    sh $v0, %lo(coaster_sight_x)($at)
    ori $v0, $zero, 0x78
    lui $at, %hi(coaster_is_firing)
    sb $zero, %lo(coaster_is_firing)($at)
    lui $at, %hi(coaster_fire_delay)
    sb $zero, %lo(coaster_fire_delay)($at)
    lui $at, %hi(coaster_sight_y)
    sh $v0, %lo(coaster_sight_y)($at)
    lui $at, %hi(coaster_target_step)
    sw $zero, %lo(coaster_target_step)($at)
    lui $at, %hi(coaster_next_entry)
    sw $zero, %lo(coaster_next_entry)($at)
    lui $at, %hi(coaster_target_count)
    sh $zero, %lo(coaster_target_count)($at)
    jr $ra
     nop

# @routine jet 800A3B58 CoasterChoosePath
# WHAT IT DOES: Chooses the path a target moves on.
# HOW: The loaded file has two sets of paths. The first one is for the targets, the second one is the tracks.
# Entry: the number of the path, and the set, 0 or 1. Exit: coaster_path_length is its length, coaster_path its first place.
.section .text.CoasterChoosePath, "ax", @progbits
.globl CoasterChoosePath
CoasterChoosePath:
    andi $a1, $a1, 0xFF
    bne $a1, $zero, .L800A3BB0
     ori $v0, $zero, 0x1
    andi $v0, $a0, 0xFF
    sll $v0, $v0, 2
    lui $v1, %hi(coaster_path_offsets)
    lw $v1, %lo(coaster_path_offsets)($v1)
    lui $a3, %hi(coaster_path_lengths)
    lw $a3, %lo(coaster_path_lengths)($a3)
    addu $v1, $v0, $v1
    addu $v0, $v0, $a3
    lw $a2, 0x0($v1)
    lw $v1, 0x0($v0)
    lui $v0, %hi(coaster_paths)
    lw $v0, %lo(coaster_paths)($v0)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $v0, %lo(coaster_path)($at)
    ori $v0, $zero, 0x1
.L800A3BB0:
    bne $a1, $v0, .L800A3BFC
     andi $v0, $a0, 0xFF
    sll $v0, $v0, 2
    lui $v1, %hi(coaster_loaded_track_offsets)
    lw $v1, %lo(coaster_loaded_track_offsets)($v1)
    lui $a3, %hi(coaster_loaded_track_lengths)
    lw $a3, %lo(coaster_loaded_track_lengths)($a3)
    addu $v1, $v0, $v1
    addu $v0, $v0, $a3
    lw $a2, 0x0($v1)
    lw $v1, 0x0($v0)
    lui $v0, %hi(coaster_tracks)
    lw $v0, %lo(coaster_tracks)($v0)
    nop
    addu $v0, $v0, $a2
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $v0, %lo(coaster_path)($at)
.L800A3BFC:
    jr $ra
     nop

# @routine jet 800A3C04 GetTargetPathPlace
# WHAT IT DOES: Works out where a target on a path stands.
# HOW: The upper half of the place is the point of the path, the lower half the way to the next one. The paths have y
#      and z the other way round than the world, so both change their sign unless the values are wanted as they are.
# Entry: the place, the path, where the position goes, and 1 to leave the signs. Exit: the position is set.
.section .text.GetTargetPathPlace, "ax", @progbits
.globl GetTargetPathPlace
GetTargetPathPlace:
    srl $v0, $a0, 16
    sll $v0, $v0, 3
    addu $t4, $v0, $a1
    lhu $v0, 0x0($t4)
    addiu $sp, $sp, -0x20
    sh $v0, 0x0($sp)
    lhu $a1, 0x2($t4)
    andi $a0, $a0, 0xFFFF
    sh $a1, 0x2($sp)
    lhu $t1, 0x4($t4)
    sll $v0, $v0, 16
    sh $t1, 0x4($sp)
    lhu $v1, 0x8($t4)
    sra $v0, $v0, 16
    sll $t0, $v1, 16
    sra $t0, $t0, 16
    subu $t0, $t0, $v0
    mult $t0, $a0
    sll $a1, $a1, 16
    sh $v1, 0x8($sp)
    lhu $v0, 0xA($t4)
    sra $a1, $a1, 16
    sll $v1, $v0, 16
    mflo $t3
    sra $v1, $v1, 16
    subu $v1, $v1, $a1
    mult $v1, $a0
    sll $t1, $t1, 16
    sh $v0, 0xA($sp)
    lhu $t2, 0xC($t4)
    sra $t1, $t1, 16
    sll $v0, $t2, 16
    mflo $a1
    sra $v0, $v0, 16
    subu $v0, $v0, $t1
    mult $v0, $a0
    andi $a3, $a3, 0xFF
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    sh $t2, 0xC($sp)
    sw $v0, 0x18($sp)
    sw $t3, 0x10($sp)
    sra $t3, $t3, 16
    sw $t3, 0x10($sp)
    sw $a1, 0x14($sp)
    sra $a1, $a1, 16
    sw $a1, 0x14($sp)
    mflo $v0
    sw $v0, 0x18($sp)
    sra $v0, $v0, 16
    bne $a3, $zero, .L800A3D0C
     sw $v0, 0x18($sp)
    lh $v0, 0x0($t4)
    nop
    addu $v0, $v0, $t3
    sw $v0, 0x0($a2)
    lh $v0, 0x2($t4)
    lw $v1, 0x14($sp)
    subu $v0, $zero, $v0
    subu $v0, $v0, $v1
    sw $v0, 0x4($a2)
    lh $v0, 0x4($t4)
    lw $v1, 0x18($sp)
    subu $v0, $zero, $v0
    j .L800A3D40
     subu $v0, $v0, $v1
.L800A3D0C:
    lh $v0, 0x0($t4)
    nop
    addu $v0, $v0, $t3
    sw $v0, 0x0($a2)
    lh $v0, 0x2($t4)
    lw $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($a2)
    lh $v0, 0x4($t4)
    lw $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
.L800A3D40:
    sw $v0, 0x8($a2)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A3D50 CoasterDrawSight
# WHAT IT DOES: Draws the sight.
# HOW: A picture of 32 by 32 with its middle at the sight's place, in the second entry of the ordering table.
# Entry: the display. Exit: the next packet stands in the display.
.section .text.CoasterDrawSight, "ax", @progbits
.globl CoasterDrawSight
CoasterDrawSight:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x437C($s1)
    lui $v0, %hi(coaster_sight_x)
    lhu $v0, %lo(coaster_sight_x)($v0)
    lui $v1, %hi(coaster_sight_y)
    lhu $v1, %lo(coaster_sight_y)($v1)
    addiu $a1, $v0, -0x10
    addiu $a0, $v1, -0x10
    addiu $v0, $v0, 0x10
    addiu $v1, $v1, 0x10
    sh $v0, 0x10($s0)
    sh $v0, 0x20($s0)
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x6($s0)
    ori $v0, $zero, 0x40
    sh $a1, 0x8($s0)
    sh $a0, 0xA($s0)
    sh $a0, 0x12($s0)
    sh $a1, 0x18($s0)
    sh $v1, 0x1A($s0)
    sh $v1, 0x22($s0)
    sb $zero, 0xC($s0)
    sb $zero, 0xD($s0)
    sb $v0, 0x14($s0)
    sb $zero, 0x15($s0)
    sb $zero, 0x1C($s0)
    sb $v0, 0x1D($s0)
    sb $v0, 0x24($s0)
    sb $v0, 0x25($s0)
    lui $v0, %hi(coaster_picture_pages)
    lhu $v0, %lo(coaster_picture_pages)($v0)
    addu $a0, $s0, $zero
    sh $v0, 0x16($s0)
    lui $v0, %hi(coaster_picture_colours)
    lhu $v0, %lo(coaster_picture_colours)($v0)
    addu $a1, $zero, $zero
    jal SetSemiTrans
     sh $v0, 0xE($s0)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xFF00
    lw $v1, 0x0($s0)
    lw $v0, 0x74($s1)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    and $a0, $s0, $a0
    sw $v1, 0x0($s0)
    lw $v0, 0x74($s1)
    addiu $s0, $s0, 0x28
    sw $s0, 0x437C($s1)
    and $v0, $v0, $a1
    or $v0, $v0, $a0
    sw $v0, 0x74($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine jet 800A3E58 CoasterDrawBeams
# WHAT IT DOES: Draws the two beams from the car's guns to the sight, when they are fired in this frame.
# HOW: Each is a see-through polygon that comes to a point at the sight. At the gun it is as wide as a quarter of the
#      power. The texture moves on with each shot.
# Entry: nothing. Exit: the next packet stands in the display.
.section .text.CoasterDrawBeams, "ax", @progbits
.globl CoasterDrawBeams
CoasterDrawBeams:
    addiu $sp, $sp, -0x40
    lui $v1, %hi(coaster_is_firing)
    lbu $v1, %lo(coaster_is_firing)($v1)
    ori $v0, $zero, 0x1
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v1, $v0, .L800A40C0
     sw $s0, 0x18($sp)
    lui $fp, %hi(coaster_display)
    addiu $fp, $fp, %lo(coaster_display)
    ori $s5, $zero, 0x80
    lui $s1, %hi(coaster_beam_phase)
    addiu $s1, $s1, %lo(coaster_beam_phase)
    lw $v0, 0x0($fp)
    lui $s2, %hi(coaster_power)
    lhu $s2, %lo(coaster_power)($s2)
    lui $v1, %hi(coaster_left_gun_x)
    lhu $v1, %lo(coaster_left_gun_x)($v1)
    lui $a1, %hi(coaster_left_gun_y)
    lhu $a1, %lo(coaster_left_gun_y)($a1)
    sll $s2, $s2, 16
    sra $s2, $s2, 19
    lw $s0, 0x437C($v0)
    addu $v0, $v1, $s2
    sh $v0, 0x8($s0)
    sh $a1, 0xA($s0)
    lui $v0, %hi(coaster_sight_x)
    lhu $v0, %lo(coaster_sight_x)($v0)
    ori $s6, $zero, 0x20
    sh $v0, 0x10($s0)
    lui $a0, %hi(coaster_sight_y)
    lhu $a0, %lo(coaster_sight_y)($a0)
    subu $v1, $v1, $s2
    sh $v1, 0x18($s0)
    sh $a1, 0x1A($s0)
    sh $v0, 0x20($s0)
    sb $s5, 0x4($s0)
    sb $s5, 0x5($s0)
    sb $s5, 0x6($s0)
    sh $a0, 0x12($s0)
    sh $a0, 0x22($s0)
    lbu $v0, 0x0($s1)
    ori $a2, $zero, 0x40
    sb $zero, 0xD($s0)
    subu $v0, $s6, $v0
    sb $v0, 0xC($s0)
    lbu $v0, 0x0($s1)
    ori $s4, $zero, 0x10
    sb $a2, 0x15($s0)
    subu $v0, $s6, $v0
    sb $v0, 0x14($s0)
    lbu $v0, 0x0($s1)
    lui $s3, 0xFF
    sb $zero, 0x1D($s0)
    subu $v0, $s4, $v0
    sb $v0, 0x1C($s0)
    lbu $v0, 0x0($s1)
    ori $s3, $s3, 0xFFFF
    sb $a2, 0x25($s0)
    subu $v0, $s4, $v0
    sb $v0, 0x24($s0)
    lui $v0, %hi(D_800A8992)
    lhu $v0, %lo(D_800A8992)($v0)
    ori $a1, $zero, 0x1
    sh $v0, 0x16($s0)
    lui $v0, %hi(D_800EE19A)
    lhu $v0, %lo(D_800EE19A)($v0)
    addu $a0, $s0, $zero
    sh $v0, 0xE($s0)
    jal SetSemiTrans
     sw $a2, 0x10($sp)
    lui $s7, 0xFF00
    lw $a0, 0x0($fp)
    lw $v1, 0x0($s0)
    lw $v0, 0x74($a0)
    and $v1, $v1, $s7
    and $v0, $v0, $s3
    or $v1, $v1, $v0
    sw $v1, 0x0($s0)
    lw $v0, 0x74($a0)
    and $v1, $s0, $s3
    and $v0, $v0, $s7
    or $v0, $v0, $v1
    lui $v1, %hi(coaster_right_gun_x)
    lhu $v1, %lo(coaster_right_gun_x)($v1)
    addiu $s0, $s0, 0x28
    sw $v0, 0x74($a0)
    lui $a0, %hi(coaster_right_gun_y)
    lhu $a0, %lo(coaster_right_gun_y)($a0)
    addu $v0, $v1, $s2
    sh $v0, 0x8($s0)
    sh $a0, 0xA($s0)
    lui $v0, %hi(coaster_sight_x)
    lhu $v0, %lo(coaster_sight_x)($v0)
    nop
    sh $v0, 0x10($s0)
    lui $a1, %hi(coaster_sight_y)
    lhu $a1, %lo(coaster_sight_y)($a1)
    subu $v1, $v1, $s2
    sh $v1, 0x18($s0)
    sh $a0, 0x1A($s0)
    sh $v0, 0x20($s0)
    sb $s5, 0x4($s0)
    sb $s5, 0x5($s0)
    sb $s5, 0x6($s0)
    sh $a1, 0x12($s0)
    sh $a1, 0x22($s0)
    lbu $v0, 0x0($s1)
    sb $zero, 0xD($s0)
    subu $v0, $s6, $v0
    sb $v0, 0xC($s0)
    lbu $v0, 0x0($s1)
    lw $a2, 0x10($sp)
    subu $s6, $s6, $v0
    sb $a2, 0x15($s0)
    sb $s6, 0x14($s0)
    lbu $v0, 0x0($s1)
    sb $zero, 0x1D($s0)
    subu $v0, $s4, $v0
    sb $v0, 0x1C($s0)
    lbu $v0, 0x0($s1)
    sb $a2, 0x25($s0)
    subu $s4, $s4, $v0
    sb $s4, 0x24($s0)
    lui $v0, %hi(D_800A8992)
    lhu $v0, %lo(D_800A8992)($v0)
    addu $a0, $s0, $zero
    sh $v0, 0x16($s0)
    lui $v0, %hi(D_800EE19A)
    lhu $v0, %lo(D_800EE19A)($v0)
    ori $a1, $zero, 0x1
    jal SetSemiTrans
     sh $v0, 0xE($s0)
    lw $a0, 0x0($fp)
    lw $v1, 0x0($s0)
    lw $v0, 0x74($a0)
    and $v1, $v1, $s7
    and $v0, $v0, $s3
    or $v1, $v1, $v0
    and $s3, $s0, $s3
    sw $v1, 0x0($s0)
    lw $v0, 0x74($a0)
    addiu $s0, $s0, 0x28
    sw $s0, 0x437C($a0)
    and $v0, $v0, $s7
    or $v0, $v0, $s3
    sw $v0, 0x74($a0)
.L800A40C0:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine jet 800A40F4 AddCoasterTarget
# WHAT IT DOES: Puts a new target on the track.
# HOW: Takes a free place, copies the record into it and makes a node for its model. The corners the shots are tried
#      with are the middles of the six sides of the model's box. Nothing happens when 99 are there.
# Entry: the record, and the target it hangs on, 0 for none. Exit: its number, which has no value when there was no
#      room.
.section .text.AddCoasterTarget, "ax", @progbits
.globl AddCoasterTarget
AddCoasterTarget:
    addiu $sp, $sp, -0x60
    sw $s0, 0x48($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(coaster_target_count)
    addiu $a0, $a0, %lo(coaster_target_count)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    lh $v0, 0x0($a0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x63
    beq $v0, $zero, .L800A4364
     addu $s3, $a1, $zero
    addiu $v0, $v1, 0x1
    jal TakeTargetSlot
     sh $v0, 0x0($a0)
    addu $s2, $v0, $zero
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    lui $a0, %hi(coaster_targets)
    addiu $a0, $a0, %lo(coaster_targets)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a3, $v0, $a0
    addu $a2, $s0, $zero
    addiu $t0, $s0, 0x130
.L800A4174:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800A4174
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    lui $a1, %hi(coaster_targets)
    addiu $a1, $a1, %lo(coaster_targets)
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $s1, $v0, $a1
    lw $a0, 0x30($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0xDA($s1)
    sll $v0, $s3, 16
    sra $v1, $v0, 16
    sh $s2, 0xD8($s1)
    bne $v1, $zero, .L800A4210
     addu $s4, $a0, $zero
    lui $v0, %hi(coaster_root_node)
    addiu $v0, $v0, %lo(coaster_root_node)
    j .L800A4234
     sw $v0, 0x10($sp)
.L800A4210:
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lw $v0, 0xD4($v0)
    nop
    sw $v0, 0x10($sp)
.L800A4234:
    lw $v0, 0x0($s0)
    nop
    sw $v0, 0x14($sp)
    lw $v0, 0x4($s0)
    sll $a0, $a0, 16
    sw $v0, 0x18($sp)
    lw $v0, 0x8($s0)
    sra $a0, $a0, 16
    sw $v0, 0x1C($sp)
    lh $v0, 0x18($s0)
    addu $a1, $zero, $zero
    sw $v0, 0x20($sp)
    lh $v0, 0x1A($s0)
    addu $a2, $zero, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x1C($s0)
    ori $a3, $zero, 0x1
    jal CreateCoasterInstance
     sw $v0, 0x28($sp)
    sw $v0, 0xD4($s1)
    sll $v0, $s4, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(coaster_model_table)
    lw $v0, %lo(coaster_model_table)($v0)
    lui $a1, %hi(coaster_targets)
    addiu $a1, $a1, %lo(coaster_targets)
    addu $a0, $a0, $v0
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    lh $t2, 0xC($a0)
    lh $t3, 0x4($a0)
    lhu $t1, 0x6($a0)
    lhu $t0, 0xE($a0)
    lhu $a2, 0x8($a0)
    lhu $a0, 0x10($a0)
    addu $a3, $t2, $t3
    sra $a3, $a3, 1
    sll $a1, $t0, 16
    sra $a1, $a1, 16
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    addu $a1, $a1, $v0
    sra $a1, $a1, 1
    sh $a0, 0xE0($v1)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sh $a2, 0xE8($v1)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    addu $a0, $a0, $a2
    sra $a0, $a0, 1
    sh $a3, 0xDC($v1)
    sh $a1, 0xDE($v1)
    sh $a3, 0xE4($v1)
    sh $a1, 0xE6($v1)
    sh $a3, 0xEC($v1)
    sh $t0, 0xEE($v1)
    sh $a0, 0xF0($v1)
    sh $a3, 0xF4($v1)
    sh $t1, 0xF6($v1)
    sh $a0, 0xF8($v1)
    sh $t2, 0xFC($v1)
    sh $a1, 0xFE($v1)
    sh $a0, 0x100($v1)
    sh $t3, 0x104($v1)
    sh $a1, 0x106($v1)
    sh $a0, 0x108($v1)
.L800A4364:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine jet 800A4390 RemoveCoasterTarget
# WHAT IT DOES: Takes a target away.
# HOW: Its node leaves the tree and its place is free again.
# Entry: the target. Exit: nothing.
.section .text.RemoveCoasterTarget, "ax", @progbits
.globl RemoveCoasterTarget
RemoveCoasterTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v1, 0xD8($s0)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800A43EC
     nop
    lui $v0, %hi(coaster_target_count)
    addiu $v0, $v0, %lo(coaster_target_count)
    lhu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, -0x1
    sh $v1, 0x0($v0)
    lw $a0, 0xD4($s0)
    jal FreeCoasterInstance
     nop
    lh $a0, 0xD8($s0)
    jal ReturnTargetSlot
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0xD8($s0)
    sh $zero, 0xDA($s0)
.L800A43EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine jet 800A4400 TakeTargetSlot
# WHAT IT DOES: Takes the next free place for a target.
# HOW: It is the first of the chain, and the one behind it becomes the first.
# Entry: nothing. Exit: the number of the place.
.section .text.TakeTargetSlot, "ax", @progbits
.globl TakeTargetSlot
TakeTargetSlot:
    lui $a0, %hi(coaster_first_free_target)
    addiu $a0, $a0, %lo(coaster_first_free_target)
    lh $v0, 0x0($a0)
    nop
    sll $v1, $v0, 1
    lui $at, %hi(coaster_free_targets)
    addiu $at, $at, %lo(coaster_free_targets)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    jr $ra
     sh $v1, 0x0($a0)

# @routine jet 800A442C ReturnTargetSlot
# WHAT IT DOES: Gives a target's place back.
# HOW: It becomes the first of the chain of free ones.
# Entry: the number of the place. Exit: nothing.
.section .text.ReturnTargetSlot, "ax", @progbits
.globl ReturnTargetSlot
ReturnTargetSlot:
    sll $v0, $a0, 16
    lui $a1, %hi(coaster_first_free_target)
    addiu $a1, $a1, %lo(coaster_first_free_target)
    lhu $v1, 0x0($a1)
    sra $v0, $v0, 15
    lui $at, %hi(coaster_free_targets)
    addiu $at, $at, %lo(coaster_free_targets)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jr $ra
     sh $a0, 0x0($a1)

# @routine jet 800A4458 AddTargetsOfRide
# WHAT IT DOES: Puts the targets on the track that belong to the steps the ride has passed since the last call.
# HOW: The loaded file has a count for every step and one list of all targets in their order. Each entry gives the
#      kind, the model, the path, the speed and 20 more values.
# Entry: nothing. Exit: coaster_target_step is the step reached, coaster_next_entry the next entry of the list.
.section .text.AddTargetsOfRide, "ax", @progbits
.globl AddTargetsOfRide
AddTargetsOfRide:
    addiu $sp, $sp, -0x38
    sw $s1, 0x24($sp)
    lui $s1, %hi(coaster_target_step)
    lw $s1, %lo(coaster_target_step)($s1)
    lui $v0, %hi(coaster_step)
    lw $v0, %lo(coaster_step)($v0)
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    slt $v0, $s1, $v0
    beq $v0, $zero, .L800A4588
     sw $s0, 0x20($sp)
    lui $s4, %hi(D_800D1CFC)
    addiu $s4, $s4, %lo(D_800D1CFC)
    lui $s2, %hi(coaster_next_entry)
    addiu $s2, $s2, %lo(coaster_next_entry)
.L800A449C:
    lui $v0, %hi(coaster_target_counts)
    lw $v0, %lo(coaster_target_counts)($v0)
    nop
    addu $s3, $v0, $s1
    lbu $v0, 0x0($s3)
    nop
    blez $v0, .L800A4570
     addu $s0, $zero, $zero
.L800A44BC:
    lui $a3, %hi(coaster_target_list)
    lw $a3, %lo(coaster_target_list)($a3)
    addu $a1, $zero, $zero
    addu $a2, $s4, $zero
.L800A44CC:
    lw $v1, 0x0($s2)
    sll $a0, $a1, 2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a3
    addu $a0, $a0, $v0
    lw $v0, 0x10($a0)
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($a2)
    slti $v0, $a1, 0x14
    bne $v0, $zero, .L800A44CC
     addiu $a2, $a2, 0x4
    lw $v1, 0x0($s2)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $a3
    lw $v1, 0x8($v0)
    addu $a0, $zero, $zero
    lui $at, %hi(D_800D1CC4)
    sw $v1, %lo(D_800D1CC4)($at)
    lw $v1, 0xC($v0)
    addu $a1, $zero, $zero
    lui $at, %hi(D_800D1CC8)
    sw $v1, %lo(D_800D1CC8)($at)
    lh $v1, 0x4($v0)
    lh $a3, 0x0($v0)
    addu $a2, $zero, $zero
    jal AddListedTarget
     sw $v1, 0x10($sp)
    lw $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($s2)
    lbu $v0, 0x0($s3)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800A44BC
     nop
.L800A4570:
    lui $v0, %hi(coaster_step)
    lw $v0, %lo(coaster_step)($v0)
    addiu $s1, $s1, 0x1
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800A449C
     nop
.L800A4588:
    lui $v0, %hi(coaster_step)
    lw $v0, %lo(coaster_step)($v0)
    nop
    lui $at, %hi(coaster_target_step)
    sw $v0, %lo(coaster_target_step)($at)
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine jet 800A45C0 AddListedTarget
# WHAT IT DOES: Makes a target of the loaded list.
# HOW: The parameters of the list already stand in the record coaster_new_target, which is copied.
# Entry: its place, kind and model. Exit: nothing.
.section .text.AddListedTarget, "ax", @progbits
.globl AddListedTarget
AddListedTarget:
    addiu $sp, $sp, -0x18
    lui $t0, %hi(coaster_new_target)
    addiu $t0, $t0, %lo(coaster_new_target)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    sw $a0, 0x0($t0)
    lw $v1, 0x28($sp)
    addu $a0, $t0, $zero
    lui $at, %hi(D_800D1C88)
    sw $a1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $a2, %lo(D_800D1C8C)($at)
    lui $at, %hi(D_800D1CAC)
    sw $a3, %lo(D_800D1CAC)($at)
    lui $at, %hi(D_800D1CBC)
    sw $v0, %lo(D_800D1CBC)($at)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_800D1CB4)
    sw $v1, %lo(D_800D1CB4)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine jet 800A4650 AddTargetEffect
# WHAT IT DOES: Makes a piece, a spark or another thing that a target throws out.
# HOW: As AddListedTarget, but one of the parameters is cleared. The others are those of the last target of the list.
# Entry: its place, kind and model. Exit: nothing.
.section .text.AddTargetEffect, "ax", @progbits
.globl AddTargetEffect
AddTargetEffect:
    addiu $sp, $sp, -0x18
    lui $t0, %hi(coaster_new_target)
    addiu $t0, $t0, %lo(coaster_new_target)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    sw $a0, 0x0($t0)
    lw $v1, 0x28($sp)
    addu $a0, $t0, $zero
    lui $at, %hi(D_800D1C88)
    sw $a1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $a2, %lo(D_800D1C8C)($at)
    lui $at, %hi(D_800D1CAC)
    sw $a3, %lo(D_800D1CAC)($at)
    lui $at, %hi(D_800D1CBC)
    sw $v0, %lo(D_800D1CBC)($at)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_800D1CB4)
    sw $v1, %lo(D_800D1CB4)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine jet 800A46E8 RunCoasterTargets
# WHAT IT DOES: Moves and draws everything on the track, the sight and the beams.
# HOW: The new targets come first. Then each one moves by its kind:
#      0 to 2, 5 and 17 follow a path; 1 looks where it goes.
#      3 stays above the car. 10 is the car itself. 4, 7, 8, 13, 14 and 230 stand at the start of their path until
#      something moves them. 100 flies at the car, and takes 5 points when it is reached.
#      9, 11, 12, 15, 16 and 201 to 203 are pieces and sparks that fly for some frames.
#      250 to 255 have no use as targets: they stop the car and start it again, and bring the picture in and out at
#      the start and the end of the ride.
#      Kinds with a last step go when the ride is past it. A target that is hit gives its share to HitCoasterTarget.
#      In the end each gets its matrix and is drawn, the car over the rest.
# Entry: the display. Exit: nothing.
.section .text.RunCoasterTargets, "ax", @progbits
.globl RunCoasterTargets
RunCoasterTargets:
    addiu $sp, $sp, -0xB8
    sw $ra, 0xB4($sp)
    sw $fp, 0xB0($sp)
    sw $s7, 0xAC($sp)
    sw $s6, 0xA8($sp)
    sw $s5, 0xA4($sp)
    sw $s4, 0xA0($sp)
    sw $s3, 0x9C($sp)
    sw $s2, 0x98($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    jal AddTargetsOfRide
     sw $a0, 0x60($sp)
    lw $a0, 0x60($sp)
    jal CoasterDrawSight
     ori $s7, $zero, 0x1
    jal CoasterDrawBeams
     addiu $fp, $zero, -0x1
    sw $zero, 0x68($sp)
.L800A4734:
    lw $t3, 0x68($sp)
    lui $v0, %hi(coaster_targets)
    addiu $v0, $v0, %lo(coaster_targets)
    sh $zero, 0x78($sp)
    sll $v1, $t3, 2
    addu $v1, $v1, $t3
    sll $v1, $v1, 4
    subu $v1, $v1, $t3
    sll $v1, $v1, 2
    addu $s5, $v1, $v0
    lh $v0, 0xDA($s5)
    nop
    beq $v0, $zero, .L800A6ABC
     addiu $s4, $s5, 0x28
    sb $zero, 0x70($sp)
    lw $v1, 0x28($s5)
    nop
    sltiu $v0, $v1, 0x100
    beq $v0, $zero, .L800A6A00
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0010)
    addiu $at, $at, %lo(D_800A0010)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A47A0:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A483C
     nop
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a0, %hi(coaster_path_offsets)
    lw $a0, %lo(coaster_path_offsets)($a0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a0
    lw $v0, 0x0($v0)
    lui $a0, %hi(coaster_paths)
    lw $a0, %lo(coaster_paths)($a0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    sw $a0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x14($s4)
    sw $zero, 0x4($s4)
    sw $s7, 0x78($s4)
    sw $zero, 0x28($s4)
    lw $v0, 0x0($s5)
    nop
    sw $v0, 0x2C($s4)
    lw $v0, 0x4($s5)
    nop
    sw $v0, 0x30($s4)
    lw $v0, 0x8($s5)
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $a0, %lo(coaster_path)($at)
    sw $zero, 0x50($s4)
    j .L800A4854
     sw $v0, 0x34($s4)
.L800A483C:
    lw $v0, 0x14($s4)
    lw $v1, 0x28($s4)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x1
    sw $v0, 0x14($s4)
    sw $v1, 0x28($s4)
.L800A4854:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     lui $v0, 0x2
    ori $v0, $v0, 0xFFFD
    addiu $a1, $zero, -0x64
    addiu $s1, $sp, 0x48
    addu $a2, $s1, $zero
    lui $s2, %hi(coaster_car_position)
    addiu $s2, $s2, %lo(coaster_car_position)
    addiu $s3, $sp, 0x58
    addu $a3, $s3, $zero
    lw $a0, 0x0($s2)
    lw $s0, 0x28($s4)
    jal GetTrackPlace
     addu $a0, $a0, $v0
    lw $t1, 0x2C($s4)
    lw $v0, 0x48($sp)
    nop
    subu $v0, $v0, $t1
    mult $s0, $v0
    lw $t0, 0x30($s4)
    lw $v0, 0x4C($sp)
    mflo $a0
    subu $v0, $v0, $t0
    mult $s0, $v0
    lw $a3, 0x34($s4)
    lw $v0, 0x50($sp)
    mflo $v1
    subu $v0, $v0, $a3
    mult $s0, $v0
    lui $t2, 0x3
    ori $t2, $t2, 0xFFFC
    addiu $a1, $zero, -0x64
    addu $a2, $s1, $zero
    sra $a0, $a0, 7
    addu $t1, $t1, $a0
    sw $t1, 0x0($s5)
    sra $v1, $v1, 7
    addu $t0, $t0, $v1
    sw $t0, 0x4($s5)
    mflo $v0
    sra $v0, $v0, 7
    addu $a3, $a3, $v0
    sw $a3, 0x8($s5)
    lw $a0, 0x0($s2)
    addu $a3, $s3, $zero
    jal GetTrackPlace
     addu $a0, $a0, $t2
    lw $v1, 0x0($s5)
    lw $v0, 0x48($sp)
    nop
    subu $s2, $v1, $v0
    mult $s2, $s2
    lw $v1, 0x4($s5)
    lw $v0, 0x4C($sp)
    mflo $a1
    subu $s0, $v1, $v0
    mult $s0, $s0
    lw $v1, 0x8($s5)
    lw $v0, 0x50($sp)
    mflo $a0
    subu $s1, $v1, $v0
    mult $s1, $s1
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lw $v0, 0x14($s4)
    nop
    slti $v0, $v0, 0x81
    bne $v0, $zero, .L800A5DF4
     nop
    lui $a0, %hi(coaster_score)
    addiu $a0, $a0, %lo(coaster_score)
    lw $v1, 0x0($a0)
    nop
    slti $v0, $v1, 0x6
    bne $v0, $zero, .L800A499C
     addiu $v0, $v1, -0x5
    j .L800A49A0
     sw $v0, 0x0($a0)
.L800A499C:
    sw $zero, 0x0($a0)
.L800A49A0:
    j .L800A5DF4
     sw $zero, 0xC($s4)
.L800A49A8:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A4A44
     nop
    lw $a0, 0x94($s4)
    nop
    beq $a0, $zero, .L800A49D0
     sll $a0, $a0, 16
    jal PlayCoasterSound
     sra $a0, $a0, 16
.L800A49D0:
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a0, %hi(coaster_path_offsets)
    lw $a0, %lo(coaster_path_offsets)($a0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a0
    lw $v0, 0x0($v0)
    lui $a0, %hi(coaster_paths)
    lw $a0, %lo(coaster_paths)($a0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    sw $a0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x14($s4)
    sw $zero, 0x4($s4)
    sw $zero, 0x28($s4)
    lw $v0, 0xC8($s5)
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $a0, %lo(coaster_path)($at)
    addiu $v0, $v0, -0x2
    sll $v0, $v0, 16
    j .L800A4A54
     sw $v0, 0x2C($s4)
.L800A4A44:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A4A54:
    lui $a0, %hi(coaster_step)
    addiu $a0, $a0, %lo(coaster_step)
    lw $v0, 0x5C($s4)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4A88
     nop
    lw $v0, 0x28($s4)
    lw $v1, 0x1C($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x28($s4)
.L800A4A88:
    lw $v0, 0x58($s4)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4AA4
     nop
    sw $zero, 0xC($s4)
.L800A4AA4:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     nop
    lw $v0, 0x4($s4)
    nop
    beq $v0, $zero, .L800A4ACC
     nop
    jal HitCoasterTarget
     addu $a0, $s5, $zero
.L800A4ACC:
    lw $a0, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800A6A00
     addu $a2, $s5, $zero
    lw $a1, 0xCC($s5)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
    sh $zero, 0x18($s5)
    sh $zero, 0x1A($s5)
    j .L800A6A00
     sh $zero, 0x1C($s5)
.L800A4B00:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A4B9C
     nop
    lw $a0, 0x94($s4)
    nop
    beq $a0, $zero, .L800A4B28
     sll $a0, $a0, 16
    jal PlayCoasterSound
     sra $a0, $a0, 16
.L800A4B28:
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a0, %hi(coaster_path_offsets)
    lw $a0, %lo(coaster_path_offsets)($a0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a0
    lw $v0, 0x0($v0)
    lui $a0, %hi(coaster_paths)
    lw $a0, %lo(coaster_paths)($a0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    sw $a0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x14($s4)
    sw $zero, 0x4($s4)
    sw $zero, 0x28($s4)
    lw $v0, 0xC8($s5)
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $a0, %lo(coaster_path)($at)
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    j .L800A4BAC
     sw $v0, 0x2C($s4)
.L800A4B9C:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A4BAC:
    lw $v0, 0x28($s4)
    lw $v1, 0x1C($s4)
    lw $a0, 0x54($s4)
    addu $v1, $v0, $v1
    bne $a0, $s7, .L800A4C00
     sw $v1, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A4BDC
     nop
    break 7
.L800A4BDC:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4BF4
     lui $at, 0x8000
    bne $v1, $at, .L800A4BF4
     nop
    break 6
.L800A4BF4:
    mfhi $v1
    nop
    sw $v1, 0x28($s4)
.L800A4C00:
    lw $v1, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4C1C
     nop
    sw $zero, 0xC($s4)
.L800A4C1C:
    lw $v0, 0x58($s4)
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4C3C
     nop
    sw $zero, 0xC($s4)
.L800A4C3C:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     addu $a2, $s5, $zero
    lw $a0, 0x28($s4)
    lw $a1, 0xCC($s5)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
    lw $v1, 0x5C($s4)
    lhu $v0, 0x18($s5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($s5)
    lw $v1, 0x60($s4)
    lhu $v0, 0x1A($s5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($s5)
    lw $v1, 0x64($s4)
    lhu $v0, 0x1C($s5)
    nop
    addu $v0, $v0, $v1
    j .L800A5DF4
     sh $v0, 0x1C($s5)
.L800A4C9C:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A4D38
     nop
    lw $a0, 0x94($s4)
    nop
    beq $a0, $zero, .L800A4CC4
     sll $a0, $a0, 16
    jal PlayCoasterSound
     sra $a0, $a0, 16
.L800A4CC4:
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a0, %hi(coaster_path_offsets)
    lw $a0, %lo(coaster_path_offsets)($a0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a0
    lw $v0, 0x0($v0)
    lui $a0, %hi(coaster_paths)
    lw $a0, %lo(coaster_paths)($a0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    sw $a0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x14($s4)
    sw $zero, 0x4($s4)
    sw $zero, 0x28($s4)
    lw $v0, 0xC8($s5)
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $a0, %lo(coaster_path)($at)
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    j .L800A4D48
     sw $v0, 0x2C($s4)
.L800A4D38:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A4D48:
    lw $v0, 0x28($s4)
    lw $v1, 0x1C($s4)
    lw $a0, 0x54($s4)
    addu $v1, $v0, $v1
    bne $a0, $s7, .L800A4D9C
     sw $v1, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A4D78
     nop
    break 7
.L800A4D78:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4D90
     lui $at, 0x8000
    bne $v1, $at, .L800A4D90
     nop
    break 6
.L800A4D90:
    mfhi $v1
    nop
    sw $v1, 0x28($s4)
.L800A4D9C:
    lw $v1, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4DB8
     nop
    sw $zero, 0xC($s4)
.L800A4DB8:
    lw $v0, 0x58($s4)
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4DD8
     nop
    sw $zero, 0xC($s4)
.L800A4DD8:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     addu $a2, $s5, $zero
    lw $a0, 0x28($s4)
    lw $a1, 0xCC($s5)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
    lui $a0, 0x1
    lw $v1, 0x28($s4)
    lw $v0, 0xC8($s5)
    addu $v1, $v1, $a0
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A4E20
     nop
    break 7
.L800A4E20:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4E38
     lui $at, 0x8000
    bne $v1, $at, .L800A4E38
     nop
    break 6
.L800A4E38:
    mfhi $a0
    addiu $a2, $sp, 0x18
    lw $a1, 0xCC($s5)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
    lw $v1, 0x18($sp)
    lw $v0, 0x0($s5)
    nop
    subu $s2, $v1, $v0
    mult $s2, $s2
    lw $v1, 0x20($sp)
    lw $v0, 0x8($s5)
    mflo $a1
    subu $s1, $v1, $v0
    mult $s1, $s1
    lw $v1, 0x1C($sp)
    lw $v0, 0x4($s5)
    nop
    subu $s0, $v1, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addu $a0, $s0, $zero
    jal ratan2
     addu $a1, $v0, $zero
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    jal ratan2
     sh $v0, 0x18($s5)
    subu $v0, $zero, $v0
    addiu $v0, $v0, -0x400
    sh $v0, 0x1A($s5)
    j .L800A5DF4
     sh $zero, 0x1C($s5)
.L800A4EC0:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A4F4C
     nop
    lw $a0, 0x94($s4)
    nop
    beq $a0, $zero, .L800A4EE8
     sll $a0, $a0, 16
    jal PlayCoasterSound
     sra $a0, $a0, 16
.L800A4EE8:
    lui $v0, %hi(coaster_loaded_track_offsets)
    lw $v0, %lo(coaster_loaded_track_offsets)($v0)
    lui $v1, %hi(coaster_loaded_track_lengths)
    lw $v1, %lo(coaster_loaded_track_lengths)($v1)
    lui $a0, %hi(coaster_tracks)
    lw $a0, %lo(coaster_tracks)($a0)
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $a0, $a0, $v0
    sw $a0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x14($s4)
    sw $zero, 0x4($s4)
    sw $zero, 0x28($s4)
    lw $v0, 0xC8($s5)
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $a0, %lo(coaster_path)($at)
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    j .L800A4F5C
     sw $v0, 0x2C($s4)
.L800A4F4C:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A4F5C:
    lw $v0, 0x28($s4)
    lw $v1, 0x1C($s4)
    lw $a0, 0x54($s4)
    addu $v1, $v0, $v1
    bne $a0, $s7, .L800A4FB0
     sw $v1, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A4F8C
     nop
    break 7
.L800A4F8C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A4FA4
     lui $at, 0x8000
    bne $v1, $at, .L800A4FA4
     nop
    break 6
.L800A4FA4:
    mfhi $v1
    nop
    sw $v1, 0x28($s4)
.L800A4FB0:
    lw $v1, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4FCC
     nop
    sw $zero, 0xC($s4)
.L800A4FCC:
    lw $v0, 0x58($s4)
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A4FEC
     nop
    sw $zero, 0xC($s4)
.L800A4FEC:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     lui $v0, 0x3
    ori $v0, $v0, 0xFFFC
    ori $a1, $zero, 0xA
    addu $a2, $s5, $zero
    lui $a0, %hi(coaster_car_position)
    lw $a0, %lo(coaster_car_position)($a0)
    addiu $a3, $s5, 0x18
    jal GetTrackPlace
     addu $a0, $a0, $v0
    lw $v0, 0x4($s4)
    ori $t3, $zero, 0x1
    j .L800A5DF8
     sb $t3, 0x70($sp)
.L800A502C:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A50C0
     nop
    lw $a0, 0x94($s4)
    nop
    beq $a0, $zero, .L800A5054
     sll $a0, $a0, 16
    jal PlayCoasterSound
     sra $a0, $a0, 16
.L800A5054:
    addu $a0, $zero, $zero
    addu $a2, $s5, $zero
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a1, %hi(coaster_path_offsets)
    lw $a1, %lo(coaster_path_offsets)($a1)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a1
    lw $a1, 0x0($v0)
    lui $v0, %hi(coaster_paths)
    lw $v0, %lo(coaster_paths)($v0)
    lw $v1, 0x0($v1)
    addu $v0, $v0, $a1
    sw $v0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x4($s4)
    lw $a1, 0xCC($s5)
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $v0, %lo(coaster_path)($at)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
.L800A50C0:
    lui $a0, %hi(coaster_step)
    addiu $a0, $a0, %lo(coaster_step)
    lw $v0, 0x58($s4)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A50E4
     nop
    sw $zero, 0xC($s4)
.L800A50E4:
    lw $v0, 0x5C($s4)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A510C
     nop
    lw $v0, 0x2C($s4)
    nop
    addiu $v0, $v0, 0x4
    sw $v0, 0x2C($s4)
.L800A510C:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     nop
    lw $v1, 0x4($s5)
    lw $v0, 0x2C($s4)
    nop
    addu $v1, $v1, $v0
    blez $v1, .L800A5DF4
     sw $v1, 0x4($s5)
    j .L800A5DF4
     sw $zero, 0xC($s4)
.L800A513C:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A51EC
     nop
    lw $a0, 0x94($s4)
    nop
    beq $a0, $zero, .L800A5164
     sll $a0, $a0, 16
    jal PlayCoasterSound
     sra $a0, $a0, 16
.L800A5164:
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a0, %hi(coaster_path_offsets)
    lw $a0, %lo(coaster_path_offsets)($a0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a0
    lw $v0, 0x0($v0)
    lui $a0, %hi(coaster_paths)
    lw $a0, %lo(coaster_paths)($a0)
    lw $a1, 0x0($v1)
    addu $a0, $a0, $v0
    sw $a0, 0xCC($s5)
    sw $a1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x4($s4)
    sw $zero, 0x28($s4)
    lw $v0, 0xC8($s5)
    lw $v1, 0x5C($s4)
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    sw $v0, 0x2C($s4)
    sh $v1, 0x18($s5)
    lw $v0, 0x60($s4)
    nop
    sh $v0, 0x1A($s5)
    lw $v0, 0x64($s4)
    lui $at, %hi(coaster_path_length)
    sw $a1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $a0, %lo(coaster_path)($at)
    sh $v0, 0x1C($s5)
.L800A51EC:
    lw $v0, 0x28($s4)
    lw $v1, 0x1C($s4)
    lw $a0, 0x54($s4)
    addu $v1, $v0, $v1
    bne $a0, $s7, .L800A5240
     sw $v1, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800A521C
     nop
    break 7
.L800A521C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A5234
     lui $at, 0x8000
    bne $v1, $at, .L800A5234
     nop
    break 6
.L800A5234:
    mfhi $v1
    nop
    sw $v1, 0x28($s4)
.L800A5240:
    lw $v1, 0x28($s4)
    lw $v0, 0x2C($s4)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A525C
     nop
    sw $zero, 0xC($s4)
.L800A525C:
    lw $v0, 0x58($s4)
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A527C
     ori $s0, $zero, 0x5
    sw $zero, 0xC($s4)
.L800A527C:
    lw $v1, 0x68($s4)
    lhu $v0, 0x18($s5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($s5)
    lw $v1, 0x6C($s4)
    lhu $v0, 0x1A($s5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($s5)
    lw $v1, 0x70($s4)
    lhu $v0, 0x1C($s5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1C($s5)
    lw $v0, 0x78($s4)
    nop
    bne $v0, $s0, .L800A52EC
     nop
    lw $v0, 0x88($s4)
    lw $v1, 0xD4($s5)
    sll $v0, $v0, 2
    lui $at, %hi(D_800D189C)
    addiu $at, $at, %lo(D_800D189C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x0($v1)
.L800A52EC:
    lw $v0, 0x88($s4)
    nop
    bne $v0, $s7, .L800A5300
     nop
    sw $zero, 0x88($s4)
.L800A5300:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     addu $a2, $s5, $zero
    lw $a0, 0x28($s4)
    lw $a1, 0xCC($s5)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
    lw $v0, 0x4($s4)
    nop
    beq $v0, $zero, .L800A6A00
     nop
    lw $v0, 0x78($s4)
    nop
    bne $v0, $s0, .L800A5358
     nop
    lui $v0, %hi(coaster_speed)
    lw $v0, %lo(coaster_speed)($v0)
    nop
    slti $v0, $v0, 0x4015
    beq $v0, $zero, .L800A5360
     nop
.L800A5358:
    jal HitCoasterTarget
     addu $a0, $s5, $zero
.L800A5360:
    lw $v1, 0x78($s4)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800A6A00
     nop
    j .L800A6A00
     sw $s7, 0x88($s4)
.L800A5378:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A547C
     nop
    lw $a0, 0x94($s4)
    nop
    beq $a0, $zero, .L800A53A0
     sll $a0, $a0, 16
    jal PlayCoasterSound
     sra $a0, $a0, 16
.L800A53A0:
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a0, %hi(coaster_path_offsets)
    lw $a0, %lo(coaster_path_offsets)($a0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a0
    lw $a0, 0x0($v1)
    lw $v1, 0x0($v0)
    lui $v0, %hi(coaster_paths)
    lw $v0, %lo(coaster_paths)($v0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(coaster_path_length)
    sw $a0, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $v0, %lo(coaster_path)($at)
    sw $v0, 0xCC($s5)
    sw $a0, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    jal func_80042BE0
     sw $zero, 0x4($s4)
    lw $a1, 0x5C($s4)
    nop
    div $zero, $v0, $a1
    bne $a1, $zero, .L800A5418
     nop
    break 7
.L800A5418:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800A5430
     lui $at, 0x8000
    bne $v0, $at, .L800A5430
     nop
    break 6
.L800A5430:
    mfhi $v1
    addu $a0, $zero, $zero
    sw $zero, 0x2C($s4)
    sw $zero, 0x30($s4)
    sll $v1, $v1, 1
    subu $v1, $v1, $a1
    addiu $v1, $v1, -0x1
    sw $v1, 0x28($s4)
    lw $v0, 0xC8($s5)
    addu $a2, $s5, $zero
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    sw $v0, 0x34($s4)
    lw $a1, 0xCC($s5)
    addu $a3, $zero, $zero
    sh $zero, 0x18($s5)
    sh $zero, 0x1A($s5)
    jal GetTargetPathPlace
     sh $zero, 0x1C($s5)
.L800A547C:
    lw $v0, 0x30($s4)
    lw $a0, 0x1C($s4)
    lw $v1, 0x34($s4)
    addu $v0, $v0, $a0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800A549C
     sw $v0, 0x30($s4)
    sw $zero, 0xC($s4)
.L800A549C:
    lw $v0, 0x58($s4)
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A54BC
     nop
    sw $zero, 0xC($s4)
.L800A54BC:
    lw $v1, 0x2C($s4)
    lw $v0, 0x28($s4)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A54DC
     addiu $v0, $v1, -0x5
    sw $v0, 0x2C($s4)
    lw $v1, 0x2C($s4)
.L800A54DC:
    lw $v0, 0x28($s4)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A54F4
     addiu $v0, $v1, 0x5
    sw $v0, 0x2C($s4)
.L800A54F4:
    lw $v0, 0x2C($s4)
    nop
    sh $v0, 0x18($s5)
    lw $v1, 0x60($s4)
    lhu $v0, 0x1A($s5)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($s5)
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     addu $a2, $s5, $zero
    lw $a0, 0x30($s4)
    lw $a1, 0xCC($s5)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
    j .L800A5DF4
     nop
.L800A553C:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A5558
     nop
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x4($s4)
.L800A5558:
    lw $v0, 0x58($s4)
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5578
     nop
    sw $zero, 0xC($s4)
.L800A5578:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     nop
    j .L800A5DF4
     nop
.L800A5590:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A5620
     addu $a0, $zero, $zero
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a1, %hi(coaster_path_offsets)
    lw $a1, %lo(coaster_path_offsets)($a1)
    lui $t0, %hi(coaster_paths)
    lw $t0, %lo(coaster_paths)($t0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a1
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $t0, $t0, $v0
    sw $t0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x4($s4)
    lw $a1, 0xCC($s5)
    lw $v0, 0x5C($s4)
    addu $a2, $s5, $zero
    sh $v0, 0x18($s5)
    lw $v0, 0x60($s4)
    addu $a3, $zero, $zero
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $t0, %lo(coaster_path)($at)
    sh $zero, 0x1C($s5)
    jal GetTargetPathPlace
     sh $v0, 0x1A($s5)
    sw $zero, 0x28($s4)
.L800A5620:
    lui $a0, %hi(coaster_step)
    addiu $a0, $a0, %lo(coaster_step)
    lw $v0, 0x58($s4)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5644
     nop
    sw $zero, 0xC($s4)
.L800A5644:
    lw $v0, 0x64($s4)
    lw $v1, 0x0($a0)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5578
     nop
    lw $v0, 0x28($s4)
    lw $a0, 0x6C($s4)
    addiu $v1, $v0, 0x1
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800A5578
     sw $v1, 0x28($s4)
    lw $v1, 0x68($s4)
    lhu $v0, 0x18($s5)
    nop
    addu $v0, $v0, $v1
    j .L800A5578
     sh $v0, 0x18($s5)
.L800A568C:
    jal PlayCoasterSound
     ori $a0, $zero, 0x8E
    lw $v0, 0x5C($s4)
    nop
    blez $v0, .L800A5708
     addu $s3, $zero, $zero
    lui $s0, %hi(coaster_new_target)
    addiu $s0, $s0, %lo(coaster_new_target)
    ori $s1, $zero, 0x3446
    addu $a0, $s0, $zero
.L800A56B4:
    addiu $v0, $zero, -0x2710
    sw $v0, 0x4($s0)
    ori $v0, $zero, 0x20CB
    sw $v0, 0x8($s0)
    ori $v0, $zero, 0xC
    sw $v0, 0x28($s0)
    ori $v0, $zero, 0x2A
    sw $s1, 0x0($s0)
    sw $s7, 0x38($s0)
    sw $v0, 0x30($s0)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    lw $v0, 0x5C($s4)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800A56B4
     addu $a0, $s0, $zero
.L800A5708:
    lh $v0, 0xD8($s5)
    nop
    beq $v0, $fp, .L800A574C
     nop
    lui $v0, %hi(coaster_target_count)
    lhu $v0, %lo(coaster_target_count)($v0)
    lw $a0, 0xD4($s5)
    addiu $v0, $v0, -0x1
    lui $at, %hi(coaster_target_count)
    sh $v0, %lo(coaster_target_count)($at)
    jal FreeCoasterInstance
     nop
    lh $a0, 0xD8($s5)
    jal ReturnTargetSlot
     nop
    sh $fp, 0xD8($s5)
    sh $zero, 0xDA($s5)
.L800A574C:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A5820
     ori $v0, $zero, 0x64
    sw $zero, 0x4($s4)
    sw $v0, 0xC($s4)
    sw $zero, 0x10($s4)
    jal func_80042BE0
     sw $zero, 0x14($s4)
    lui $s0, 0x8888
    ori $s0, $s0, 0x8889
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x1E
    jal func_80042BE0
     sw $v0, 0x28($s4)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    jal func_80042BE0
     sw $v0, 0x2C($s4)
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x1E
    j .L800A5830
     sw $v0, 0x30($s4)
.L800A5820:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A5830:
    lw $v0, 0x2C($s4)
    lw $v1, 0x28($s4)
    addiu $v0, $v0, 0x1
    sw $v0, 0x2C($s4)
    lw $v0, 0x0($s5)
    nop
    addu $v0, $v0, $v1
.L800A584C:
    sw $v0, 0x0($s5)
    lw $v0, 0x4($s5)
    lw $v1, 0x2C($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($s5)
    lw $a0, 0x30($s4)
    lhu $v0, 0x18($s5)
    lhu $v1, 0x1A($s5)
    addiu $v0, $v0, 0xA
    sh $v0, 0x18($s5)
    lhu $v0, 0x1C($s5)
    addiu $v1, $v1, 0x190
    sh $v1, 0x1A($s5)
    lw $v1, 0x8($s5)
    addiu $v0, $v0, 0xC8
.L800A588C:
    addu $v1, $v1, $a0
    sh $v0, 0x1C($s5)
    sw $v1, 0x8($s5)
.L800A5898:
    lw $v0, 0xC($s4)
    nop
    addiu $v0, $v0, -0x1
    bne $v0, $zero, .L800A6A00
     sw $v0, 0xC($s4)
    j .L800A69BC
     nop
.L800A58B4:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A5930
     addu $a0, $zero, $zero
    addu $a2, $s5, $zero
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a1, %hi(coaster_path_offsets)
    lw $a1, %lo(coaster_path_offsets)($a1)
    lui $t0, %hi(coaster_paths)
    lw $t0, %lo(coaster_paths)($t0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a1
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $t0, $t0, $v0
    sw $t0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x4($s4)
    sw $zero, 0x28($s4)
    lw $a1, 0xCC($s5)
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $t0, %lo(coaster_path)($at)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
.L800A5930:
    lw $v0, 0x58($s4)
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5950
     nop
    sw $zero, 0xC($s4)
.L800A5950:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     nop
    lw $v0, 0x4($s5)
    lw $v1, 0x5C($s4)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x4($s5)
    lw $v1, 0x5C($s4)
    lw $v0, 0x60($s4)
    nop
    subu $v1, $v1, $v0
    bgez $v1, .L800A6A00
     sw $v1, 0x5C($s4)
    jal PlayCoasterSound
     ori $a0, $zero, 0x98
    addu $s3, $zero, $zero
    lui $s6, %hi(D_800D1CAC)
    addiu $s6, $s6, %lo(D_800D1CAC)
.L800A59A0:
    lw $s0, 0x0($s5)
    lw $s1, 0x4($s5)
    lw $s2, 0x8($s5)
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    addiu $a0, $s6, -0x28
    mult $v0, $v1
    ori $v1, $zero, 0x9
    sw $v1, 0x0($s6)
    sra $v1, $v0, 31
    sw $s7, 0x10($s6)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    sll $s2, $s2, 16
    sra $s2, $s2, 16
    lui $at, %hi(coaster_new_target)
    sw $s0, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $s1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $s2, %lo(D_800D1C8C)($at)
    mfhi $a2
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x44
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    slti $v0, $s3, 0x14
    bne $v0, $zero, .L800A59A0
     nop
    j .L800A6A00
     sw $zero, 0xC($s4)
.L800A5A58:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A5B20
     ori $v0, $zero, 0x64
    sw $zero, 0x4($s4)
    sw $v0, 0xC($s4)
    sw $zero, 0x10($s4)
    jal func_80042BE0
     sw $zero, 0x14($s4)
    lui $s0, 0x8888
    ori $s0, $s0, 0x8889
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x1E
    jal func_80042BE0
     sw $v0, 0x28($s4)
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x1E
    jal func_80042BE0
     sw $v0, 0x2C($s4)
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, -0x1E
    j .L800A5B30
     sw $v0, 0x30($s4)
.L800A5B20:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A5B30:
    lw $v0, 0x0($s5)
    lw $v1, 0x28($s4)
    j .L800A584C
     addu $v0, $v0, $v1
.L800A5B40:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A5BD0
     nop
    jal PlayCoasterSound
     ori $a0, $zero, 0xA
    addu $a0, $zero, $zero
    addu $a2, $s5, $zero
    lbu $v0, 0x18($s4)
    lui $v1, %hi(coaster_path_lengths)
    lw $v1, %lo(coaster_path_lengths)($v1)
    lui $a1, %hi(coaster_path_offsets)
    lw $a1, %lo(coaster_path_offsets)($a1)
    lui $t0, %hi(coaster_paths)
    lw $t0, %lo(coaster_paths)($t0)
    sll $v0, $v0, 2
    addu $v1, $v0, $v1
    addu $v0, $v0, $a1
    lw $v0, 0x0($v0)
    lw $v1, 0x0($v1)
    addu $t0, $t0, $v0
    addiu $v0, $zero, -0x46
    sw $t0, 0xCC($s5)
    sw $v1, 0xC8($s5)
    sw $zero, 0x10($s4)
    sw $s7, 0xC($s4)
    sw $zero, 0x4($s4)
    sw $zero, 0x14($s4)
    sw $v0, 0x28($s4)
    lw $a1, 0xCC($s5)
    lui $at, %hi(coaster_path_length)
    sw $v1, %lo(coaster_path_length)($at)
    lui $at, %hi(coaster_path)
    sw $t0, %lo(coaster_path)($at)
    jal GetTargetPathPlace
     addu $a3, $zero, $zero
.L800A5BD0:
    lw $v0, 0x28($s4)
    lw $v1, 0x14($s4)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x1
    sw $v0, 0x28($s4)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800A5D7C
     sw $v1, 0x14($s4)
    lw $v0, 0x5C($s4)
    nop
    blez $v0, .L800A5D08
     addu $s3, $zero, $zero
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
    lui $s6, %hi(D_800D1CAC)
    addiu $s6, $s6, %lo(D_800D1CAC)
.L800A5C10:
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    mult $v0, $s2
    sra $v1, $v0, 31
    lw $s1, 0x4($s5)
    lw $s0, 0x0($s5)
    addiu $s1, $s1, 0x1F4
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $s0, $s0, $v0
    jal func_80042BE0
     addiu $s0, $s0, -0x32
    addiu $a0, $s6, -0x28
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s2
    lw $a3, 0x8($s5)
    ori $v1, $zero, 0xF
    lui $at, %hi(coaster_new_target)
    sw $s0, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $s1, %lo(D_800D1C88)($at)
    sw $v1, 0x0($s6)
    ori $v1, $zero, 0x2A
    sw $v1, 0x8($s6)
    sra $v1, $v0, 31
    sw $s7, 0x10($s6)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    mfhi $a2
    sra $a2, $a2, 5
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a3, $a3, $v0
    addiu $a3, $a3, -0x32
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    lui $at, %hi(D_800D1C8C)
    sw $a3, %lo(D_800D1C8C)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    lw $v0, 0x5C($s4)
    nop
    slt $v0, $s3, $v0
    bne $v0, $zero, .L800A5C10
     nop
.L800A5D08:
    lui $a3, %hi(D_800D1CAC)
    addiu $a3, $a3, %lo(D_800D1CAC)
    addiu $a0, $a3, -0x28
    lw $v1, 0x4($s5)
    lw $a2, 0x8($s5)
    lh $t0, 0x0($s5)
    ori $v0, $zero, 0x10
    sw $v0, 0x0($a3)
    ori $v0, $zero, 0x29
    lui $at, %hi(D_800D1CBC)
    sw $s7, %lo(D_800D1CBC)($at)
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lui $at, %hi(coaster_new_target)
    sw $t0, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $v1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $a2, %lo(D_800D1C8C)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
.L800A5D7C:
    lw $v0, 0x28($s4)
    nop
    bgez $v0, .L800A5D9C
     nop
    lhu $v0, 0x1A($s5)
    nop
    addiu $v0, $v0, 0x14
    sh $v0, 0x1A($s5)
.L800A5D9C:
    lw $v1, 0x28($s4)
    ori $v0, $zero, 0x50
    bne $v1, $v0, .L800A5DB0
     nop
    sw $zero, 0xC($s4)
.L800A5DB0:
    lw $v0, 0x4($s5)
    lw $v1, 0x28($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($s5)
    lw $v0, 0x58($s4)
    lui $v1, %hi(coaster_step)
    lw $v1, %lo(coaster_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A5DE4
     nop
    sw $zero, 0xC($s4)
.L800A5DE4:
    lw $v0, 0xC($s4)
    nop
    beq $v0, $zero, .L800A69BC
     nop
.L800A5DF4:
    lw $v0, 0x4($s4)
.L800A5DF8:
    nop
    beq $v0, $zero, .L800A6A00
     nop
    jal HitCoasterTarget
     addu $a0, $s5, $zero
    j .L800A6A00
     nop
.L800A5E14:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A5ED4
     ori $v0, $zero, 0xC8
    sw $zero, 0x4($s4)
    sw $v0, 0xC($s4)
    sw $zero, 0x10($s4)
    jal func_80042BE0
     sw $zero, 0x14($s4)
    lui $s0, 0x6666
    ori $s0, $s0, 0x6667
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x28
    jal func_80042BE0
     sw $v0, 0x28($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x28
    jal func_80042BE0
     sw $v0, 0x2C($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x28
    subu $v0, $zero, $v0
    j .L800A5EE4
     sw $v0, 0x30($s4)
.L800A5ED4:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A5EE4:
    lw $v0, 0x30($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x30($s4)
    lhu $v0, 0x18($s5)
    lhu $v1, 0x1C($s5)
    addiu $v0, $v0, 0x1E0
    sh $v0, 0x18($s5)
    lhu $v0, 0x1A($s5)
    addiu $v1, $v1, 0x262
    sh $v1, 0x1C($s5)
    addiu $v0, $v0, 0x28
    sh $v0, 0x1A($s5)
    lw $v0, 0x0($s5)
    lw $v1, 0x28($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($s5)
    lw $v0, 0x4($s5)
    lw $v1, 0x30($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($s5)
    lw $v0, 0x8($s5)
    lw $v1, 0x2C($s4)
    nop
    addu $v0, $v0, $v1
    j .L800A5898
     sw $v0, 0x8($s5)
.L800A5F58:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A5F84
     ori $v0, $zero, 0xC8
    sw $v0, 0xC($s4)
    addiu $v0, $zero, -0x3C
    sw $zero, 0x4($s4)
    sw $zero, 0x10($s4)
    sw $zero, 0x14($s4)
    j .L800A5F94
     sw $v0, 0x28($s4)
.L800A5F84:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A5F94:
    lw $v0, 0x14($s4)
    nop
    slti $v0, $v0, 0x15
    bne $v0, $zero, .L800A5898
     nop
    lw $v0, 0x4($s5)
    lw $v1, 0x28($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($s5)
    lw $v0, 0x28($s4)
    nop
    addiu $v0, $v0, 0x1
    j .L800A5898
     sw $v0, 0x28($s4)
.L800A5FD0:
    lui $v0, %hi(coaster_car_place)
    lw $v0, %lo(coaster_car_place)($v0)
    nop
    sw $v0, 0x0($s5)
    lui $v0, %hi(D_800A83BC)
    lw $v0, %lo(D_800A83BC)($v0)
    nop
    addiu $v0, $v0, -0x9C4
    sw $v0, 0x4($s5)
    lui $v0, %hi(D_800A83C0)
    lw $v0, %lo(D_800A83C0)($v0)
    ori $t3, $zero, 0x3E8
    sh $t3, 0x78($sp)
    sh $zero, 0x18($s5)
    sh $zero, 0x1A($s5)
    sh $zero, 0x1C($s5)
    j .L800A6A00
     sw $v0, 0x8($s5)
.L800A6018:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A603C
     ori $v0, $zero, 0x14
    sw $v0, 0xC($s4)
    sw $zero, 0x10($s4)
    sw $zero, 0x14($s4)
    j .L800A604C
     sw $zero, 0x4($s4)
.L800A603C:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A604C:
    lui $a3, %hi(D_800D1CAC)
    addiu $a3, $a3, %lo(D_800D1CAC)
    addiu $a0, $a3, -0x28
    lw $v1, 0x4($s5)
    lw $a2, 0x8($s5)
    lh $t0, 0x0($s5)
    ori $v0, $zero, 0xCA
    sw $v0, 0x0($a3)
    ori $v0, $zero, 0x2A
    lui $at, %hi(D_800D1CBC)
    sw $s7, %lo(D_800D1CBC)($at)
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lui $at, %hi(coaster_new_target)
    sw $t0, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $v1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $a2, %lo(D_800D1C8C)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    j .L800A5898
     nop
.L800A60C8:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A6188
     nop
    ori $v0, $zero, 0x32
    sw $zero, 0x4($s4)
    sw $v0, 0xC($s4)
    sw $zero, 0x10($s4)
    jal func_80042BE0
     sw $zero, 0x14($s4)
    lui $s0, 0x6666
    ori $s0, $s0, 0x6667
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xA
    jal func_80042BE0
     sw $v0, 0x28($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x14
    jal func_80042BE0
     sw $v0, 0x2C($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xA
    j .L800A6198
     sw $v0, 0x30($s4)
.L800A6188:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A6198:
    lw $v0, 0x0($s5)
    lw $v1, 0x28($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($s5)
    lw $v0, 0x4($s5)
    lw $v1, 0x2C($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($s5)
    lw $a0, 0x30($s4)
    lhu $v0, 0x18($s5)
    lhu $v1, 0x1A($s5)
    addiu $v0, $v0, 0xA
    sh $v0, 0x18($s5)
    lhu $v0, 0x1C($s5)
    addiu $v1, $v1, 0x64
    sh $v1, 0x1A($s5)
    lw $v1, 0x8($s5)
    j .L800A588C
     addiu $v0, $v0, 0x14
.L800A61EC:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A62C0
     ori $v0, $zero, 0x32
    sw $zero, 0x4($s4)
    sw $v0, 0xC($s4)
    sw $zero, 0x10($s4)
    jal func_80042BE0
     sw $zero, 0x14($s4)
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042BE0
     sw $v0, 0x28($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042BE0
     sw $v0, 0x2C($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    j .L800A62D0
     sw $v0, 0x30($s4)
.L800A62C0:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A62D0:
    lw $v0, 0x0($s5)
    lw $v1, 0x28($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($s5)
    lw $v0, 0x4($s5)
    lw $v1, 0x2C($s4)
    lhu $a0, 0x1C($s5)
    addu $v0, $v0, $v1
    sw $v0, 0x4($s5)
    lhu $v0, 0x18($s5)
    lw $a1, 0x30($s4)
    lw $v1, 0x8($s5)
    sh $a0, 0x1C($s5)
    sh $v0, 0x18($s5)
    lhu $v0, 0x1A($s5)
    addu $v1, $v1, $a1
    sw $v1, 0x8($s5)
    addiu $v0, $v0, 0x12C
    j .L800A5898
     sh $v0, 0x1A($s5)
.L800A6324:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A6340
     nop
    sw $zero, 0x10($s4)
    j .L800A6350
     sw $zero, 0x14($s4)
.L800A6340:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A6350:
    lui $a2, %hi(coaster_speed)
    addiu $a2, $a2, %lo(coaster_speed)
    lw $v1, 0x0($a2)
    lw $v0, 0x58($s4)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A6380
     nop
    lw $v0, 0x50($s4)
    nop
    subu $v0, $v1, $v0
    sw $v0, 0x0($a2)
.L800A6380:
    lw $v0, 0x0($a2)
    nop
    bgez $v0, .L800A63E8
     ori $v1, $zero, 0xFD
    lui $v0, %hi(D_800D1CAC)
    addiu $v0, $v0, %lo(D_800D1CAC)
    addiu $a0, $v0, -0x28
    sw $zero, 0x0($a2)
    lui $at, %hi(coaster_new_target)
    sw $zero, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $zero, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $zero, %lo(D_800D1C8C)($at)
    sw $v1, 0x0($v0)
    ori $v0, $zero, 0x1D
    lui $at, %hi(D_800D1CBC)
    sw $s7, %lo(D_800D1CBC)($at)
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
.L800A63E8:
    lw $v1, 0x14($s4)
    lw $v0, 0x54($s4)
    nop
    slt $v0, $v0, $v1
.L800A63F8:
    beq $v0, $zero, .L800A6A00
     nop
    j .L800A69BC
     nop
.L800A6408:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A6434
     addiu $a0, $zero, -0x1
    sw $zero, 0x10($s4)
    sw $zero, 0x14($s4)
    jal VSync
     sw $zero, 0x28($s4)
    sw $v0, 0x2C($s4)
    j .L800A6444
     sw $zero, 0x30($s4)
.L800A6434:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A6444:
    lw $v0, 0x28($s4)
    nop
    bne $v0, $zero, .L800A6460
     nop
    lui $at, %hi(coaster_speed)
    sw $zero, %lo(coaster_speed)($at)
    lw $v0, 0x28($s4)
.L800A6460:
    nop
    bne $v0, $s7, .L800A6498
     nop
    lui $a0, %hi(coaster_speed)
    addiu $a0, $a0, %lo(coaster_speed)
    lw $v0, 0x0($a0)
    lw $v1, 0x54($s4)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0x30($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x30($s4)
.L800A6498:
    jal VSync
     addiu $a0, $zero, -0x1
    lw $v1, 0x2C($s4)
    lw $a0, 0x50($s4)
    subu $v0, $v0, $v1
    slt $a0, $a0, $v0
    beq $a0, $zero, .L800A64BC
     nop
    sw $s7, 0x28($s4)
.L800A64BC:
    lw $v1, 0x30($s4)
    lw $v0, 0x58($s4)
    j .L800A63F8
     slt $v0, $v0, $v1
.L800A64CC:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A6550
     ori $v1, $zero, 0x3
    lui $v0, %hi(D_800D1CAC)
    addiu $v0, $v0, %lo(D_800D1CAC)
    addiu $a0, $v0, -0x28
    sw $zero, 0x10($s4)
    sw $zero, 0x14($s4)
    lui $at, %hi(coaster_new_target)
    sw $zero, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $zero, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $zero, %lo(D_800D1C8C)($at)
    sw $v1, 0x0($v0)
    ori $v0, $zero, 0x3B
    lui $at, %hi(coaster_speed)
    sw $zero, %lo(coaster_speed)($at)
    lui $at, %hi(coaster_picture_is_on)
    sb $s7, %lo(coaster_picture_is_on)($at)
    lui $at, %hi(D_800D1CBC)
    sw $s7, %lo(D_800D1CBC)($at)
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    j .L800A6564
     ori $a1, $zero, 0x1
.L800A6550:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
    ori $a1, $zero, 0x1
.L800A6564:
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    ori $v1, $zero, 0x140
    lw $v0, 0x14($s4)
    lw $t3, 0x60($sp)
    sll $v0, $v0, 1
    nor $a2, $zero, $v0
    lw $s2, 0x4374($t3)
    ori $v0, $zero, 0xF0
    addu $a0, $s2, $zero
    sh $zero, 0x8($s2)
    sh $zero, 0xA($s2)
    sh $v1, 0x10($s2)
    sh $zero, 0x12($s2)
    sh $zero, 0x18($s2)
    sh $v0, 0x1A($s2)
    sh $v1, 0x20($s2)
    sh $v0, 0x22($s2)
    sb $a2, 0x4($s2)
    sb $a2, 0x5($s2)
    sb $a2, 0x6($s2)
    sb $a2, 0xC($s2)
    sb $a2, 0xD($s2)
    sb $a2, 0xE($s2)
    sb $a2, 0x14($s2)
    sb $a2, 0x15($s2)
    sb $a2, 0x16($s2)
    sb $a2, 0x1C($s2)
    sb $a2, 0x1D($s2)
    jal SetSemiTrans
     sb $a2, 0x1E($s2)
    addu $a1, $zero, $zero
    lui $s1, 0xFF00
    lw $t3, 0x60($sp)
    lw $v1, 0x0($s2)
    lw $v0, 0x4098($t3)
    and $v1, $v1, $s1
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    and $v1, $s2, $s0
    lw $v0, 0x4098($t3)
    lw $s3, 0x437C($t3)
    addiu $s2, $s2, 0x24
    sw $s2, 0x4374($t3)
    and $v0, $v0, $s1
    or $v0, $v0, $v1
    sw $v0, 0x4098($t3)
    sb $zero, 0x4($s3)
    sb $zero, 0x5($s3)
    sb $zero, 0x6($s3)
    lui $v0, %hi(coaster_fade_page)
    lhu $v0, %lo(coaster_fade_page)($v0)
    lui $v1, %hi(coaster_fade_colours)
    lhu $v1, %lo(coaster_fade_colours)($v1)
    addu $a0, $s3, $zero
    sh $zero, 0x8($s3)
    sh $zero, 0xA($s3)
    sh $zero, 0x10($s3)
    sh $zero, 0x12($s3)
    sh $zero, 0x18($s3)
    sh $zero, 0x1A($s3)
    sh $zero, 0x20($s3)
    sh $zero, 0x22($s3)
    sh $v0, 0x16($s3)
    jal SetSemiTrans
     sh $v1, 0xE($s3)
    lw $t3, 0x60($sp)
    lw $v1, 0x0($s3)
    lw $v0, 0x409C($t3)
    and $v1, $v1, $s1
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    and $s0, $s3, $s0
    sw $v1, 0x0($s3)
    lw $v0, 0x409C($t3)
    addiu $s3, $s3, 0x28
    sw $s3, 0x437C($t3)
    and $v0, $v0, $s1
    or $v0, $v0, $s0
    sw $v0, 0x409C($t3)
    lw $v0, 0x14($s4)
    nop
    slti $v0, $v0, 0x7E
    bne $v0, $zero, .L800A6A00
     nop
    lh $v0, 0xD8($s5)
    nop
    beq $v0, $fp, .L800A6704
     ori $v0, $zero, 0x4000
    lui $v0, %hi(coaster_target_count)
    lhu $v0, %lo(coaster_target_count)($v0)
    lw $a0, 0xD4($s5)
    addiu $v0, $v0, -0x1
    lui $at, %hi(coaster_target_count)
    sh $v0, %lo(coaster_target_count)($at)
    jal FreeCoasterInstance
     nop
    lh $a0, 0xD8($s5)
    jal ReturnTargetSlot
     nop
    sh $fp, 0xD8($s5)
    sh $zero, 0xDA($s5)
    ori $v0, $zero, 0x4000
.L800A6704:
    lui $at, %hi(coaster_speed)
    sw $v0, %lo(coaster_speed)($at)
    j .L800A6A00
     nop
.L800A6714:
    lw $v0, 0x10($s4)
    nop
    bne $v0, $s7, .L800A6744
     ori $a1, $zero, 0x1
    sw $zero, 0x10($s4)
    sw $zero, 0x14($s4)
    lui $at, %hi(coaster_speed)
    sw $zero, %lo(coaster_speed)($at)
    jal FadeCoasterSounds
     nop
    j .L800A6754
     ori $a1, $zero, 0x1
.L800A6744:
    lw $v0, 0x14($s4)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x14($s4)
.L800A6754:
    lui $s0, 0xFF
    ori $s0, $s0, 0xFFFF
    ori $v1, $zero, 0x140
    lw $v0, 0x14($s4)
    lw $t3, 0x60($sp)
    sll $a2, $v0, 1
    lw $s2, 0x4374($t3)
    ori $v0, $zero, 0xF0
    addu $a0, $s2, $zero
    sh $zero, 0x8($s2)
    sh $zero, 0xA($s2)
    sh $v1, 0x10($s2)
    sh $zero, 0x12($s2)
    sh $zero, 0x18($s2)
    sh $v0, 0x1A($s2)
    sh $v1, 0x20($s2)
    sh $v0, 0x22($s2)
    sb $a2, 0x4($s2)
    sb $a2, 0x5($s2)
    sb $a2, 0x6($s2)
    sb $a2, 0xC($s2)
    sb $a2, 0xD($s2)
    sb $a2, 0xE($s2)
    sb $a2, 0x14($s2)
    sb $a2, 0x15($s2)
    sb $a2, 0x16($s2)
    sb $a2, 0x1C($s2)
    sb $a2, 0x1D($s2)
    jal SetSemiTrans
     sb $a2, 0x1E($s2)
    addu $a1, $zero, $zero
    lui $s1, 0xFF00
    lw $t3, 0x60($sp)
    lw $v1, 0x0($s2)
    lw $v0, 0x4098($t3)
    and $v1, $v1, $s1
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    and $v1, $s2, $s0
    lw $v0, 0x4098($t3)
    lw $s3, 0x437C($t3)
    addiu $s2, $s2, 0x24
    sw $s2, 0x4374($t3)
    and $v0, $v0, $s1
    or $v0, $v0, $v1
    sw $v0, 0x4098($t3)
    sb $zero, 0x4($s3)
    sb $zero, 0x5($s3)
    sb $zero, 0x6($s3)
    lui $v0, %hi(coaster_fade_page)
    lhu $v0, %lo(coaster_fade_page)($v0)
    lui $v1, %hi(coaster_fade_colours)
    lhu $v1, %lo(coaster_fade_colours)($v1)
    addu $a0, $s3, $zero
    sh $zero, 0x8($s3)
    sh $zero, 0xA($s3)
    sh $zero, 0x10($s3)
    sh $zero, 0x12($s3)
    sh $zero, 0x18($s3)
    sh $zero, 0x1A($s3)
    sh $zero, 0x20($s3)
    sh $zero, 0x22($s3)
    sh $v0, 0x16($s3)
    jal SetSemiTrans
     sh $v1, 0xE($s3)
    lw $t3, 0x60($sp)
    lw $v1, 0x0($s3)
    lw $v0, 0x409C($t3)
    and $v1, $v1, $s1
    and $v0, $v0, $s0
    or $v1, $v1, $v0
    and $s0, $s3, $s0
    sw $v1, 0x0($s3)
    lw $v0, 0x409C($t3)
    addiu $s3, $s3, 0x28
    sw $s3, 0x437C($t3)
    and $v0, $v0, $s1
    or $v0, $v0, $s0
    sw $v0, 0x409C($t3)
    lw $v0, 0x14($s4)
    nop
    slti $v0, $v0, 0x80
    bne $v0, $zero, .L800A6A00
     nop
    lh $v0, 0xD8($s5)
    nop
    beq $v0, $fp, .L800A68F0
     ori $v0, $zero, 0x4000
    lui $v0, %hi(coaster_target_count)
    lhu $v0, %lo(coaster_target_count)($v0)
    lw $a0, 0xD4($s5)
    addiu $v0, $v0, -0x1
    lui $at, %hi(coaster_target_count)
    sh $v0, %lo(coaster_target_count)($at)
    jal FreeCoasterInstance
     nop
    lh $a0, 0xD8($s5)
    jal ReturnTargetSlot
     nop
    sh $fp, 0xD8($s5)
    sh $zero, 0xDA($s5)
    ori $v0, $zero, 0x4000
.L800A68F0:
    lui $at, %hi(coaster_speed)
    sw $v0, %lo(coaster_speed)($at)
    lui $at, %hi(coaster_picture_is_on)
    sb $zero, %lo(coaster_picture_is_on)($at)
    lui $at, %hi(coaster_is_over)
    sb $s7, %lo(coaster_is_over)($at)
    j .L800A6A00
     nop
.L800A6910:
    lui $v0, %hi(coaster_score)
    lw $v0, %lo(coaster_score)($v0)
    lw $v1, 0x50($s4)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A69BC
     ori $v0, $zero, 0x12C
    lui $a0, %hi(coaster_new_target)
    addiu $a0, $a0, %lo(coaster_new_target)
    lui $at, %hi(D_800D1CFC)
    sw $v0, %lo(D_800D1CFC)($at)
    ori $v0, $zero, 0x190
    lui $at, %hi(D_800D1D00)
    sw $v0, %lo(D_800D1D00)($at)
    lui $at, %hi(D_800D1D04)
    sw $zero, %lo(D_800D1D04)($at)
    lw $v1, 0x4($s5)
    lw $a2, 0x8($s5)
    lh $a3, 0x0($s5)
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800D1CAC)
    sw $v0, %lo(D_800D1CAC)($at)
    ori $v0, $zero, 0x1E
    lui $at, %hi(D_800D1CBC)
    sw $s7, %lo(D_800D1CBC)($at)
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lui $at, %hi(coaster_new_target)
    sw $a3, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $v1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $a2, %lo(D_800D1C8C)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
.L800A69BC:
    lh $v0, 0xD8($s5)
    nop
    beq $v0, $fp, .L800A6A00
     nop
    lui $v0, %hi(coaster_target_count)
    lhu $v0, %lo(coaster_target_count)($v0)
    lw $a0, 0xD4($s5)
    addiu $v0, $v0, -0x1
    lui $at, %hi(coaster_target_count)
    sh $v0, %lo(coaster_target_count)($at)
    jal FreeCoasterInstance
     nop
    lh $a0, 0xD8($s5)
    jal ReturnTargetSlot
     nop
    sh $fp, 0xD8($s5)
    sh $zero, 0xDA($s5)
.L800A6A00:
    lw $v1, 0xD4($s5)
    lw $v0, 0x0($s5)
    lui $s0, %hi(coaster_turn_order)
    lbu $s0, %lo(coaster_turn_order)($s0)
    sw $v0, 0x18($v1)
    lw $v1, 0xD4($s5)
    lw $v0, 0x4($s5)
    nop
    sw $v0, 0x1C($v1)
    lw $v1, 0xD4($s5)
    lw $v0, 0x8($s5)
    bne $s0, $zero, .L800A6A44
     sw $v0, 0x20($v1)
    lw $a1, 0xD4($s5)
    addiu $a0, $s5, 0x18
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x4
.L800A6A44:
    bne $s0, $s7, .L800A6A60
     ori $v0, $zero, 0x2
    lw $a1, 0xD4($s5)
    addiu $a0, $s5, 0x18
    jal RotMatrixZYX
     addiu $a1, $a1, 0x4
    ori $v0, $zero, 0x2
.L800A6A60:
    bne $s0, $v0, .L800A6A74
     addiu $a0, $s5, 0x18
    lw $a1, 0xD4($s5)
    jal RotMatrix
     addiu $a1, $a1, 0x4
.L800A6A74:
    lbu $s0, 0x70($sp)
    nop
    bne $s0, $zero, .L800A6A9C
     addu $a3, $zero, $zero
    lw $a0, 0x60($sp)
    lhu $t3, 0x78($sp)
    sw $s5, 0x10($sp)
    lw $a1, 0xD4($s5)
    jal DrawCoasterTarget
     addu $a2, $t3, $zero
.L800A6A9C:
    bne $s0, $s7, .L800A6ABC
     addu $a3, $zero, $zero
    lw $a0, 0x60($sp)
    lhu $t3, 0x78($sp)
    sw $s5, 0x10($sp)
    lw $a1, 0xD4($s5)
    jal CoasterDrawCar
     addu $a2, $t3, $zero
.L800A6ABC:
    lw $t3, 0x68($sp)
    nop
    addiu $t3, $t3, 0x1
    slti $v0, $t3, 0x64
    bne $v0, $zero, .L800A4734
     sw $t3, 0x68($sp)
    lw $ra, 0xB4($sp)
    lw $fp, 0xB0($sp)
    lw $s7, 0xAC($sp)
    lw $s6, 0xA8($sp)
    lw $s5, 0xA4($sp)
    lw $s4, 0xA0($sp)
    lw $s3, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xB8
    jr $ra
     nop

# @table jet 800A0010 D_800A0010
.section .rodata.D_800A0010, "a", @progbits
.globl D_800A0010
D_800A0010:
    .word .L800A4B00
    .word .L800A4C9C
    .word .L800A5378
    .word .L800A5FD0
    .word .L800A502C
    .word .L800A513C
    .word .L800A6A00
    .word .L800A5590
    .word .L800A58B4
    .word .L800A5A58
    .word .L800A4EC0
    .word .L800A568C
    .word .L800A574C
    .word .L800A5590
    .word .L800A5B40
    .word .L800A5E14
    .word .L800A5F58
    .word .L800A49A8
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A47A0
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6018
    .word .L800A60C8
    .word .L800A61EC
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A553C
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6A00
    .word .L800A6910
    .word .L800A6A00
    .word .L800A64CC
    .word .L800A6714
    .word .L800A6408
    .word .L800A6324

# @routine jet 800A6B08 HitCoasterTarget
# WHAT IT DOES: Takes from a target what the beams do to it.
# HOW: The harm is a thirty-second of the power, but 1 at least. While something is left a spark flies off.
# Entry: the target. Exit: DestroyCoasterTarget is called when nothing is left.
.section .text.HitCoasterTarget, "ax", @progbits
.globl HitCoasterTarget
HitCoasterTarget:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(coaster_power)
    lhu $v0, %lo(coaster_power)($v0)
    addu $a3, $a0, $zero
    srl $v1, $v0, 5
    andi $v0, $v1, 0xFF
    bne $v0, $zero, .L800A6B2C
     sw $ra, 0x10($sp)
    ori $v1, $zero, 0x1
.L800A6B2C:
    lw $v0, 0xAC($a3)
    andi $v1, $v1, 0xFF
    subu $v0, $v0, $v1
    bgez $v0, .L800A6B50
     sw $v0, 0xAC($a3)
    jal DestroyCoasterTarget
     addu $a0, $a3, $zero
    j .L800A6BC8
     nop
.L800A6B50:
    lui $a2, %hi(D_800D1CAC)
    addiu $a2, $a2, %lo(D_800D1CAC)
    addiu $a0, $a2, -0x28
    lw $v1, 0x4($a3)
    lw $a1, 0x8($a3)
    lh $a3, 0x0($a3)
    ori $v0, $zero, 0xCA
    sw $v0, 0x0($a2)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800D1CBC)
    sw $v0, %lo(D_800D1CBC)($at)
    ori $v0, $zero, 0x3F
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lui $at, %hi(D_800D1C8C)
    sw $a1, %lo(D_800D1C8C)($at)
    lui $at, %hi(coaster_new_target)
    sw $a3, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $v1, %lo(D_800D1C88)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
.L800A6BC8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine jet 800A6BD8 DestroyCoasterTarget
# WHAT IT DOES: Shoots a target down: gives its points and lets it break in its own way.
# HOW: params[10] is that way. 1 and 2 break into 3 pieces, 5 into 100. 3 stays and turns by one step, so that it can
#      give its points again and again. 4 is gone without any pieces. params[0] are the points, params[18] the sound.
# Entry: the target. Exit: the score is 9999 at most.
.section .text.DestroyCoasterTarget, "ax", @progbits
.globl DestroyCoasterTarget
DestroyCoasterTarget:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s5, 0x24($sp)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0xA0($s4)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A6D40
     addiu $s5, $s4, 0x28
    lui $v0, %hi(coaster_score)
    addiu $v0, $v0, %lo(coaster_score)
    lw $v1, 0x0($v0)
    lw $a0, 0x78($s4)
    nop
    addu $v1, $v1, $a0
    sw $v1, 0x0($v0)
    lh $a0, 0xC0($s4)
    lui $s6, %hi(D_800D1CAC)
    addiu $s6, $s6, %lo(D_800D1CAC)
    jal PlayCoasterSound
     addu $s3, $zero, $zero
    sw $zero, 0x34($s4)
.L800A6C44:
    lw $s0, 0x0($s4)
    lw $s1, 0x4($s4)
    lw $s2, 0x8($s4)
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    addiu $a0, $s6, -0x28
    mult $v0, $v1
    ori $v1, $zero, 0xCA
    sw $v1, 0x0($s6)
    ori $v1, $zero, 0x1
    sw $v1, 0x10($s6)
    sra $v1, $v0, 31
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    sll $s2, $s2, 16
    sra $s2, $s2, 16
    lui $at, %hi(coaster_new_target)
    sw $s0, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $s1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $s2, %lo(D_800D1C8C)($at)
    mfhi $a2
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3F
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L800A6C44
     ori $v0, $zero, 0x64
    lw $v1, 0xD4($s4)
    lui $at, %hi(coaster_shot_frames)
    sh $v0, %lo(coaster_shot_frames)($at)
    lhu $a0, 0x28($v1)
    lw $v1, 0x50($s5)
    ori $v0, $zero, 0x1
    lui $at, %hi(coaster_shot_is_shown)
    sb $v0, %lo(coaster_shot_is_shown)($at)
    lui $at, %hi(coaster_shot_turn)
    sh $zero, %lo(coaster_shot_turn)($at)
    lui $at, %hi(D_800EE18E)
    sh $zero, %lo(D_800EE18E)($at)
    lui $at, %hi(D_800EE190)
    sh $zero, %lo(D_800EE190)($at)
    lui $at, %hi(coaster_shot_points)
    sh $v1, %lo(coaster_shot_points)($at)
    lui $at, %hi(coaster_shot_model)
    sh $a0, %lo(coaster_shot_model)($at)
.L800A6D40:
    lw $v1, 0x78($s5)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800A6E88
     ori $v0, $zero, 0x3
    lui $v0, %hi(coaster_score)
    addiu $v0, $v0, %lo(coaster_score)
    lw $v1, 0x0($v0)
    lw $a0, 0x50($s5)
    nop
    addu $v1, $v1, $a0
    sw $v1, 0x0($v0)
    lh $a0, 0x98($s5)
    lui $s6, %hi(D_800D1CAC)
    addiu $s6, $s6, %lo(D_800D1CAC)
    jal PlayCoasterSound
     addu $s3, $zero, $zero
    sw $zero, 0xC($s5)
.L800A6D84:
    lw $s0, 0x0($s4)
    lw $s1, 0x4($s4)
    lw $s2, 0x8($s4)
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    addiu $a0, $s6, -0x28
    mult $v0, $v1
    ori $v1, $zero, 0xCB
    sw $v1, 0x0($s6)
    ori $v1, $zero, 0x1
    sw $v1, 0x10($s6)
    sra $v1, $v0, 31
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    sll $s2, $s2, 16
    sra $s2, $s2, 16
    lui $at, %hi(coaster_new_target)
    sw $s0, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $s1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $s2, %lo(D_800D1C8C)($at)
    mfhi $a2
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3C
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L800A6D84
     ori $v0, $zero, 0x64
    lw $v1, 0xD4($s4)
    lui $at, %hi(coaster_shot_frames)
    sh $v0, %lo(coaster_shot_frames)($at)
    lhu $a0, 0x28($v1)
    lw $v1, 0x50($s5)
    ori $v0, $zero, 0x1
    lui $at, %hi(coaster_shot_is_shown)
    sb $v0, %lo(coaster_shot_is_shown)($at)
    lui $at, %hi(coaster_shot_turn)
    sh $zero, %lo(coaster_shot_turn)($at)
    lui $at, %hi(D_800EE18E)
    sh $zero, %lo(D_800EE18E)($at)
    lui $at, %hi(D_800EE190)
    sh $zero, %lo(D_800EE190)($at)
    lui $at, %hi(coaster_shot_points)
    sh $v1, %lo(coaster_shot_points)($at)
    lui $at, %hi(coaster_shot_model)
    sh $a0, %lo(coaster_shot_model)($at)
    lw $v1, 0x78($s5)
    ori $v0, $zero, 0x3
.L800A6E88:
    bne $v1, $v0, .L800A6EC0
     nop
    lui $a0, %hi(coaster_score)
    addiu $a0, $a0, %lo(coaster_score)
    lw $v0, 0x0($a0)
    lw $v1, 0x50($s5)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v1, 0x7C($s5)
    lhu $v0, 0x18($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($s4)
.L800A6EC0:
    lw $v1, 0x78($s5)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800A6F50
     ori $v0, $zero, 0x5
    lui $a0, %hi(coaster_score)
    addiu $a0, $a0, %lo(coaster_score)
    lw $v0, 0x0($a0)
    lw $v1, 0x50($s5)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $a0, 0x98($s5)
    jal PlayCoasterSound
     nop
    sw $zero, 0xC($s5)
    lw $v1, 0xD4($s4)
    ori $v0, $zero, 0x64
    lui $at, %hi(coaster_shot_frames)
    sh $v0, %lo(coaster_shot_frames)($at)
    lhu $a0, 0x28($v1)
    lw $v1, 0x50($s5)
    ori $v0, $zero, 0x1
    lui $at, %hi(coaster_shot_is_shown)
    sb $v0, %lo(coaster_shot_is_shown)($at)
    lui $at, %hi(coaster_shot_turn)
    sh $zero, %lo(coaster_shot_turn)($at)
    lui $at, %hi(D_800EE18E)
    sh $zero, %lo(D_800EE18E)($at)
    lui $at, %hi(D_800EE190)
    sh $zero, %lo(D_800EE190)($at)
    lui $at, %hi(coaster_shot_points)
    sh $v1, %lo(coaster_shot_points)($at)
    lui $at, %hi(coaster_shot_model)
    sh $a0, %lo(coaster_shot_model)($at)
    lw $v1, 0x78($s5)
    ori $v0, $zero, 0x5
.L800A6F50:
    bne $v1, $v0, .L800A7088
     nop
    lui $v0, %hi(coaster_score)
    addiu $v0, $v0, %lo(coaster_score)
    lw $v1, 0x0($v0)
    lw $a0, 0x50($s5)
    nop
    addu $v1, $v1, $a0
    sw $v1, 0x0($v0)
    lh $a0, 0x98($s5)
    lui $s6, %hi(D_800D1CAC)
    addiu $s6, $s6, %lo(D_800D1CAC)
    jal PlayCoasterSound
     addu $s3, $zero, $zero
    sw $zero, 0xC($s5)
.L800A6F8C:
    lw $s0, 0x0($s4)
    lw $s1, 0x4($s4)
    lw $s2, 0x8($s4)
    jal func_80042BE0
     addiu $s3, $s3, 0x1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    addiu $a0, $s6, -0x28
    mult $v0, $v1
    ori $v1, $zero, 0xCB
    sw $v1, 0x0($s6)
    ori $v1, $zero, 0x1
    sw $v1, 0x10($s6)
    sra $v1, $v0, 31
    lui $at, %hi(D_800D1CB0)
    sw $zero, %lo(D_800D1CB0)($at)
    lui $at, %hi(D_800D1D2C)
    sw $zero, %lo(D_800D1D2C)($at)
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    sll $s2, $s2, 16
    sra $s2, $s2, 16
    lui $at, %hi(coaster_new_target)
    sw $s0, %lo(coaster_new_target)($at)
    lui $at, %hi(D_800D1C88)
    sw $s1, %lo(D_800D1C88)($at)
    lui $at, %hi(D_800D1C8C)
    sw $s2, %lo(D_800D1C8C)($at)
    mfhi $a2
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3F
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_800D1CB4)
    sw $v0, %lo(D_800D1CB4)($at)
    jal AddCoasterTarget
     addu $a1, $zero, $zero
    slti $v0, $s3, 0x64
    bne $v0, $zero, .L800A6F8C
     ori $v0, $zero, 0x64
    lw $v1, 0xD4($s4)
    lui $at, %hi(coaster_shot_frames)
    sh $v0, %lo(coaster_shot_frames)($at)
    lhu $a0, 0x28($v1)
    lw $v1, 0x50($s5)
    ori $v0, $zero, 0x1
    lui $at, %hi(coaster_shot_is_shown)
    sb $v0, %lo(coaster_shot_is_shown)($at)
    lui $at, %hi(coaster_shot_turn)
    sh $zero, %lo(coaster_shot_turn)($at)
    lui $at, %hi(D_800EE18E)
    sh $zero, %lo(D_800EE18E)($at)
    lui $at, %hi(D_800EE190)
    sh $zero, %lo(D_800EE190)($at)
    lui $at, %hi(coaster_shot_points)
    sh $v1, %lo(coaster_shot_points)($at)
    lui $at, %hi(coaster_shot_model)
    sh $a0, %lo(coaster_shot_model)($at)
.L800A7088:
    lui $v1, %hi(coaster_score)
    addiu $v1, $v1, %lo(coaster_score)
    lw $v0, 0x0($v1)
    nop
    slti $v0, $v0, 0x2710
    bne $v0, $zero, .L800A70A8
     ori $v0, $zero, 0x270F
    sw $v0, 0x0($v1)
.L800A70A8:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
