# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A6480 UpdateRiderAnimation
# WHAT IT DOES: Moves the rider's animation on by a frame.
# HOW: When something happened that the script waits for, the script goes on at the row that was named for it. When the
#      present pose is reached, rows are run until one of them says that it is enough for this frame. A step has 64
#      rows of four bytes, the first byte is the kind of the row.
# Entry: the rider's step. Exit: the pose to be drawn.
.section .text.UpdateRiderAnimation, "ax", @progbits
.globl UpdateRiderAnimation
UpdateRiderAnimation:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    j .L800A64D0
     sw $s0, 0x10($sp)
.L800A6494:
    lui $at, %hi(script_event_rows)
    addu $at, $at, $v1
    lbu $v0, %lo(script_event_rows)($at)
    lui $at, %hi(script_row)
    sh $v0, %lo(script_row)($at)
    lui $at, %hi(script_events)
    addu $at, $at, $v1
    sb $zero, %lo(script_events)($at)
    lui $at, %hi(script_waits)
    addu $at, $at, $v1
    sb $zero, %lo(script_waits)($at)
    lui $at, %hi(pose_frames_left)
    sh $zero, %lo(pose_frames_left)($at)
    j .L800A6514
     nop
.L800A64D0:
    addu $v1, $zero, $zero
.L800A64D4:
    lui $at, %hi(script_waits)
    addu $at, $at, $v1
    lbu $v0, %lo(script_waits)($at)
    nop
    beq $v0, $zero, .L800A6504
     nop
    lui $at, %hi(script_events)
    addu $at, $at, $v1
    lbu $v0, %lo(script_events)($at)
    nop
    bne $v0, $zero, .L800A6494
     nop
.L800A6504:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L800A64D4
     nop
.L800A6514:
    lui $v0, %hi(pose_frames_left)
    lh $v0, %lo(pose_frames_left)($v0)
    nop
    bne $v0, $zero, .L800A6588
     nop
    lui $s1, %hi(rider_scripts)
    addiu $s1, $s1, %lo(rider_scripts)
    lui $s0, %hi(script_row_functions)
    addiu $s0, $s0, %lo(script_row_functions)
.L800A6538:
    lui $v0, %hi(D_800DB1E0)
    lbu $v0, %lo(D_800DB1E0)($v0)
    lui $v1, %hi(script_row)
    lh $v1, %lo(script_row)($v1)
    sll $v0, $v0, 8
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    addu $a0, $v0, $v1
    lbu $v1, 0x0($a0)
    nop
    sltiu $v0, $v1, 0xE
    beq $v0, $zero, .L800A6588
     sll $v0, $v1, 2
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    beq $v0, $zero, .L800A6538
     nop
.L800A6588:
    jal BlendRiderPose
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A65A8 RowStay
# WHAT IT DOES: Script row 0: stays where it is.
# HOW: The row's number does not change, so the same row is run again in the next frame.
# Entry: the row. Exit: 1, enough for this frame.
.section .text.RowStay, "ax", @progbits
.globl RowStay
RowStay:
    jr $ra
     ori $v0, $zero, 0x1

# @routine snobo 800A65B0 RowPose
# WHAT IT DOES: Script row: goes over into a pose.
# HOW: The row's second byte is the pose itself, not a step from the last one. The way there begins at the pose that
#      is shown now, and the next row is run only when the frames are over.
# Entry: the row with the pose, the frames it takes and the kind of movement. Exit: 1.
.section .text.RowPose, "ax", @progbits
.globl RowPose
RowPose:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a0)
    lui $at, %hi(pose_number)
    sh $v0, %lo(pose_number)($at)
    lbu $a1, 0x2($a0)
    lbu $a2, 0x3($a0)
    jal StartRiderPose
     addu $a0, $zero, $zero
    lui $v0, %hi(script_row)
    lhu $v0, %lo(script_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(script_row)
    sh $v0, %lo(script_row)($at)
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A6600 RowLoopBegin
# WHAT IT DOES: Script row: begins a loop. Up to three may lie in one another.
# HOW: The count of open loops goes up by one. The row behind this one and the row's count are kept at that place of
#      two small tables. With three loops open nothing changes, and the script stays at this row.
# Entry: the row with the count. Exit: 0 to go on, 1 when there are too many.
.section .text.RowLoopBegin, "ax", @progbits
.globl RowLoopBegin
RowLoopBegin:
    lui $v0, %hi(script_loop_depth)
    lh $v0, %lo(script_loop_depth)($v0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800A6680
     addiu $sp, $sp, -0x8
    addiu $v1, $v1, 0x1
    lui $at, %hi(script_loop_depth)
    sh $v1, %lo(script_loop_depth)($at)
    sll $v1, $v1, 16
    lui $v0, %hi(script_row)
    lbu $v0, %lo(script_row)($v0)
    sra $v1, $v1, 16
    addiu $v0, $v0, 0x1
    lui $at, %hi(script_loop_rows)
    addu $at, $at, $v1
    sb $v0, %lo(script_loop_rows)($at)
    lui $v1, %hi(script_loop_depth)
    lh $v1, %lo(script_loop_depth)($v1)
    lbu $v0, 0x1($a0)
    lui $at, %hi(script_loop_counts)
    addu $at, $at, $v1
    sb $v0, %lo(script_loop_counts)($at)
    lui $v1, %hi(script_row)
    lhu $v1, %lo(script_row)($v1)
    nop
    addiu $v1, $v1, 0x1
    lui $at, %hi(script_row)
    sh $v1, %lo(script_row)($at)
    j .L800A6684
     addu $v0, $zero, $zero
.L800A6680:
    ori $v0, $zero, 0x1
.L800A6684:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine snobo 800A6690 RowLoopEnd
# WHAT IT DOES: Script row: the end of a loop.
# HOW: While the count of the innermost loop is above 0, it gets one less and the script goes back to the loop's
#      first row. At 0 the loop is closed. So its rows run once more than the count says.
# Entry: the row. Exit: 0 to go on, 1 when there is no loop.
.section .text.RowLoopEnd, "ax", @progbits
.globl RowLoopEnd
RowLoopEnd:
    lui $a0, %hi(script_loop_depth)
    lh $a0, %lo(script_loop_depth)($a0)
    addiu $sp, $sp, -0x8
    bgtz $a0, .L800A66AC
     addu $v1, $a0, $zero
    j .L800A6710
     ori $v0, $zero, 0x1
.L800A66AC:
    lui $at, %hi(script_loop_counts)
    addu $at, $at, $a0
    lbu $v0, %lo(script_loop_counts)($at)
    nop
    beq $v0, $zero, .L800A66EC
     addiu $v0, $v0, -0x1
    lui $at, %hi(script_loop_counts)
    addu $at, $at, $a0
    sb $v0, %lo(script_loop_counts)($at)
    lui $v0, %hi(script_loop_depth)
    lh $v0, %lo(script_loop_depth)($v0)
    lui $at, %hi(script_loop_rows)
    addu $at, $at, $v0
    lbu $v0, %lo(script_loop_rows)($at)
    j .L800A6704
     nop
.L800A66EC:
    lui $v0, %hi(script_row)
    lhu $v0, %lo(script_row)($v0)
    addiu $v1, $v1, -0x1
    lui $at, %hi(script_loop_depth)
    sh $v1, %lo(script_loop_depth)($at)
    addiu $v0, $v0, 0x1
.L800A6704:
    lui $at, %hi(script_row)
    sh $v0, %lo(script_row)($at)
    addu $v0, $zero, $zero
.L800A6710:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine snobo 800A671C RowGoto
# WHAT IT DOES: Script row: goes to another row.
# HOW: The row's second byte becomes the number of the next row, which is run in the same frame. Loops that are open
#      stay open.
# Entry: the row with its number. Exit: 0.
.section .text.RowGoto, "ax", @progbits
.globl RowGoto
RowGoto:
    lbu $v0, 0x1($a0)
    lui $at, %hi(script_row)
    sh $v0, %lo(script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo 800A6730 RowWaitEvent
# WHAT IT DOES: Script row: waits for one of four things to happen, while the script goes on.
# HOW: Marks the thing as one that is waited for, forgets that it happened before, and keeps the row to go to. The
#      marks are looked at in every frame before the rows are.
# Entry: the row with the thing's number and the row to go to. Exit: 0.
.section .text.RowWaitEvent, "ax", @progbits
.globl RowWaitEvent
RowWaitEvent:
    lbu $v1, 0x1($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(script_waits)
    addu $at, $at, $v1
    sb $v0, %lo(script_waits)($at)
    lbu $v0, 0x1($a0)
    lui $at, %hi(script_events)
    addu $at, $at, $v0
    sb $zero, %lo(script_events)($at)
    lbu $v1, 0x1($a0)
    lbu $v0, 0x2($a0)
    lui $at, %hi(script_event_rows)
    addu $at, $at, $v1
    sb $v0, %lo(script_event_rows)($at)
    lui $v0, %hi(script_row)
    lhu $v0, %lo(script_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(script_row)
    sh $v0, %lo(script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo 800A6788 RowHold
# WHAT IT DOES: Script row: stays where it is, until something happens.
# HOW: The row's number does not change. Only a thing that the script waits for leads away from here.
# Entry: the row. Exit: 1.
.section .text.RowHold, "ax", @progbits
.globl RowHold
RowHold:
    jr $ra
     ori $v0, $zero, 0x1

# @routine snobo 800A6790 RowSetStep
# WHAT IT DOES: Script row: gives the rider another step.
# HOW: Writes the number over the present step. The mark of a step that is running is gone with it, so the next frame
#      begins the new step and its script.
# Entry: the row with the step. Exit: 1.
.section .text.RowSetStep, "ax", @progbits
.globl RowSetStep
RowSetStep:
    lbu $v0, 0x1($a0)
    lui $at, %hi(D_800DB1E0)
    sh $v0, %lo(D_800DB1E0)($at)
    jr $ra
     ori $v0, $zero, 0x1

# @routine snobo 800A67A4 RowJump
# WHAT IT DOES: Script row: lets the rider jump.
# HOW: The row's second byte times 256 is his speed upwards. He falls 0x1000 a frame faster from then on, and counts
#      as being in the air.
# Entry: the row with the height. Exit: 0.
.section .text.RowJump, "ax", @progbits
.globl RowJump
RowJump:
    lbu $v1, 0x1($a0)
    lui $a0, %hi(script_row)
    lhu $a0, %lo(script_row)($a0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_800DB214)
    sw $v0, %lo(D_800DB214)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800DB1E6)
    sh $v0, %lo(D_800DB1E6)($at)
    addiu $a0, $a0, 0x1
    subu $v1, $zero, $v1
    sll $v1, $v1, 8
    lui $at, %hi(D_800DB20C)
    sw $v1, %lo(D_800DB20C)($at)
    lui $at, %hi(script_row)
    sh $a0, %lo(script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo 800A67EC RowWaitButton
# WHAT IT DOES: Script row: waits for a button to be held, or to be let go.
# HOW: The second byte picks one of eight buttons from a table. When the third byte is not 0 the buttons are turned
#      over first, so that one let go counts. Until it is so the same row is run again in every frame.
# Entry: the row with the button and 0 for held. Exit: 0 when it is so, 1 when not.
.section .text.RowWaitButton, "ax", @progbits
.globl RowWaitButton
RowWaitButton:
    lbu $v0, 0x2($a0)
    lui $v1, %hi(snowboard_buttons_held)
    lhu $v1, %lo(snowboard_buttons_held)($v1)
    beq $v0, $zero, .L800A6804
     nop
    nor $v1, $zero, $v1
.L800A6804:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(script_buttons)
    addu $at, $at, $v0
    lhu $v0, %lo(script_buttons)($at)
    nop
    and $v0, $v1, $v0
    bne $v0, $zero, .L800A6834
     addu $v0, $zero, $zero
    j .L800A684C
     ori $v0, $zero, 0x1
.L800A6834:
    lui $v1, %hi(script_row)
    lhu $v1, %lo(script_row)($v1)
    nop
    addiu $v1, $v1, 0x1
    lui $at, %hi(script_row)
    sh $v1, %lo(script_row)($at)
.L800A684C:
    jr $ra
     nop

# @routine snobo 800A6854 RowChoose
# WHAT IT DOES: Script row: goes to the row that the choice script_choice names, or to the next one when it is 0.
# HOW: The choice is made by the rider's step or by the fall before it. Values of 1 to 3 pick one of the three bytes
#      behind the row's kind, which are the numbers of rows.
# Entry: the row with up to three numbers. Exit: 0.
.section .text.RowChoose, "ax", @progbits
.globl RowChoose
RowChoose:
    lui $v1, %hi(script_choice)
    lbu $v1, %lo(script_choice)($v1)
    nop
    beq $v1, $zero, .L800A6878
     nop
    addu $v0, $a0, $v1
    lbu $v0, 0x0($v0)
    j .L800A6888
     nop
.L800A6878:
    lui $v0, %hi(script_row)
    lhu $v0, %lo(script_row)($v0)
    nop
    addiu $v0, $v0, 0x1
.L800A6888:
    lui $at, %hi(script_row)
    sh $v0, %lo(script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo 800A6898 RowDropEvent
# WHAT IT DOES: Script row: waits no longer for a thing.
# HOW: Clears only the mark that the thing is waited for. Its row to go to stays in the table, but is not looked at
#      any more.
# Entry: the row with the thing's number. Exit: 0.
.section .text.RowDropEvent, "ax", @progbits
.globl RowDropEvent
RowDropEvent:
    lbu $v0, 0x1($a0)
    lui $at, %hi(script_waits)
    addu $at, $at, $v0
    sb $zero, %lo(script_waits)($at)
    lui $v0, %hi(script_row)
    lhu $v0, %lo(script_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(script_row)
    sh $v0, %lo(script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo 800A68C8 RowSignal
# WHAT IT DOES: Script row: sets the count script_signal, by which the rider's step knows what to do.
# HOW: The count is the row's second byte. Pushing off takes one from it in each frame; other steps only ask whether
#      it is 0.
# Entry: the row with the count. Exit: 0.
.section .text.RowSignal, "ax", @progbits
.globl RowSignal
RowSignal:
    lui $v0, %hi(script_row)
    lhu $v0, %lo(script_row)($v0)
    lbu $v1, 0x1($a0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(script_row)
    sh $v0, %lo(script_row)($at)
    lui $at, %hi(script_signal)
    sb $v1, %lo(script_signal)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo 800A68F0 RowSound
# WHAT IT DOES: Script row: plays a sound.
# HOW: The third byte picks one of eight sounds from a table. The sound driver gets it with command 39 and up, one
#      for each channel, and the fourth byte as the side, where 64 is the middle. The channel's volume is not set.
# Entry: the row with the channel, the sound and where it comes from. Exit: 0.
.section .text.RowSound, "ax", @progbits
.globl RowSound
RowSound:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a0)
    nop
    addiu $v0, $v0, 0x27
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lbu $v0, 0x3($a0)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(script_sound_values)
    addu $at, $at, $v0
    lhu $v0, %lo(script_sound_values)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lui $v1, %hi(script_row)
    lhu $v1, %lo(script_row)($v1)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    lui $at, %hi(script_row)
    sh $v1, %lo(script_row)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A6968 StartRiderPose
# WHAT IT DOES: Begins the way from the present pose to another one.
# HOW: A pose is 58 angles and an offset of three values. The present ones are kept, the new ones are copied from the
#      tables.
# Entry: a change of the pose's number, 0 for none; the frames; the kind of movement. Exit: nothing.
.section .text.StartRiderPose, "ax", @progbits
.globl StartRiderPose
StartRiderPose:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    beq $a0, $zero, .L800A69D0
     sw $ra, 0x18($sp)
    lui $v0, %hi(pose_number)
    lhu $v0, %lo(pose_number)($v0)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(pose_number)
    sh $v0, %lo(pose_number)($at)
    sll $v0, $v0, 16
    bgez $v0, .L800A69B0
     ori $v0, $zero, 0x74
    lui $at, %hi(pose_number)
    sh $v0, %lo(pose_number)($at)
.L800A69B0:
    lui $v0, %hi(pose_number)
    lh $v0, %lo(pose_number)($v0)
    nop
    slti $v0, $v0, 0x75
    bne $v0, $zero, .L800A69D0
     nop
    lui $at, %hi(pose_number)
    sh $zero, %lo(pose_number)($at)
.L800A69D0:
    lui $a0, %hi(pose_from)
    addiu $a0, $a0, %lo(pose_from)
    lui $a1, %hi(rider_pose)
    addiu $a1, $a1, %lo(rider_pose)
    jal CopyRiderPose
     nop
    lui $a1, %hi(pose_to)
    addiu $a1, $a1, %lo(pose_to)
    ori $a0, $zero, 0x1C
    lui $v0, %hi(pose_number)
    lh $v0, %lo(pose_number)($v0)
    addiu $a2, $zero, -0x1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(rider_poses)
    addiu $v0, $v0, %lo(rider_poses)
    addu $v1, $v1, $v0
.L800A6A20:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a0, $a0, -0x1
    sw $v0, 0x0($a1)
    bne $a0, $a2, .L800A6A20
     addiu $a1, $a1, 0x4
    lui $v1, %hi(pose_number)
    lh $v1, %lo(pose_number)($v1)
    lui $a2, %hi(pose_offset)
    addiu $a2, $a2, %lo(pose_offset)
    lui $a1, %hi(pose_offset_from)
    addiu $a1, $a1, %lo(pose_offset_from)
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $a0, 0x7($a1)
    swr $a0, 0x4($a1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(rider_pose_offsets)
    addu $at, $at, $v0
    lhu $v1, %lo(rider_pose_offsets)($at)
    lui $at, %hi(pose_offset_to)
    sh $v1, %lo(pose_offset_to)($at)
    lui $at, %hi(D_800D6EEA)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800D6EEA)($at)
    lui $at, %hi(D_800FFB0E)
    sh $v1, %lo(D_800FFB0E)($at)
    lui $at, %hi(D_800D6EEC)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800D6EEC)($at)
    lui $at, %hi(D_800FFB10)
    sh $v0, %lo(D_800FFB10)($at)
    sll $v0, $s1, 2
    lui $at, %hi(pose_easings)
    addu $at, $at, $v0
    lw $v0, %lo(pose_easings)($at)
    lui $at, %hi(pose_frames)
    sh $s0, %lo(pose_frames)($at)
    lui $at, %hi(pose_frames_left)
    sh $s0, %lo(pose_frames_left)($at)
    lui $at, %hi(pose_easing)
    sw $v0, %lo(pose_easing)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800A6AF8 CopyRiderPose
# WHAT IT DOES: Copies a pose.
# HOW: The pose's 58 angles are copied two at a time, as 29 whole words.
# Entry: where to, where from. Exit: nothing.
.section .text.CopyRiderPose, "ax", @progbits
.globl CopyRiderPose
CopyRiderPose:
    ori $v1, $zero, 0x1C
    addiu $a2, $zero, -0x1
.L800A6B00:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a0)
    bne $v1, $a2, .L800A6B00
     addiu $a0, $a0, 0x4
    jr $ra
     nop

# @routine snobo 800A6B20 BlendRiderPose
# WHAT IT DOES: Goes a frame further on the way from one pose to the other.
# HOW: The share of the way that is done goes through a function that makes the movement soft. Of the 58 angles only
#      57 are worked out.
# Entry: the two poses, the frames. Exit: the present pose and its offset.
.section .text.BlendRiderPose, "ax", @progbits
.globl BlendRiderPose
BlendRiderPose:
    lui $v0, %hi(pose_frames_left)
    lh $v0, %lo(pose_frames_left)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    beq $v0, $zero, .L800A6C68
     addu $v1, $v0, $zero
    addiu $v1, $v1, -0x1
    sll $a0, $v1, 16
    lui $v0, %hi(pose_frames)
    lh $v0, %lo(pose_frames)($v0)
    sra $a0, $a0, 16
    subu $a0, $v0, $a0
    sll $a0, $a0, 12
    div $zero, $a0, $v0
    bne $v0, $zero, .L800A6B64
     nop
    break 7
.L800A6B64:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A6B7C
     lui $at, 0x8000
    bne $a0, $at, .L800A6B7C
     nop
    break 6
.L800A6B7C:
    mflo $a0
    lui $v0, %hi(pose_easing)
    lw $v0, %lo(pose_easing)($v0)
    lui $at, %hi(pose_frames_left)
    sh $v1, %lo(pose_frames_left)($at)
    jalr $v0
     nop
    addu $t0, $v0, $zero
    bgez $t0, .L800A6BAC
     slti $v0, $t0, 0x1001
    j .L800A6BB8
     addu $t0, $zero, $zero
.L800A6BAC:
    bne $v0, $zero, .L800A6BB8
     nop
    ori $t0, $zero, 0x1000
.L800A6BB8:
    lui $a3, %hi(pose_from)
    addiu $a3, $a3, %lo(pose_from)
    lui $a2, %hi(pose_to)
    addiu $a2, $a2, %lo(pose_to)
    lui $a1, %hi(rider_pose)
    addiu $a1, $a1, %lo(rider_pose)
    ori $a0, $zero, 0x38
    addiu $t1, $zero, -0x1
.L800A6BD8:
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a3)
    nop
    subu $v0, $v0, $v1
    mult $v0, $t0
    addiu $a3, $a3, 0x2
    addiu $a2, $a2, 0x2
    addiu $a0, $a0, -0x1
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($a1)
    bne $a0, $t1, .L800A6BD8
     addiu $a1, $a1, 0x2
    lui $a3, %hi(pose_offset_from)
    addiu $a3, $a3, %lo(pose_offset_from)
    lui $a2, %hi(pose_offset_to)
    addiu $a2, $a2, %lo(pose_offset_to)
    lui $a1, %hi(pose_offset)
    addiu $a1, $a1, %lo(pose_offset)
    ori $a0, $zero, 0x2
    addiu $t1, $zero, -0x1
.L800A6C30:
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a3)
    nop
    subu $v0, $v0, $v1
    mult $v0, $t0
    addiu $a3, $a3, 0x2
    addiu $a2, $a2, 0x2
    addiu $a0, $a0, -0x1
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x0($a1)
    bne $a0, $t1, .L800A6C30
     addiu $a1, $a1, 0x2
.L800A6C68:
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine snobo 800A6C78 EaseEvenly
# WHAT IT DOES: An even movement from pose to pose.
# HOW: Hands the number back as it came.
# Entry: the share of the time, 0x1000 is all. Exit: the share of the way.
.section .text.EaseEvenly, "ax", @progbits
.globl EaseEvenly
EaseEvenly:
    jr $ra
     addu $v0, $a0, $zero

# @routine snobo 800A6C80 EaseInOut
# WHAT IT DOES: A movement that begins and ends slowly.
# HOW: The sine from a quarter turn before 0 to a quarter turn behind it, raised and halved, so that it goes from 0
#      to 0x1000.
# Entry: the share of the time. Exit: the share of the way.
.section .text.EaseInOut, "ax", @progbits
.globl EaseInOut
EaseInOut:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sra $a0, $a0, 2
    sll $a0, $a0, 1
    jal rsin
     addiu $a0, $a0, -0x400
    addiu $v0, $v0, 0x1000
    sra $v0, $v0, 1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A6CB0 EaseIn
# WHAT IT DOES: A movement that begins slowly.
# HOW: 0x1000 less the cosine over the first quarter of a turn.
# Entry: the share of the time. Exit: the share of the way.
.section .text.EaseIn, "ax", @progbits
.globl EaseIn
EaseIn:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sra $a0, $a0, 2
    jal rsin
     addiu $a0, $a0, 0x400
    ori $v1, $zero, 0x1000
    subu $v0, $v1, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800A6CDC EaseOut
# WHAT IT DOES: A movement that ends slowly.
# HOW: The sine over the first quarter of a turn; it is taken half a turn further on, with the sign changed.
# Entry: the share of the time. Exit: the share of the way.
.section .text.EaseOut, "ax", @progbits
.globl EaseOut
EaseOut:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sra $a0, $a0, 2
    jal rsin
     addiu $a0, $a0, 0x800
    subu $v0, $zero, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
