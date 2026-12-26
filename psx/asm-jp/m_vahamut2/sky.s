# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B4DD4 RunNeoBahamutSky
# WHAT IT DOES: Draws the sky over the sea of clouds for 370 frames.
# HOW: Fills the screen with one colour and lays two shaded areas over it that are brightest at the horizon. Three points far ahead tell where the
#      horizon and their ends are on the screen; the view is made level across for that. After 218 frames the colours go three quarters of the way
#      to black in 42 frames, come back in 15 and stay for 95.
# Entry: nothing; the running task counts the frames. Exit: horizon_side changes sides, one set of packets for each picture.
.section .text.RunNeoBahamutSky, "ax", @progbits
.globl RunNeoBahamutSky
RunNeoBahamutSky:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xDA
    bne $v0, $zero, .L801B500C
     addiu $v1, $v1, -0xDA
    slti $v0, $v1, 0x2A
    beq $v0, $zero, .L801B4E48
     lui $v0, 0x30C3
    ori $v0, $v0, 0xC31
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B4E8C
     subu $s0, $v0, $v1
.L801B4E48:
    addiu $v1, $v1, -0x2A
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B4F5C
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x1000
    subu $s0, $v1, $v0
.L801B4E8C:
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 10
    jal SetFarColor
     sra $s0, $v0, 12
    lui $a0, %hi(horizon_sky_colour)
    addiu $a0, $a0, %lo(horizon_sky_colour)
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $sp, 0x20
    lui $a0, %hi(horizon_light_colour)
    addiu $a0, $a0, %lo(horizon_light_colour)
    addu $a1, $s0, $zero
    jal DpqColor
     addiu $a2, $sp, 0x24
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $v1, 0x6000
    lui $a2, %hi(D_801EF354)
    addiu $a2, $a2, %lo(D_801EF354)
    addiu $a1, $a2, 0x8
    lui $a0, %hi(horizon_side)
    lw $a0, %lo(horizon_side)($a0)
    lw $v0, 0x20($sp)
    sll $a0, $a0, 4
    and $v0, $v0, $a3
    or $v0, $v0, $v1
    lui $at, %hi(D_801EF2CC)
    addiu $at, $at, %lo(D_801EF2CC)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lui $v0, %hi(horizon_side)
    lw $v0, %lo(horizon_side)($v0)
    lw $v1, 0x24($sp)
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a1, $a0, $a1
    and $v1, $v1, $a3
    lui $v0, 0x3A00
    or $v1, $v1, $v0
    addu $a2, $a0, $a2
    sw $v1, 0x0($a1)
    lui $a1, %hi(D_801EF31C)
    addiu $a1, $a1, %lo(D_801EF31C)
    addiu $v0, $a1, 0x8
    addu $v0, $a0, $v0
    addu $a0, $a0, $a1
    sw $v1, 0x0($a2)
    sw $v1, 0x0($v0)
    j .L801B500C
     sw $v1, 0x0($a0)
.L801B4F5C:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x5F
    beq $v0, $zero, .L801B5000
     nop
    bne $v1, $zero, .L801B500C
     addu $t1, $zero, $zero
    lui $t4, %hi(horizon_sky_colour)
    addiu $t4, $t4, %lo(horizon_sky_colour)
    lui $t3, 0x6000
    lui $t2, %hi(horizon_light_colour)
    addiu $t2, $t2, %lo(horizon_light_colour)
    lui $v0, %hi(D_801EF31C)
    addiu $v0, $v0, %lo(D_801EF31C)
    addu $a1, $v0, $zero
    addiu $t0, $a1, 0x8
    lui $v0, %hi(D_801EF354)
    addiu $v0, $v0, %lo(D_801EF354)
    addu $a0, $v0, $zero
    addiu $a3, $a0, 0x8
    lui $a2, %hi(D_801EF2CC)
    addiu $a2, $a2, %lo(D_801EF2CC)
.L801B4FB0:
    lw $v0, 0x0($t4)
    addiu $t1, $t1, 0x1
    or $v0, $v0, $t3
    sw $v0, 0x0($a2)
    addiu $a2, $a2, 0x10
    lw $v1, 0x0($t2)
    lui $v0, 0x3A00
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    sw $v1, 0x0($a0)
    sw $v1, 0x0($t0)
    sw $v1, 0x0($a1)
    addiu $a1, $a1, 0x24
    addiu $t0, $t0, 0x24
    addiu $a0, $a0, 0x24
    slti $v0, $t1, 0x2
    bne $v0, $zero, .L801B4FB0
     addiu $a3, $a3, 0x24
    j .L801B500C
     nop
.L801B5000:
    addiu $v0, $zero, -0x1
    j .L801B5220
     sh $v0, 0x0($s1)
.L801B500C:
    lui $v0, %hi(horizon_sky_tiles)
    addiu $v0, $v0, %lo(horizon_sky_tiles)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(horizon_side)
    lw $a1, %lo(horizon_side)($a1)
    addiu $a0, $a0, 0x406C
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $v0
    lui $v0, %hi(horizon_work)
    lw $v0, %lo(horizon_work)($v0)
    lui $a2, %hi(neo_bahamut_view)
    addiu $a2, $a2, %lo(neo_bahamut_view)
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    lw $a1, 0x8($a2)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    lw $v1, 0xC($a2)
    lw $a0, 0x10($a2)
    lw $a1, 0x14($a2)
    sw $v1, 0xC($v0)
    sw $a0, 0x10($v0)
    sw $a1, 0x14($v0)
    lw $v1, 0x18($a2)
    lw $a0, 0x1C($a2)
    sw $v1, 0x18($v0)
    sw $a0, 0x1C($v0)
    lui $a0, %hi(horizon_work)
    lw $a0, %lo(horizon_work)($a0)
    jal OrthonormalizeFromSecondColumn
     nop
    lui $a0, %hi(horizon_work)
    lw $a0, %lo(horizon_work)($a0)
    ori $v0, $zero, 0x3800
    addiu $a1, $a0, 0x20
    sw $v0, 0x28($a0)
    sw $v0, 0x24($a0)
    jal ScaleMatrix
     sw $v0, 0x20($a0)
    lui $a0, %hi(horizon_work)
    lw $a0, %lo(horizon_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(horizon_work)
    lw $a0, %lo(horizon_work)($a0)
    jal SetTransMatrix
     nop
    lui $a0, %hi(horizon_middle)
    addiu $a0, $a0, %lo(horizon_middle)
    lui $a1, %hi(horizon_top)
    addiu $a1, $a1, %lo(horizon_top)
    lui $a3, %hi(horizon_work)
    lw $a3, %lo(horizon_work)($a3)
    lui $a2, %hi(horizon_bottom)
    addiu $a2, $a2, %lo(horizon_bottom)
    addiu $v0, $a3, 0x34
    sw $v0, 0x10($sp)
    addiu $v0, $a3, 0x38
    sw $v0, 0x14($sp)
    addiu $v0, $a3, 0x3C
    sw $v0, 0x18($sp)
    addiu $v0, $a3, 0x40
    addiu $a3, $a3, 0x30
    jal RotTransPers3
     sw $v0, 0x1C($sp)
    lui $a1, %hi(horizon_upper_shades)
    addiu $a1, $a1, %lo(horizon_upper_shades)
    lui $v0, %hi(horizon_side)
    lw $v0, %lo(horizon_side)($v0)
    lui $a2, %hi(horizon_work)
    lw $a2, %lo(horizon_work)($a2)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lhu $v0, 0x36($a2)
    addu $a1, $v1, $a1
    sh $v0, 0x12($a1)
    lui $at, %hi(D_801EF312)
    addiu $at, $at, %lo(D_801EF312)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x32($a2)
    lui $s0, %hi(horizon_lower_shades)
    addiu $s0, $s0, %lo(horizon_lower_shades)
    sh $v0, 0x22($a1)
    lui $at, %hi(D_801EF322)
    addiu $at, $at, %lo(D_801EF322)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x32($a2)
    addu $a3, $v1, $s0
    sh $v0, 0x12($a3)
    lui $at, %hi(D_801EF35A)
    addiu $at, $at, %lo(D_801EF35A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x3A($a2)
    nop
    sh $v0, 0x22($a3)
    lui $at, %hi(D_801EF36A)
    addiu $at, $at, %lo(D_801EF36A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal AddPrim
     addiu $a0, $a0, 0x4060
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $v0, %hi(horizon_side)
    lw $v0, %lo(horizon_side)($v0)
    addiu $a0, $a0, 0x4060
    sll $a1, $v0, 3
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    jal AddPrim
     addu $a1, $a1, $s0
    lui $v0, %hi(horizon_side)
    lw $v0, %lo(horizon_side)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    xori $v0, $v0, 0x1
    lui $at, %hi(horizon_side)
    sw $v0, %lo(horizon_side)($at)
    bne $v1, $zero, .L801B5220
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5220:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
