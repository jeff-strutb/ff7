# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800A80B8 UpdateRider
# WHAT IT DOES: Runs the rider's present step and draws him.
# HOW: Bit 0x8000 of the step is set after its first frame. While it is clear the animation's values are cleared
#      and the step's routine is told that it is new. The model's matrix is the slope's tilt, then the way he looks,
#      then the turn that all models of the game need.
# Entry: his place within the piece, the fast RAM, whether he moves, whether he has a shadow. Exit: nothing.
.section .text.UpdateRider, "ax", @progbits
.globl UpdateRider
UpdateRider:
    lui $v0, %hi(saucer_rider_number)
    lh $v0, %lo(saucer_rider_number)($v0)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s4, 0x20($sp)
    sw $ra, 0x24($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(saucer_rider_models)
    addiu $v0, $v0, %lo(saucer_rider_models)
    addu $v1, $v1, $v0
    lui $at, %hi(saucer_rider_model)
    sw $v1, %lo(saucer_rider_model)($at)
    beq $a2, $zero, .L800A81EC
     addu $s4, $a3, $zero
    lui $v0, %hi(D_800DDE30)
    lh $v0, %lo(D_800DDE30)($v0)
    nop
    andi $v0, $v0, 0x8000
    bne $v0, $zero, .L800A819C
     addu $a1, $zero, $zero
    addu $v1, $zero, $zero
    lui $at, %hi(saucer_script_row)
    sh $zero, %lo(saucer_script_row)($at)
    lui $at, %hi(saucer_script_loop_depth)
    sh $zero, %lo(saucer_script_loop_depth)($at)
    lui $at, %hi(saucer_script_choice)
    sb $zero, %lo(saucer_script_choice)($at)
    lui $at, %hi(saucer_script_signal)
    sb $zero, %lo(saucer_script_signal)($at)
    lui $at, %hi(saucer_pose_frames_left)
    sh $zero, %lo(saucer_pose_frames_left)($at)
    lui $at, %hi(saucer_rider)
    sw $zero, %lo(saucer_rider)($at)
.L800A8158:
    lui $at, %hi(saucer_script_waits)
    addu $at, $at, $v1
    sb $zero, %lo(saucer_script_waits)($at)
    lui $at, %hi(saucer_script_events)
    addu $at, $at, $v1
    sb $zero, %lo(saucer_script_events)($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L800A8158
     ori $a1, $zero, 0x1
    lui $v1, %hi(D_800DDE30)
    addiu $v1, $v1, %lo(D_800DDE30)
    lhu $v0, 0x0($v1)
    lui $at, %hi(D_800DDE32)
    sh $zero, %lo(D_800DDE32)($at)
    ori $v0, $v0, 0x8000
    sh $v0, 0x0($v1)
.L800A819C:
    lui $v0, %hi(D_800DDE30)
    addiu $v0, $v0, %lo(D_800DDE30)
    addiu $s0, $v0, -0xC
    lbu $v0, 0x0($v0)
    addu $a0, $s0, $zero
    sll $v0, $v0, 2
    lui $at, %hi(saucer_rider_step_functions)
    addu $at, $at, $v0
    lw $v0, %lo(saucer_rider_step_functions)($at)
    nop
    jalr $v0
     addu $a2, $s2, $zero
    lui $v0, %hi(D_800DDE32)
    lhu $v0, %lo(D_800DDE32)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800DDE32)
    sh $v0, %lo(D_800DDE32)($at)
    jal UpdateBoardSound
     addu $a0, $s0, $zero
.L800A81EC:
    lui $s1, %hi(D_800DDE88)
    addiu $s1, $s1, %lo(D_800DDE88)
    addu $a0, $s1, $zero
    addiu $s0, $s2, 0x40
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0x60
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    lui $v0, %hi(D_800DDE9A)
    lhu $v0, %lo(D_800DDE9A)($v0)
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
    lui $a1, %hi(saucer_rider_model_turn)
    addiu $a1, $a1, %lo(saucer_rider_model_turn)
    addiu $s1, $s1, 0x34
    jal MulMatrix0
     addu $a2, $s1, $zero
    lh $v0, 0x0($s3)
    lui $at, %hi(D_800DDED0)
    sw $v0, %lo(D_800DDED0)($at)
    lh $v0, 0x2($s3)
    lui $at, %hi(D_800DDED4)
    sw $v0, %lo(D_800DDED4)($at)
    lh $v0, 0x4($s3)
    lui $a1, %hi(saucer_view)
    addiu $a1, $a1, %lo(saucer_view)
    lui $at, %hi(D_800DDED8)
    sw $v0, %lo(D_800DDED8)($at)
    jal DrawSaucerRiderBody
     addu $a0, $s1, $zero
    beq $s4, $zero, .L800A82C0
     nop
    jal AddRiderShadow
     addu $a0, $s2, $zero
.L800A82C0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine snobo2 800A82E4 AddRiderShadow
# WHAT IT DOES: Puts the rider's shadow on the ground below him.
# HOW: The shadow appears when he is higher above the ground than his step's height in saucer_shadow_heights, and goes when he
#      is down again. It is one more thing on the slope, model 173. The turns of the slope are worked out and then
#      written over by the turn about the upright axis.
# Entry: the fast RAM. Exit: saucer_slope_things has one more thing.
.section .text.AddRiderShadow, "ax", @progbits
.globl AddRiderShadow
AddRiderShadow:
    lui $v0, %hi(D_800DDE3C)
    lw $v0, %lo(D_800DDE3C)($v0)
    lui $v1, %hi(D_800DDE4C)
    lw $v1, %lo(D_800DDE4C)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    subu $v0, $v0, $v1
    lui $v1, %hi(saucer_is_shadow_shown)
    lbu $v1, %lo(saucer_is_shadow_shown)($v1)
    nop
    beq $v1, $zero, .L800A833C
     sra $a0, $v0, 12
    sll $v0, $a0, 16
    bgtz $v0, .L800A837C
     nop
    lui $at, %hi(saucer_is_shadow_shown)
    sb $zero, %lo(saucer_is_shadow_shown)($at)
    j .L800A837C
     nop
.L800A833C:
    lui $v0, %hi(D_800DDE30)
    lbu $v0, %lo(D_800DDE30)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(saucer_shadow_heights)
    addu $at, $at, $v0
    lh $v1, %lo(saucer_shadow_heights)($at)
    nop
    beq $v1, $zero, .L800A837C
     sll $v0, $a0, 16
    sra $v0, $v0, 16
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A837C
     ori $v0, $zero, 0x1
    lui $at, %hi(saucer_is_shadow_shown)
    sb $v0, %lo(saucer_is_shadow_shown)($at)
.L800A837C:
    lui $v0, %hi(saucer_is_shadow_shown)
    lbu $v0, %lo(saucer_is_shadow_shown)($v0)
    nop
    beq $v0, $zero, .L800A8624
     addiu $s0, $s1, 0x40
    lui $a0, %hi(D_800DDE80)
    addiu $a0, $a0, %lo(D_800DDE80)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $v0, %hi(D_800DDE9A)
    lhu $v0, %lo(D_800DDE9A)($v0)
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
    lui $v0, %hi(D_800DDED0)
    lw $v0, %lo(D_800DDED0)($v0)
    nop
    sw $v0, 0x54($s1)
    lui $v0, %hi(D_800DDE3C)
    lw $v0, %lo(D_800DDE3C)($v0)
    lui $v1, %hi(D_80106A34)
    lw $v1, %lo(D_80106A34)($v1)
    sra $v0, $v0, 12
    subu $v0, $v0, $v1
    sw $v0, 0x58($s1)
    lui $v0, %hi(D_800DDED8)
    lw $v0, %lo(D_800DDED8)($v0)
    lui $a2, %hi(saucer_view)
    addiu $a2, $a2, %lo(saucer_view)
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
    lui $v1, %hi(saucer_slope_thing_count)
    lhu $v1, %lo(saucer_slope_thing_count)($v1)
    nop
    addiu $v0, $v1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(saucer_slope_thing_count)
    sh $v0, %lo(saucer_slope_thing_count)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(saucer_slope_things)
    addiu $v1, $v1, %lo(saucer_slope_things)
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
    ori $v1, $zero, 0xAD
    sh $v1, 0x22($v0)
    ori $v1, $zero, 0x3
    sw $v1, 0x24($v0)
    ori $v1, $zero, 0x2
    sh $zero, 0x20($v0)
    sw $v1, 0x28($v0)
.L800A8624:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
