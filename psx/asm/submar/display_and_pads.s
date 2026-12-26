# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A1814 SubDisplayInit
# WHAT IT DOES: Sets the two picture buffers up, and the geometry processor.
# HOW: The upper buffer's centre is at 160, 390 of the video memory and the lower one's at 160, 150. All matrices
#      start without a turn, and all colours at 0.
# Entry: nothing. Exit: the records of both buffers, and sub_up_direction, the direction up.
.section .text.SubDisplayInit, "ax", @progbits
.globl SubDisplayInit
SubDisplayInit:
    addiu $sp, $sp, -0x30
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x140
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x1E0
    sw $ra, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ClearImage
     sh $v0, 0x1E($sp)
    lui $s2, %hi(sub_display_envs)
    addiu $s2, $s2, %lo(sub_display_envs)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    ori $s0, $zero, 0xF0
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    lui $s1, %hi(sub_draw_envs)
    addiu $s1, $s1, %lo(sub_draw_envs)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    addiu $a0, $s2, 0x14
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    addiu $a0, $s1, 0x5C
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0xA0
    lui $at, %hi(D_800B5E64)
    sh $v0, %lo(D_800B5E64)($at)
    lui $at, %hi(D_800B5EC0)
    sh $v0, %lo(D_800B5EC0)($at)
    ori $v0, $zero, 0x186
    lui $at, %hi(D_800B5E66)
    sh $v0, %lo(D_800B5E66)($at)
    ori $v0, $zero, 0x96
    lui $at, %hi(D_800B5EC2)
    sh $v0, %lo(D_800B5EC2)($at)
    jal GetGraphType
     addiu $s0, $s1, 0x70
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800A191C
     addiu $s1, $s1, 0x14
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800A1920
     ori $v0, $zero, 0x28
.L800A191C:
    ori $v0, $zero, 0x88
.L800A1920:
    sh $v0, 0x0($s1)
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_800B5E6C)
    sh $v0, %lo(D_800B5E6C)($at)
    lui $at, %hi(D_800B5EC8)
    sh $v0, %lo(D_800B5EC8)($at)
    lui $at, %hi(D_800B5E6E)
    sh $v0, %lo(D_800B5E6E)($at)
    lui $at, %hi(D_800B5ECA)
    sh $v0, %lo(D_800B5ECA)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800B5E68)
    sh $zero, %lo(D_800B5E68)($at)
    lui $at, %hi(D_800B5EC4)
    sh $zero, %lo(D_800B5EC4)($at)
    lui $at, %hi(D_800B5E6A)
    sh $zero, %lo(D_800B5E6A)($at)
    lui $at, %hi(D_800B5EC6)
    sh $zero, %lo(D_800B5EC6)($at)
    lui $at, %hi(D_800B5E72)
    sb $zero, %lo(D_800B5E72)($at)
    lui $at, %hi(D_800B5ECE)
    sb $zero, %lo(D_800B5ECE)($at)
    lui $at, %hi(D_800B5E74)
    sb $v0, %lo(D_800B5E74)($at)
    lui $at, %hi(D_800B5ED0)
    sb $v0, %lo(D_800B5ED0)($at)
    lui $at, %hi(D_800B5E75)
    sb $zero, %lo(D_800B5E75)($at)
    lui $at, %hi(D_800B5ED1)
    sb $zero, %lo(D_800B5ED1)($at)
    lui $at, %hi(D_800B5E76)
    sb $zero, %lo(D_800B5E76)($at)
    lui $at, %hi(D_800B5ED2)
    sb $zero, %lo(D_800B5ED2)($at)
    lui $at, %hi(D_800B5E77)
    sb $zero, %lo(D_800B5E77)($at)
    lui $at, %hi(D_800B5ED3)
    sb $zero, %lo(D_800B5ED3)($at)
    jal func_80042DA8
     nop
    jal func_80042DB8
     addu $a0, $v0, $zero
    lui $v0, %hi(sub_up_axis)
    lw $v0, %lo(sub_up_axis)($v0)
    lui $v1, %hi(D_800AD424)
    lw $v1, %lo(D_800AD424)($v1)
    lui $a0, %hi(D_800AD428)
    lw $a0, %lo(D_800AD428)($a0)
    lui $at, %hi(sub_up_direction)
    sw $v0, %lo(sub_up_direction)($at)
    lui $v0, %hi(sub_identity_matrix)
    addiu $v0, $v0, %lo(sub_identity_matrix)
    lui $at, %hi(D_800B5F40)
    sw $v1, %lo(D_800B5F40)($at)
    lui $at, %hi(D_800B5F44)
    sw $a0, %lo(D_800B5F44)($at)
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC0000         # ctc2 $t4, $0
    .word 0x48CD0800         # ctc2 $t5, $1
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD1800         # ctc2 $t5, $3
    .word 0x48CE2000         # ctc2 $t6, $4
    lw $t4, 0x14($v0)
    lw $t5, 0x18($v0)
    .word 0x48CC2800         # ctc2 $t4, $5
    lw $t6, 0x1C($v0)
    .word 0x48CD3000         # ctc2 $t5, $6
    .word 0x48CE3800         # ctc2 $t6, $7
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC4000         # ctc2 $t4, $8
    .word 0x48CD4800         # ctc2 $t5, $9
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC5000         # ctc2 $t4, $10
    .word 0x48CD5800         # ctc2 $t5, $11
    .word 0x48CE6000         # ctc2 $t6, $12
    addu $t0, $zero, $zero
    addu $t1, $zero, $zero
    addu $t2, $zero, $zero
    .word 0x48C86800         # ctc2 $t0, $13
    .word 0x48C97000         # ctc2 $t1, $14
    .word 0x48CA7800         # ctc2 $t2, $15
    lw $t4, 0x0($v0)
    lw $t5, 0x4($v0)
    .word 0x48CC8000         # ctc2 $t4, $16
    .word 0x48CD8800         # ctc2 $t5, $17
    lw $t4, 0x8($v0)
    lw $t5, 0xC($v0)
    lw $t6, 0x10($v0)
    .word 0x48CC9000         # ctc2 $t4, $18
    .word 0x48CD9800         # ctc2 $t5, $19
    .word 0x48CEA000         # ctc2 $t6, $20
    .word 0x48CAA800         # ctc2 $t2, $21
    .word 0x48C8B000         # ctc2 $t0, $22
    .word 0x48C9B800         # ctc2 $t1, $23
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine submar 800A1AD8 SubPadsRead
# WHAT IT DOES: Reads both pads and finds which buttons were pressed.
# HOW: Five groups of the first pad's buttons repeat while they are held: ten frames after the press, then every
#      second frame. The second pad has no repeat.
# Entry: the state of the frame before. Exit: held, pressed and pressed with repeat, sub_buttons to sub_buttons_two_repeated.
.section .text.SubPadsRead, "ax", @progbits
.globl SubPadsRead
SubPadsRead:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PadReadBoth
     nop
    addu $t0, $v0, $zero
    addu $t1, $zero, $zero
    ori $t3, $zero, 0xA
    ori $t2, $zero, 0x1
    lui $a0, %hi(sub_repeat_timers)
    addiu $a0, $a0, %lo(sub_repeat_timers)
    lui $a2, %hi(sub_repeat_buttons)
    addiu $a2, $a2, %lo(sub_repeat_buttons)
    lui $a3, %hi(sub_buttons_before)
    lhu $a3, %lo(sub_buttons_before)($a3)
    srl $v1, $v0, 16
    lui $at, %hi(sub_buttons)
    sh $t0, %lo(sub_buttons)($at)
    lui $at, %hi(sub_buttons_two)
    sh $v1, %lo(sub_buttons_two)($at)
    lui $at, %hi(sub_buttons_before)
    sh $t0, %lo(sub_buttons_before)($at)
    nor $v1, $zero, $a3
    and $a1, $v0, $v1
    and $a3, $a3, $v0
    lui $at, %hi(sub_buttons_pressed)
    sh $a1, %lo(sub_buttons_pressed)($at)
.L800A1B40:
    lhu $v0, 0x0($a2)
    nop
    and $v0, $v0, $a1
    beq $v0, $zero, .L800A1B58
     nop
    sh $t3, 0x0($a0)
.L800A1B58:
    lhu $v1, 0x0($a2)
    nop
    and $v0, $v1, $a3
    beq $v0, $zero, .L800A1B8C
     nop
    lhu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800A1B88
     addiu $v0, $v0, -0x1
    or $a1, $a1, $v1
    j .L800A1B8C
     sh $t2, 0x0($a0)
.L800A1B88:
    sh $v0, 0x0($a0)
.L800A1B8C:
    addiu $a0, $a0, 0x2
    addiu $t1, $t1, 0x1
    sltiu $v0, $t1, 0x5
    bne $v0, $zero, .L800A1B40
     addiu $a2, $a2, 0x2
    lui $t0, %hi(sub_buttons_two)
    lhu $t0, %lo(sub_buttons_two)($t0)
    lui $a3, %hi(sub_buttons_two_before)
    lhu $a3, %lo(sub_buttons_two_before)($a3)
    lui $at, %hi(sub_buttons_repeated)
    sh $a1, %lo(sub_buttons_repeated)($at)
    lui $at, %hi(sub_buttons_two_repeated)
    sh $zero, %lo(sub_buttons_two_repeated)($at)
    nor $v0, $zero, $a3
    and $a1, $t0, $v0
    lui $at, %hi(sub_buttons_two_before)
    sh $t0, %lo(sub_buttons_two_before)($at)
    lui $at, %hi(sub_buttons_two_pressed)
    sh $a1, %lo(sub_buttons_two_pressed)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
