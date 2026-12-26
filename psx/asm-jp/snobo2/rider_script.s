# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A7818 RunRiderScript
# WHAT IT DOES: Moves the rider's animation on by a frame.
# HOW: When something happened that the script waits for, the script goes on at the row that was named for it. When the
#      present pose is reached, rows are run until one of them says that it is enough for this frame. A step has 64
#      rows of four bytes, the first byte is the kind of the row.
# Entry: the rider's step. Exit: the pose to be drawn.
.section .text.RunRiderScript, "ax", @progbits
.globl RunRiderScript
RunRiderScript:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    j .L800A7864
     sw $s0, 0x10($sp)
.L800A7828:
    lui $at, %hi(saucer_script_event_rows)
    addu $at, $at, $v1
    lbu $v0, %lo(saucer_script_event_rows)($at)
    lui $at, %hi(saucer_script_row)
    sh $v0, %lo(saucer_script_row)($at)
    lui $at, %hi(saucer_script_events)
    addu $at, $at, $v1
    sb $zero, %lo(saucer_script_events)($at)
    lui $at, %hi(saucer_script_waits)
    addu $at, $at, $v1
    sb $zero, %lo(saucer_script_waits)($at)
    lui $at, %hi(saucer_pose_frames_left)
    sh $zero, %lo(saucer_pose_frames_left)($at)
    j .L800A78A8
     nop
.L800A7864:
    addu $v1, $zero, $zero
.L800A7868:
    lui $at, %hi(saucer_script_waits)
    addu $at, $at, $v1
    lbu $v0, %lo(saucer_script_waits)($at)
    nop
    beq $v0, $zero, .L800A7898
     nop
    lui $at, %hi(saucer_script_events)
    addu $at, $at, $v1
    lbu $v0, %lo(saucer_script_events)($at)
    nop
    bne $v0, $zero, .L800A7828
     nop
.L800A7898:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L800A7868
     nop
.L800A78A8:
    lui $v0, %hi(saucer_pose_frames_left)
    lh $v0, %lo(saucer_pose_frames_left)($v0)
    nop
    bne $v0, $zero, .L800A7920
     nop
    lui $s0, %hi(saucer_script_row_functions)
    addiu $s0, $s0, %lo(saucer_script_row_functions)
.L800A78C4:
    lui $v0, %hi(D_800DDE30)
    lbu $v0, %lo(D_800DDE30)($v0)
    lui $v1, %hi(saucer_script_row)
    lh $v1, %lo(saucer_script_row)($v1)
    lui $a0, %hi(saucer_rider_model)
    lw $a0, %lo(saucer_rider_model)($a0)
    sll $v0, $v0, 6
    addu $v0, $v0, $v1
    lw $v1, 0xC($a0)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x0($a0)
    nop
    sltiu $v0, $v1, 0xE
    beq $v0, $zero, .L800A7920
     sll $v0, $v1, 2
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    beq $v0, $zero, .L800A78C4
     nop
.L800A7920:
    jal BlendSaucerRiderPose
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A793C SaucerRowStay
# WHAT IT DOES: Script row 0: stays where it is.
# HOW: Leaves the number of the row as it is, so the same row is run again the next time.
# Entry: the row. Exit: 1, enough for this frame.
.section .text.SaucerRowStay, "ax", @progbits
.globl SaucerRowStay
SaucerRowStay:
    jr $ra
     ori $v0, $zero, 0x1

# @routine snobo2 800A7944 ScriptRiderPose
# WHAT IT DOES: Script row: goes over into a pose.
# HOW: Sets the pose to be reached, begins the way to it and moves the script on to the next row.
# Entry: the row with the pose, the frames it takes and the kind of movement. Exit: 1.
.section .text.ScriptRiderPose, "ax", @progbits
.globl ScriptRiderPose
ScriptRiderPose:
    addiu $sp, $sp, -0x18
    addu $v0, $a0, $zero
    sw $ra, 0x10($sp)
    lbu $v1, 0x1($v0)
    lui $at, %hi(saucer_pose_number)
    sh $v1, %lo(saucer_pose_number)($at)
    lbu $a0, 0x2($v0)
    lbu $a1, 0x3($v0)
    jal StartSaucerRiderPose
     nop
    lui $v0, %hi(saucer_script_row)
    lhu $v0, %lo(saucer_script_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_script_row)
    sh $v0, %lo(saucer_script_row)($at)
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A7AB4 ScriptRiderJumpTo
# WHAT IT DOES: Script row: goes to another row.
# HOW: Only sets the number of the row. As this is not enough for the frame, that row is run at once.
# Entry: the row with its number. Exit: 0.
.section .text.ScriptRiderJumpTo, "ax", @progbits
.globl ScriptRiderJumpTo
ScriptRiderJumpTo:
    lbu $v0, 0x1($a0)
    lui $at, %hi(saucer_script_row)
    sh $v0, %lo(saucer_script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo2 800A7B20 ScriptRiderWait
# WHAT IT DOES: Script row: stays where it is, until something happens.
# HOW: Leaves the number of the row as it is, so only an event the script waits for leads on from here.
# Entry: the row. Exit: 1.
.section .text.ScriptRiderWait, "ax", @progbits
.globl ScriptRiderWait
ScriptRiderWait:
    jr $ra
     ori $v0, $zero, 0x1

# @routine snobo2 800A7B28 ScriptRiderStep
# WHAT IT DOES: Script row: gives the rider another step.
# HOW: Writes the step without the bit that marks one as begun, so the next frame starts it as new. The script's row
#      stays as it is.
# Entry: the row with the step. Exit: 1.
.section .text.ScriptRiderStep, "ax", @progbits
.globl ScriptRiderStep
ScriptRiderStep:
    lbu $v0, 0x1($a0)
    lui $at, %hi(D_800DDE30)
    sh $v0, %lo(D_800DDE30)($at)
    jr $ra
     ori $v0, $zero, 0x1

# @routine snobo2 800A7B3C ScriptRiderLeap
# WHAT IT DOES: Script row: lets the rider jump.
# HOW: The speed upwards is the height in the row times 512, and he falls faster by a pixel a frame. The count of
#      frames in the air begins at 1, and the script goes on to the next row.
# Entry: the row with the height. Exit: 0.
.section .text.ScriptRiderLeap, "ax", @progbits
.globl ScriptRiderLeap
ScriptRiderLeap:
    lbu $v1, 0x1($a0)
    lui $a0, %hi(saucer_script_row)
    lhu $a0, %lo(saucer_script_row)($a0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_800DDE64)
    sw $v0, %lo(D_800DDE64)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800DDE36)
    sh $v0, %lo(D_800DDE36)($at)
    addiu $a0, $a0, 0x1
    subu $v1, $zero, $v1
    sll $v1, $v1, 9
    lui $at, %hi(D_800DDE5C)
    sw $v1, %lo(D_800DDE5C)($at)
    lui $at, %hi(saucer_script_row)
    sh $a0, %lo(saucer_script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo2 800A7D00 StartSaucerRiderPose
# WHAT IT DOES: Begins the way from the present pose to the pose saucer_pose_number.
# HOW: A pose is a number of angles, which depends on the rider, and an offset of three values. The present ones are
#      kept, the new ones are copied from the rider's tables.
# Entry: the frames, the kind of movement. Exit: nothing.
.section .text.StartSaucerRiderPose, "ax", @progbits
.globl StartSaucerRiderPose
StartSaucerRiderPose:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(saucer_pose_from)
    addiu $a0, $a0, %lo(saucer_pose_from)
    lui $a1, %hi(saucer_pose)
    addiu $a1, $a1, %lo(saucer_pose)
    sw $ra, 0x20($sp)
    jal CopySaucerRiderPose
     nop
    lui $v1, %hi(saucer_rider_model)
    lw $v1, %lo(saucer_rider_model)($v1)
    lui $v0, %hi(saucer_pose_number)
    lh $v0, %lo(saucer_pose_number)($v0)
    lh $a0, 0x2($v1)
    nop
    mult $v0, $a0
    lui $a2, %hi(saucer_pose_to)
    addiu $a2, $a2, %lo(saucer_pose_to)
    lw $v1, 0x4($v1)
    addiu $a1, $a0, -0x1
    mflo $v0
    sll $v0, $v0, 2
    beq $a0, $zero, .L800A7D88
     addu $v1, $v0, $v1
    addiu $a0, $zero, -0x1
.L800A7D70:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a1, $a1, -0x1
    sw $v0, 0x0($a2)
    bne $a1, $a0, .L800A7D70
     addiu $a2, $a2, 0x4
.L800A7D88:
    lui $a2, %hi(saucer_pose_offset)
    addiu $a2, $a2, %lo(saucer_pose_offset)
    lui $a1, %hi(saucer_pose_offset_from)
    addiu $a1, $a1, %lo(saucer_pose_offset_from)
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lui $a0, %hi(saucer_pose_number)
    lh $a0, %lo(saucer_pose_number)($a0)
    lui $v1, %hi(saucer_rider_model)
    lw $v1, %lo(saucer_rider_model)($v1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    lw $v1, 0x8($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lui $at, %hi(saucer_pose_offset_to)
    sh $v1, %lo(saucer_pose_offset_to)($at)
    lhu $v1, 0x2($v0)
    lui $at, %hi(D_80103CEE)
    sh $v1, %lo(D_80103CEE)($at)
    lhu $v0, 0x4($v0)
    lui $at, %hi(D_80103CF0)
    sh $v0, %lo(D_80103CF0)($at)
    sll $v0, $s1, 2
    lui $at, %hi(saucer_pose_easings)
    addu $at, $at, $v0
    lw $v0, %lo(saucer_pose_easings)($at)
    lui $at, %hi(saucer_pose_frames)
    sh $s0, %lo(saucer_pose_frames)($at)
    lui $at, %hi(saucer_pose_frames_left)
    sh $s0, %lo(saucer_pose_frames_left)($at)
    lui $at, %hi(saucer_pose_easing)
    sw $v0, %lo(saucer_pose_easing)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A7E40 CopySaucerRiderPose
# WHAT IT DOES: Copies a pose.
# HOW: By whole words, as many as a pose of the present rider has.
# Entry: where to, where from. Exit: nothing.
.section .text.CopySaucerRiderPose, "ax", @progbits
.globl CopySaucerRiderPose
CopySaucerRiderPose:
    lui $v0, %hi(saucer_rider_model)
    lw $v0, %lo(saucer_rider_model)($v0)
    nop
    lh $v1, 0x2($v0)
    addiu $v0, $zero, -0x1
    addiu $v1, $v1, -0x1
    beq $v1, $v0, .L800A7E7C
     nop
    addiu $a2, $zero, -0x1
.L800A7E64:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a0)
    bne $v1, $a2, .L800A7E64
     addiu $a0, $a0, 0x4
.L800A7E7C:
    jr $ra
     nop

# @routine snobo2 800A7E84 BlendSaucerRiderPose
# WHAT IT DOES: Goes a frame further on the way from one pose to the other.
# HOW: The share of the way that is done goes through a function that makes the movement soft.
# Entry: the two poses, the frames. Exit: the present pose and its offset.
.section .text.BlendSaucerRiderPose, "ax", @progbits
.globl BlendSaucerRiderPose
BlendSaucerRiderPose:
    lui $v0, %hi(saucer_pose_frames_left)
    lh $v0, %lo(saucer_pose_frames_left)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    beq $v0, $zero, .L800A7FE0
     addu $v1, $v0, $zero
    addiu $v1, $v1, -0x1
    sll $a0, $v1, 16
    lui $v0, %hi(saucer_pose_frames)
    lh $v0, %lo(saucer_pose_frames)($v0)
    sra $a0, $a0, 16
    subu $a0, $v0, $a0
    sll $a0, $a0, 12
    div $zero, $a0, $v0
    bne $v0, $zero, .L800A7EC8
     nop
    break 7
.L800A7EC8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800A7EE0
     lui $at, 0x8000
    bne $a0, $at, .L800A7EE0
     nop
    break 6
.L800A7EE0:
    mflo $a0
    lui $v0, %hi(saucer_pose_easing)
    lw $v0, %lo(saucer_pose_easing)($v0)
    lui $at, %hi(saucer_pose_frames_left)
    sh $v1, %lo(saucer_pose_frames_left)($at)
    jalr $v0
     nop
    addu $t0, $v0, $zero
    bgez $t0, .L800A7F10
     slti $v0, $t0, 0x1001
    j .L800A7F1C
     addu $t0, $zero, $zero
.L800A7F10:
    bne $v0, $zero, .L800A7F1C
     nop
    ori $t0, $zero, 0x1000
.L800A7F1C:
    lui $a3, %hi(saucer_pose_from)
    addiu $a3, $a3, %lo(saucer_pose_from)
    lui $a2, %hi(saucer_pose_to)
    addiu $a2, $a2, %lo(saucer_pose_to)
    lui $v0, %hi(saucer_rider_model)
    lw $v0, %lo(saucer_rider_model)($v0)
    lui $a1, %hi(saucer_pose)
    addiu $a1, $a1, %lo(saucer_pose)
    lh $a0, 0x0($v0)
    addiu $v0, $zero, -0x1
    addiu $a0, $a0, -0x1
    beq $a0, $v0, .L800A7F88
     addiu $t1, $zero, -0x1
.L800A7F50:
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
    bne $a0, $t1, .L800A7F50
     addiu $a1, $a1, 0x2
.L800A7F88:
    lui $a3, %hi(saucer_pose_offset_from)
    addiu $a3, $a3, %lo(saucer_pose_offset_from)
    lui $a2, %hi(saucer_pose_offset_to)
    addiu $a2, $a2, %lo(saucer_pose_offset_to)
    lui $a1, %hi(saucer_pose_offset)
    addiu $a1, $a1, %lo(saucer_pose_offset)
    ori $a0, $zero, 0x2
    addiu $t1, $zero, -0x1
.L800A7FA8:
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
    bne $a0, $t1, .L800A7FA8
     addiu $a1, $a1, 0x2
.L800A7FE0:
    lw $ra, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine snobo2 800A7FF0 SaucerEaseEvenly
# WHAT IT DOES: An even movement from pose to pose.
# HOW: Gives the share back as it came. It is one of the four functions a script row can choose from by number.
# Entry: the share of the time, 0x1000 is all. Exit: the share of the way.
.section .text.SaucerEaseEvenly, "ax", @progbits
.globl SaucerEaseEvenly
SaucerEaseEvenly:
    jr $ra
     addu $v0, $a0, $zero

# @routine snobo2 800A80A0 ReportRiderEvent
# WHAT IT DOES: Tells the script that one of the things it may wait for has happened; 0 is the landing.
# HOW: Sets the byte of that thing. The animation looks at the four bytes at its next frame and goes on at the row
#      that was named, if the script waits for it.
# Entry: the thing's number. Exit: saucer_script_events.
.section .text.ReportRiderEvent, "ax", @progbits
.globl ReportRiderEvent
ReportRiderEvent:
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_script_events)
    addu $at, $at, $a0
    sb $v0, %lo(saucer_script_events)($at)
    jr $ra
     nop
