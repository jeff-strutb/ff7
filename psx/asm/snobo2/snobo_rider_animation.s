# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A79E0 ScriptRiderLoop
# WHAT IT DOES: Script row: begins a loop. Up to three may lie in one another.
# HOW: The count of open loops goes up by one. The row behind this one and the row's count are kept at that place of
#      two small tables. With three loops open nothing changes, and the script stays at this row.
# Entry: the row with the count. Exit: 0 to go on, 1 when there are too many.
.section .text.ScriptRiderLoop, "ax", @progbits
.globl ScriptRiderLoop
ScriptRiderLoop:
    lui $v0, %hi(saucer_script_loop_depth)
    lh $v0, %lo(saucer_script_loop_depth)($v0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800A7A60
     addiu $sp, $sp, -0x8
    addiu $v1, $v1, 0x1
    lui $at, %hi(saucer_script_loop_depth)
    sh $v1, %lo(saucer_script_loop_depth)($at)
    sll $v1, $v1, 16
    lui $v0, %hi(saucer_script_row)
    lbu $v0, %lo(saucer_script_row)($v0)
    sra $v1, $v1, 16
    addiu $v0, $v0, 0x1
    lui $at, %hi(script_loop_rows)
    addu $at, $at, $v1
    sb $v0, %lo(script_loop_rows)($at)
    lui $v1, %hi(saucer_script_loop_depth)
    lh $v1, %lo(saucer_script_loop_depth)($v1)
    lbu $v0, 0x1($a0)
    lui $at, %hi(script_loop_counts)
    addu $at, $at, $v1
    sb $v0, %lo(script_loop_counts)($at)
    lui $v1, %hi(saucer_script_row)
    lhu $v1, %lo(saucer_script_row)($v1)
    nop
    addiu $v1, $v1, 0x1
    lui $at, %hi(saucer_script_row)
    sh $v1, %lo(saucer_script_row)($at)
    j .L800A7A64
     addu $v0, $zero, $zero
.L800A7A60:
    ori $v0, $zero, 0x1
.L800A7A64:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine snobo2 800A7A70 ScriptRiderLoopEnd
# WHAT IT DOES: Script row: the end of a loop.
# HOW: While the count of the innermost loop is above 0, it gets one less and the script goes back to the loop's
#      first row. At 0 the loop is closed. So its rows run once more than the count says.
# Entry: the row. Exit: 0 to go on, 1 when there is no loop.
.section .text.ScriptRiderLoopEnd, "ax", @progbits
.globl ScriptRiderLoopEnd
ScriptRiderLoopEnd:
    lui $a0, %hi(saucer_script_loop_depth)
    lh $a0, %lo(saucer_script_loop_depth)($a0)
    addiu $sp, $sp, -0x8
    bgtz $a0, .L800A7A8C
     addu $v1, $a0, $zero
    j .L800A7AF0
     ori $v0, $zero, 0x1
.L800A7A8C:
    lui $at, %hi(script_loop_counts)
    addu $at, $at, $a0
    lbu $v0, %lo(script_loop_counts)($at)
    nop
    beq $v0, $zero, .L800A7ACC
     addiu $v0, $v0, -0x1
    lui $at, %hi(script_loop_counts)
    addu $at, $at, $a0
    sb $v0, %lo(script_loop_counts)($at)
    lui $v0, %hi(saucer_script_loop_depth)
    lh $v0, %lo(saucer_script_loop_depth)($v0)
    lui $at, %hi(script_loop_rows)
    addu $at, $at, $v0
    lbu $v0, %lo(script_loop_rows)($at)
    j .L800A7AE4
     nop
.L800A7ACC:
    lui $v0, %hi(saucer_script_row)
    lhu $v0, %lo(saucer_script_row)($v0)
    addiu $v1, $v1, -0x1
    lui $at, %hi(saucer_script_loop_depth)
    sh $v1, %lo(saucer_script_loop_depth)($at)
    addiu $v0, $v0, 0x1
.L800A7AE4:
    lui $at, %hi(saucer_script_row)
    sh $v0, %lo(saucer_script_row)($at)
    addu $v0, $zero, $zero
.L800A7AF0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine snobo2 800A7B10 ScriptRiderAwaitEvent
# WHAT IT DOES: Script row: waits for one of four things to happen, while the script goes on.
# HOW: Marks the thing as one that is waited for, forgets that it happened before, and keeps the row to go to. The
#      marks are looked at in every frame before the rows are.
# Entry: the row with the thing's number and the row to go to. Exit: 0.
.section .text.ScriptRiderAwaitEvent, "ax", @progbits
.globl ScriptRiderAwaitEvent
ScriptRiderAwaitEvent:
    lbu $v1, 0x1($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(saucer_script_waits)
    addu $at, $at, $v1
    sb $v0, %lo(saucer_script_waits)($at)
    lbu $v0, 0x1($a0)
    lui $at, %hi(saucer_script_events)
    addu $at, $at, $v0
    sb $zero, %lo(saucer_script_events)($at)
    lbu $v1, 0x1($a0)
    lbu $v0, 0x2($a0)
    lui $at, %hi(saucer_script_event_rows)
    addu $at, $at, $v1
    sb $v0, %lo(saucer_script_event_rows)($at)
    lui $v0, %hi(saucer_script_row)
    lhu $v0, %lo(saucer_script_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_script_row)
    sh $v0, %lo(saucer_script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo2 800A7BCC ScriptRiderAwaitButton
# WHAT IT DOES: Script row: waits for a button to be held, or to be let go.
# HOW: The second byte picks one of eight buttons from a table. When the third byte is not 0 the buttons are turned
#      over first, so that one let go counts. Until it is so the same row is run again in every frame.
# Entry: the row with the button and 0 for held. Exit: 0 when it is so, 1 when not.
.section .text.ScriptRiderAwaitButton, "ax", @progbits
.globl ScriptRiderAwaitButton
ScriptRiderAwaitButton:
    lbu $v0, 0x2($a0)
    lui $v1, %hi(saucer_buttons_held)
    lhu $v1, %lo(saucer_buttons_held)($v1)
    beq $v0, $zero, .L800A7BE4
     nop
    nor $v1, $zero, $v1
.L800A7BE4:
    lbu $v0, 0x1($a0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(script_buttons)
    addu $at, $at, $v0
    lhu $v0, %lo(script_buttons)($at)
    nop
    and $v0, $v1, $v0
    bne $v0, $zero, .L800A7C14
     addu $v0, $zero, $zero
    j .L800A7C2C
     ori $v0, $zero, 0x1
.L800A7C14:
    lui $v1, %hi(saucer_script_row)
    lhu $v1, %lo(saucer_script_row)($v1)
    nop
    addiu $v1, $v1, 0x1
    lui $at, %hi(saucer_script_row)
    sh $v1, %lo(saucer_script_row)($at)
.L800A7C2C:
    jr $ra
     nop

# @routine snobo2 800A7C34 ScriptRiderChoose
# WHAT IT DOES: Script row: goes to the row that the choice saucer_script_choice names, or to the next one when it is 0.
# HOW: The choice is made by the rider's step or by the fall before it. Values of 1 to 3 pick one of the three bytes
#      behind the row's kind, which are the numbers of rows.
# Entry: the row with up to three numbers. Exit: 0.
.section .text.ScriptRiderChoose, "ax", @progbits
.globl ScriptRiderChoose
ScriptRiderChoose:
    lui $v1, %hi(saucer_script_choice)
    lbu $v1, %lo(saucer_script_choice)($v1)
    nop
    beq $v1, $zero, .L800A7C58
     nop
    addu $v0, $a0, $v1
    lbu $v0, 0x0($v0)
    j .L800A7C68
     nop
.L800A7C58:
    lui $v0, %hi(saucer_script_row)
    lhu $v0, %lo(saucer_script_row)($v0)
    nop
    addiu $v0, $v0, 0x1
.L800A7C68:
    lui $at, %hi(saucer_script_row)
    sh $v0, %lo(saucer_script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo2 800A7C78 ScriptRiderForgetEvent
# WHAT IT DOES: Script row: waits no longer for a thing.
# HOW: Clears only the mark that the thing is waited for. Its row to go to stays in the table, but is not looked at
#      any more.
# Entry: the row with the thing's number. Exit: 0.
.section .text.ScriptRiderForgetEvent, "ax", @progbits
.globl ScriptRiderForgetEvent
ScriptRiderForgetEvent:
    lbu $v0, 0x1($a0)
    lui $at, %hi(saucer_script_waits)
    addu $at, $at, $v0
    sb $zero, %lo(saucer_script_waits)($at)
    lui $v0, %hi(saucer_script_row)
    lhu $v0, %lo(saucer_script_row)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_script_row)
    sh $v0, %lo(saucer_script_row)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo2 800A7CA8 ScriptRiderSetSignal
# WHAT IT DOES: Script row: sets the count saucer_script_signal, by which the rider's step knows what to do.
# HOW: The count is the row's second byte. Pushing off takes one from it in each frame; other steps only ask whether
#      it is 0.
# Entry: the row with the count. Exit: 0.
.section .text.ScriptRiderSetSignal, "ax", @progbits
.globl ScriptRiderSetSignal
ScriptRiderSetSignal:
    lui $v0, %hi(saucer_script_row)
    lhu $v0, %lo(saucer_script_row)($v0)
    lbu $v1, 0x1($a0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(saucer_script_row)
    sh $v0, %lo(saucer_script_row)($at)
    lui $at, %hi(saucer_script_signal)
    sb $v1, %lo(saucer_script_signal)($at)
    jr $ra
     addu $v0, $zero, $zero

# @routine snobo2 800A7CD0 RowSound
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
    lui $v1, %hi(saucer_script_row)
    lhu $v1, %lo(saucer_script_row)($v1)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x1
    lui $at, %hi(saucer_script_row)
    sh $v1, %lo(saucer_script_row)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800A8040 EaseInOut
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

# @routine snobo2 800A8070 EaseIn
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

# @routine snobo2 800A809C EaseOut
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
