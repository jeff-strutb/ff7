# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800A6D04 ResetRiderEffects
# WHAT IT DOES: Puts the rider's animation and two values that go with it to what they are at the start of a race.
# HOW: No frame of a pose is left, so the first step's script runs at once. The two values are the sound the board
#      makes, which is none, and its volume, which is 127.
# Entry: nothing. Exit: nothing.
.section .text.ResetRiderEffects, "ax", @progbits
.globl ResetRiderEffects
ResetRiderEffects:
    ori $v0, $zero, 0x7F
    lui $at, %hi(pose_frames_left)
    sh $zero, %lo(pose_frames_left)($at)
    lui $at, %hi(board_sound)
    sh $zero, %lo(board_sound)($at)
    lui $at, %hi(board_sound_volume)
    sh $v0, %lo(board_sound_volume)($at)
    jr $ra
     nop

# @routine snobo 800A6D28 UpdateRider
# WHAT IT DOES: Runs the rider's present step and draws him.
# HOW: Bit 0x8000 of the step is set after its first frame. While it is clear the animation's values are cleared
#      and the step's routine is told that it is new. The model's matrix is the slope's tilt, then the way he looks,
#      then the turn that all models of the game need.
# Entry: his place within the piece, the fast RAM, whether he moves, whether he has a shadow. Exit: nothing.
.section .text.UpdateRider, "ax", @progbits
.globl UpdateRider
UpdateRider:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a3, $zero
    sw $ra, 0x24($sp)
    sw $s1, 0x14($sp)
    beq $a2, $zero, .L800A6E34
     sw $s0, 0x10($sp)
    lui $v0, %hi(D_800DB1E0)
    lh $v0, %lo(D_800DB1E0)($v0)
    nop
    andi $v0, $v0, 0x8000
    bne $v0, $zero, .L800A6DE4
     addu $a1, $zero, $zero
    addu $v1, $zero, $zero
    lui $at, %hi(script_row)
    sh $zero, %lo(script_row)($at)
    lui $at, %hi(script_loop_depth)
    sh $zero, %lo(script_loop_depth)($at)
    lui $at, %hi(script_choice)
    sb $zero, %lo(script_choice)($at)
    lui $at, %hi(script_signal)
    sb $zero, %lo(script_signal)($at)
    lui $at, %hi(pose_frames_left)
    sh $zero, %lo(pose_frames_left)($at)
    lui $at, %hi(story_rider)
    sw $zero, %lo(story_rider)($at)
.L800A6DA0:
    lui $at, %hi(script_waits)
    addu $at, $at, $v1
    sb $zero, %lo(script_waits)($at)
    lui $at, %hi(script_events)
    addu $at, $at, $v1
    sb $zero, %lo(script_events)($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L800A6DA0
     ori $a1, $zero, 0x1
    lui $v1, %hi(D_800DB1E0)
    addiu $v1, $v1, %lo(D_800DB1E0)
    lhu $v0, 0x0($v1)
    lui $at, %hi(D_800DB1E2)
    sh $zero, %lo(D_800DB1E2)($at)
    ori $v0, $v0, 0x8000
    sh $v0, 0x0($v1)
.L800A6DE4:
    lui $v0, %hi(D_800DB1E0)
    addiu $v0, $v0, %lo(D_800DB1E0)
    addiu $s0, $v0, -0xC
    lbu $v0, 0x0($v0)
    addu $a0, $s0, $zero
    sll $v0, $v0, 2
    lui $at, %hi(rider_step_functions)
    addu $at, $at, $v0
    lw $v0, %lo(rider_step_functions)($at)
    nop
    jalr $v0
     addu $a2, $s2, $zero
    lui $v0, %hi(D_800DB1E2)
    lhu $v0, %lo(D_800DB1E2)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800DB1E2)
    sh $v0, %lo(D_800DB1E2)($at)
    jal UpdateBoardSound
     addu $a0, $s0, $zero
.L800A6E34:
    lui $s1, %hi(D_800DB238)
    addiu $s1, $s1, %lo(D_800DB238)
    addu $a0, $s1, $zero
    addiu $s0, $s2, 0x40
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x60
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    lui $v0, %hi(D_800DB24A)
    lhu $v0, %lo(D_800DB24A)($v0)
    addu $a2, $s0, $zero
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a3, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x62($s2)
    sh $zero, 0x66($s2)
    sh $v0, 0x68($s2)
    sh $zero, 0x6A($s2)
    sh $zero, 0x6E($s2)
    sh $v1, 0x64($s2)
    subu $v1, $zero, $v1
    sh $a3, 0x60($s2)
    sh $v1, 0x6C($s2)
    jal MulMatrix0
     sh $a3, 0x70($s2)
    addu $a0, $s0, $zero
    lui $a1, %hi(rider_model_turn)
    addiu $a1, $a1, %lo(rider_model_turn)
    addiu $s1, $s1, 0x34
    jal MulMatrix0
     addu $a2, $s1, $zero
    lh $v0, 0x0($s3)
    lui $at, %hi(D_800DB280)
    sw $v0, %lo(D_800DB280)($at)
    lh $v0, 0x2($s3)
    lui $at, %hi(D_800DB284)
    sw $v0, %lo(D_800DB284)($at)
    lh $v0, 0x4($s3)
    lui $a1, %hi(snowboard_view)
    addiu $a1, $a1, %lo(snowboard_view)
    lui $at, %hi(D_800DB288)
    sw $v0, %lo(D_800DB288)($at)
    jal AddRiderBody
     addu $a0, $s1, $zero
    beq $s4, $zero, .L800A6F08
     nop
    jal AddRiderShadow
     addu $a0, $s2, $zero
.L800A6F08:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo 800A6F2C AddRiderShadow
# WHAT IT DOES: Puts the rider's shadow on the ground below him.
# HOW: The shadow appears when he is higher above the ground than his step's height in shadow_heights, and goes when he
#      is down again. It is one more thing on the slope, model 272. The turns of the slope are worked out and then
#      written over by the turn about the upright axis.
# Entry: the fast RAM. Exit: slope_things has one more thing.
.section .text.AddRiderShadow, "ax", @progbits
.globl AddRiderShadow
AddRiderShadow:
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_800DB1FC)
    lw $v1, %lo(D_800DB1FC)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    subu $v0, $v0, $v1
    lui $v1, %hi(is_shadow_shown)
    lbu $v1, %lo(is_shadow_shown)($v1)
    nop
    beq $v1, $zero, .L800A6F84
     sra $a0, $v0, 12
    sll $v0, $a0, 16
    bgtz $v0, .L800A6FC4
     nop
    lui $at, %hi(is_shadow_shown)
    sb $zero, %lo(is_shadow_shown)($at)
    j .L800A6FC4
     nop
.L800A6F84:
    lui $v0, %hi(D_800DB1E0)
    lbu $v0, %lo(D_800DB1E0)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(shadow_heights)
    addu $at, $at, $v0
    lh $v1, %lo(shadow_heights)($at)
    nop
    beq $v1, $zero, .L800A6FC4
     sll $v0, $a0, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A6FC4
     ori $v0, $zero, 0x1
    lui $at, %hi(is_shadow_shown)
    sb $v0, %lo(is_shadow_shown)($at)
.L800A6FC4:
    lui $v0, %hi(is_shadow_shown)
    lbu $v0, %lo(is_shadow_shown)($v0)
    nop
    beq $v0, $zero, .L800A726C
     addiu $s0, $s1, 0x40
    lui $a0, %hi(D_800DB230)
    addiu $a0, $a0, %lo(D_800DB230)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $v0, %hi(D_800DB24A)
    lhu $v0, %lo(D_800DB24A)($v0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a0, 0x2($v0)
    ori $v0, $zero, 0x1000
    sh $zero, 0x42($s1)
    sh $zero, 0x46($s1)
    sh $v0, 0x48($s1)
    sh $zero, 0x4A($s1)
    sh $zero, 0x4E($s1)
    sh $v1, 0x44($s1)
    subu $v1, $zero, $v1
    sh $a0, 0x40($s1)
    sh $v1, 0x4C($s1)
    sh $a0, 0x50($s1)
    lui $v0, %hi(D_800DB280)
    lw $v0, %lo(D_800DB280)($v0)
    nop
    sw $v0, 0x54($s1)
    lui $v0, %hi(D_800DB1EC)
    lw $v0, %lo(D_800DB1EC)($v0)
    lui $v1, %hi(D_80102850)
    lw $v1, %lo(D_80102850)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sw $v0, 0x58($s1)
    lui $v0, %hi(D_800DB288)
    lw $v0, %lo(D_800DB288)($v0)
    lui $a2, %hi(snowboard_view)
    addiu $a2, $a2, %lo(snowboard_view)
    sw $v0, 0x5C($s1)
    addu $t4, $a2, $zero
    lw $t5, 0x0($t4)
    lw $t6, 0x4($t4)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE0800         # ctc2 $t6, $1
    lw $t5, 0x8($t4)
    lw $t6, 0xC($t4)
    lw $t7, 0x10($t4)
    .word 0x48CD1000         # ctc2 $t5, $2
    .word 0x48CE1800         # ctc2 $t6, $3
    .word 0x48CF2000         # ctc2 $t7, $4
    addu $t4, $s0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $s0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s1, 0x42
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addiu $v0, $s1, 0x44
    addu $t4, $v0, $zero
    lhu $t5, 0x0($t4)
    lhu $t6, 0x6($t4)
    lhu $t7, 0xC($t4)
    mtc2 $t5, $9
    mtc2 $t6, $10
    mtc2 $t7, $11
    nop
    nop
    .word 0x4A49E012         # cop2 0x049E012
    addu $t4, $v0, $zero
    mfc2 $t5, $9
    mfc2 $t6, $10
    mfc2 $t7, $11
    sh $t5, 0x0($t4)
    sh $t6, 0x6($t4)
    sh $t7, 0xC($t4)
    addu $t4, $a2, $zero
    lw $t5, 0x14($t4)
    lw $t6, 0x18($t4)
    .word 0x48CD2800         # ctc2 $t5, $5
    lw $t7, 0x1C($t4)
    .word 0x48CE3000         # ctc2 $t6, $6
    .word 0x48CF3800         # ctc2 $t7, $7
    addiu $v0, $s1, 0x54
    addu $t4, $v0, $zero
    lhu $t6, 0x4($t4)
    lhu $t5, 0x0($t4)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    lwc2 $1, 0x8($t4)
    nop
    nop
    .word 0x4A480012         # cop2 0x0480012
    addu $t4, $v0, $zero
    swc2 $9, 0x0($t4)
    swc2 $10, 0x4($t4)
    swc2 $11, 0x8($t4)
    lui $v1, %hi(slope_thing_count)
    lhu $v1, %lo(slope_thing_count)($v1)
    nop
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(slope_thing_count)
    sh $v0, %lo(slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(slope_things)
    addiu $v1, $v1, %lo(slope_things)
    addu $v0, $v0, $v1
    lw $v1, 0x40($s1)
    lw $a0, 0x44($s1)
    lw $a1, 0x48($s1)
    lw $a2, 0x4C($s1)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    lw $v1, 0x50($s1)
    lw $a0, 0x54($s1)
    lw $a1, 0x58($s1)
    lw $a2, 0x5C($s1)
    sw $v1, 0x10($v0)
    sw $a0, 0x14($v0)
    sw $a1, 0x18($v0)
    sw $a2, 0x1C($v0)
    ori $v1, $zero, 0x110
    sh $v1, 0x22($v0)
    ori $v1, $zero, 0x3
    sw $v1, 0x24($v0)
    ori $v1, $zero, 0x2
    sh $zero, 0x20($v0)
    sw $v1, 0x28($v0)
.L800A726C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
