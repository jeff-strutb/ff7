# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A807C ResetRiderModelAndSound
# WHAT IT DOES: Puts the rider's animation and two values that go with it to what they are at the start of a race.
# HOW: No frame of a pose is left, so the first step's script runs at once. The two values are the sound the board
#      makes, which is none, and its volume, which is 127.
# Entry: nothing. Exit: nothing.
.section .text.ResetRiderModelAndSound, "ax", @progbits
.globl ResetRiderModelAndSound
ResetRiderModelAndSound:
    ori $v0, $zero, 0x7F
    lui $at, %hi(saucer_pose_frames_left)
    sh $zero, %lo(saucer_pose_frames_left)($at)
    lui $at, %hi(saucer_board_sound)
    sh $zero, %lo(saucer_board_sound)($at)
    lui $at, %hi(saucer_board_volume)
    sh $v0, %lo(saucer_board_volume)($at)
    jr $ra
     nop
