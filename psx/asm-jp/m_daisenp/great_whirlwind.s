# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_daisenp 801B00A8 DrawGreatWhirlwindPuff
# WHAT IT DOES: Draws one puff that turns upward and moves it on.
# HOW: An animated sprite that faces the camera, one picture for each frame, a little nearer than it is. It turns about the whirlwind's middle,
#      further and further out, rises and grows. The task ends after its 12 pictures.
# Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
.section .text.DrawGreatWhirlwindPuff, "ax", @progbits
.globl DrawGreatWhirlwindPuff
DrawGreatWhirlwindPuff:
    addiu $sp, $sp, -0x50
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $s1, 0x44($sp)
    lui $s1, %hi(D_801B72DC)
    addiu $s1, $s1, %lo(D_801B72DC)
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    addiu $s0, $sp, 0x20
    sh $zero, 0x10($sp)
    sh $v0, 0x0($s1)
    lhu $v0, 0xC($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lhu $v0, 0x12($s2)
    addu $a2, $s0, $zero
    sh $zero, 0x1A($sp)
    sh $zero, 0x1C($sp)
    jal ApplyMatrixSV
     sh $v0, 0x18($sp)
    lhu $v0, 0x18($sp)
    lhu $v1, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x1A($sp)
    lhu $v1, 0x6($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1A($sp)
    lhu $v0, 0x1C($sp)
    lhu $v1, 0x8($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    lhu $a2, 0x10($s2)
    addu $a0, $s0, $zero
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(whirlwind_packet_pointer)
    lw $a3, %lo(whirlwind_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(whirlwind_packet_pointer)
    sw $v0, %lo(whirlwind_packet_pointer)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B01BC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B01BC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0234
     nop
    lhu $v0, 0x6($s2)
    lhu $a1, 0x2($s2)
    lhu $v1, 0x14($s2)
    lhu $a0, 0xE($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0xC($s2)
    lhu $v1, 0x10($s2)
    subu $v0, $v0, $a0
    sh $v0, 0xC($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 24
    addu $v1, $v1, $v0
    lhu $v0, 0x12($s2)
    lhu $a0, 0x16($s2)
    addiu $a1, $a1, 0x1
    sh $a1, 0x2($s2)
    sh $v1, 0x10($s2)
    lhu $v1, 0x16($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x12($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x16($s2)
.L801B0234:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_daisenp 801B0250 DrawGreatWhirlwindDust
# WHAT IT DOES: Draws four grains of dust and moves them to the whirlwind.
# HOW: In each frame each goes a 32nd of the way that is left to it. All four show the picture of the same frame. The task ends after 12 pictures.
# Entry: nothing; the running task holds the first grain's number. Exit: the packet pointer moves on.
.section .text.DrawGreatWhirlwindDust, "ax", @progbits
.globl DrawGreatWhirlwindDust
DrawGreatWhirlwindDust:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lhu $v0, 0x2($s3)
    addu $s2, $zero, $zero
    lui $at, %hi(D_801B72E8)
    sh $v0, %lo(D_801B72E8)($at)
    lh $s1, 0x18($s3)
    lui $s4, %hi(whirlwind_place)
    addiu $s4, $s4, %lo(whirlwind_place)
    sll $s0, $s1, 3
.L801B02A4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B03CC
     addiu $s1, $s1, 0x1
    lh $v0, 0x0($s4)
    lui $at, %hi(whirlwind_grains)
    addiu $at, $at, %lo(whirlwind_grains)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($s4)
    lui $at, %hi(D_801CF302)
    addiu $at, $at, %lo(D_801CF302)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($s4)
    lui $at, %hi(D_801CF304)
    addiu $at, $at, %lo(D_801CF304)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x18($sp)
    jal SquareRoot0
     addu $a0, $v0, $zero
    lw $v1, 0x10($sp)
    sra $v0, $v0, 5
    mult $v0, $v1
    lui $at, %hi(whirlwind_grains)
    addiu $at, $at, %lo(whirlwind_grains)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(whirlwind_grains)
    addiu $at, $at, %lo(whirlwind_grains)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    lw $v1, 0x14($sp)
    nop
    mult $v0, $v1
    lui $at, %hi(D_801CF302)
    addiu $at, $at, %lo(D_801CF302)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    mflo $v1
    sra $v1, $v1, 12
    addu $a0, $a0, $v1
    lui $at, %hi(D_801CF302)
    addiu $at, $at, %lo(D_801CF302)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    lw $v1, 0x18($sp)
    nop
    mult $v0, $v1
    lui $at, %hi(D_801CF304)
    addiu $at, $at, %lo(D_801CF304)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801CF304)
    addiu $at, $at, %lo(D_801CF304)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
.L801B03CC:
    lui $a0, %hi(whirlwind_grains)
    addiu $a0, $a0, %lo(whirlwind_grains)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801CF306)
    addiu $at, $at, %lo(D_801CF306)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addiu $s0, $s0, 0x8
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, %hi(whirlwind_grain_request)
    addiu $a0, $a0, %lo(whirlwind_grain_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(whirlwind_packet_pointer)
    lw $a3, %lo(whirlwind_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(whirlwind_packet_pointer)
    sw $v0, %lo(whirlwind_packet_pointer)($at)
    slti $v0, $s1, 0x137
    bne $v0, $zero, .L801B0440
     addiu $s2, $s2, 0x1
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B0440:
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B02A4
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0xB
    bne $v0, $zero, .L801B0464
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0464:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0488
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0488:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_daisenp 801B04AC RunGreatWhirlwind
# WHAT IT DOES: Runs the whirlwind.
# HOW: Frames 2 to 44 lay out four new grains on the ground round it, five in the second form, frames 5 to 49 start three puffs each. The stage gets
#      dark in 8 frames and light again from frame 48 on. The targets are hit in frame 55, and the task ends after frame 60. In the second form it
#      goes across the field and swings to both sides of its way. It stands still while the battle is paused.
# Entry: nothing; the running task is the whirlwind. Exit: its place in the effect's global; grains and puffs run as tasks.
.section .text.RunGreatWhirlwind, "ax", @progbits
.globl RunGreatWhirlwind
RunGreatWhirlwind:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B0AF0
     sw $s0, 0x18($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x2B
    beq $v0, $zero, .L801B0688
     nop
    lui $a0, %hi(DrawGreatWhirlwindDust)
    addiu $a0, $a0, %lo(DrawGreatWhirlwindDust)
    lui $s1, %hi(whirlwind_next_grain)
    lw $s1, %lo(whirlwind_next_grain)($s1)
    jal StartEffectTask
     ori $s5, $zero, 0x4
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lui $v0, %hi(whirlwind_crosses_field)
    lw $v0, %lo(whirlwind_crosses_field)($v0)
    nop
    beq $v0, $zero, .L801B0540
     sh $s1, 0x18($s0)
    ori $s5, $zero, 0x5
.L801B0540:
    beq $s5, $zero, .L801B0680
     addu $s3, $zero, $zero
    sll $s0, $s1, 3
.L801B054C:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0568
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0568:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     addiu $s4, $v0, 0x800
    lh $v1, 0x12($s2)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0590
     nop
    break 7
.L801B0590:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B05A8
     lui $at, 0x8000
    bne $v0, $at, .L801B05A8
     nop
    break 6
.L801B05A8:
    mfhi $a0
    lhu $v0, 0x4($s2)
    lhu $v1, 0x10($s2)
    lui $at, %hi(D_801CF302)
    addiu $at, $at, %lo(D_801CF302)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(whirlwind_grains)
    addiu $at, $at, %lo(whirlwind_grains)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042BE0
     addiu $s1, $s1, 0x1
    lh $v1, 0x12($s2)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B05FC
     nop
    break 7
.L801B05FC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0614
     lui $at, 0x8000
    bne $v0, $at, .L801B0614
     nop
    break 6
.L801B0614:
    mfhi $a0
    lhu $v0, 0x8($s2)
    lhu $v1, 0x10($s2)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801CF304)
    addiu $at, $at, %lo(D_801CF304)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lh $v0, 0x14($s2)
    nop
    mult $v0, $s4
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801CF306)
    addiu $at, $at, %lo(D_801CF306)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    slti $v0, $s1, 0x137
    bne $v0, $zero, .L801B0670
     addiu $s0, $s0, 0x8
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B0670:
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B054C
     nop
.L801B0680:
    lui $at, %hi(whirlwind_next_grain)
    sw $s1, %lo(whirlwind_next_grain)($at)
.L801B0688:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x5
    sltiu $v0, $v0, 0x2D
    beq $v0, $zero, .L801B0918
     nop
    addu $s3, $zero, $zero
    lui $s5, 0x6666
    ori $s5, $s5, 0x6667
    lui $s1, 0x94F
    ori $s1, $s1, 0x2095
.L801B06B4:
    jal func_80042BE0
     nop
    mult $v0, $s5
    lui $a0, %hi(DrawGreatWhirlwindPuff)
    addiu $a0, $a0, %lo(DrawGreatWhirlwindPuff)
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 10
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    jal StartEffectTask
     addiu $s4, $v0, 0xC00
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v0, %hi(whirlwind_next_grain)
    lw $v0, %lo(whirlwind_next_grain)($v0)
    nop
    addu $v0, $s3, $v0
    andi $v0, $v0, 0xFFF
    sll $v0, $v0, 6
    jal func_80042BE0
     sh $v0, 0xC($s0)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x20
    sh $v0, 0xE($s0)
    lh $v0, 0x14($s2)
    nop
    mult $v0, $s4
    lui $v1, %hi(whirlwind_crosses_field)
    lw $v1, %lo(whirlwind_crosses_field)($v1)
    mflo $v0
    sra $v0, $v0, 12
    beq $v1, $zero, .L801B0844
     sh $v0, 0x10($s0)
    jal func_80042BE0
     nop
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x20
    jal func_80042BE0
     sh $v0, 0x12($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x14($s0)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    j .L801B0904
     addiu $v0, $v0, 0x64
.L801B0844:
    jal func_80042BE0
     nop
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x30
    jal func_80042BE0
     sh $v0, 0x12($s0)
    lui $v1, 0x7E07
    ori $v1, $v1, 0xE07F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 6
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    subu $v0, $zero, $v0
    jal func_80042BE0
     sh $v0, 0x14($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x78
.L801B0904:
    sh $v0, 0x16($s0)
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B06B4
     nop
.L801B0918:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0950
     slti $v0, $v1, 0x30
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lh $v0, 0x2($s2)
    j .L801B0978
     sll $s0, $v0, 8
.L801B0950:
    bne $v0, $zero, .L801B0978
     ori $s0, $zero, 0x800
    addiu $v1, $v1, -0x30
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    ori $v1, $zero, 0x800
    subu $s0, $v1, $v0
.L801B0978:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x37
    bne $v1, $v0, .L801B09C0
     nop
    addu $s3, $zero, $zero
    ori $s1, $zero, 0x1
.L801B0990:
    lui $v1, %hi(whirlwind_targets)
    lw $v1, %lo(whirlwind_targets)($v1)
    sllv $v0, $s1, $s3
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B09B0
     nop
    jal ShowTargetHit
     addu $a0, $s3, $zero
.L801B09B0:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B0990
     nop
.L801B09C0:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L801B09DC
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    sh $v0, 0x0($s2)
.L801B09DC:
    lui $v0, %hi(whirlwind_crosses_field)
    lw $v0, %lo(whirlwind_crosses_field)($v0)
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    beq $v0, $zero, .L801B0AB8
     nop
    lui $s0, %hi(whirlwind_path_place)
    addiu $s0, $s0, %lo(whirlwind_path_place)
    lui $at, %hi(D_801CFCC2)
    sh $zero, %lo(D_801CFCC2)($at)
    lhu $v0, 0x0($s0)
    lui $a0, %hi(whirlwind_step)
    lhu $a0, %lo(whirlwind_step)($a0)
    lui $v1, %hi(D_801CFCC4)
    lhu $v1, %lo(D_801CFCC4)($v1)
    lui $a1, %hi(D_801CFCF0)
    lhu $a1, %lo(D_801CFCF0)($a1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x0($s0)
    lui $at, %hi(D_801CFCC4)
    sh $v1, %lo(D_801CFCC4)($at)
    lh $a0, 0xC($s2)
    jal rsin
     nop
    lh $v1, 0x18($s2)
    nop
    sll $s1, $v1, 3
    mult $s1, $v0
    lhu $v0, 0xC($s2)
    lhu $v1, 0xE($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xC($s2)
    mflo $v0
    lui $v1, %hi(whirlwind_side)
    lw $v1, %lo(whirlwind_side)($v1)
    sra $s4, $v0, 12
    mult $s4, $v1
    lhu $v1, 0x0($s0)
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lui $v0, %hi(D_801CFCE0)
    lw $v0, %lo(D_801CFCE0)($v0)
    nop
    mult $s4, $v0
    lui $v1, %hi(D_801CFCC4)
    lhu $v1, %lo(D_801CFCC4)($v1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
.L801B0AB8:
    lui $a1, %hi(whirlwind_place)
    addiu $a1, $a1, %lo(whirlwind_place)
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0AF0:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_daisenp 801B0B18 BeginGreatWhirlwind
# WHAT IT DOES: Sets the whirlwind up at the middle of the targets.
# HOW: In the second form it takes a point by chance beside the middle and the one opposite as the ends of its way, which it crosses in 60 frames,
#      and it is larger. The side it swings to is at right angles to the way. The task ends itself.
# Entry: nothing; the targets and the form in the effect's globals. Exit: the whirlwind runs as a task; its way, its side and its step.
.section .text.BeginGreatWhirlwind, "ax", @progbits
.globl BeginGreatWhirlwind
BeginGreatWhirlwind:
    addiu $sp, $sp, -0x30
    lui $a0, %hi(RunGreatWhirlwind)
    addiu $a0, $a0, %lo(RunGreatWhirlwind)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lui $a0, %hi(whirlwind_targets)
    lw $a0, %lo(whirlwind_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s1, 0x4
    lui $v0, %hi(whirlwind_crosses_field)
    lw $v0, %lo(whirlwind_crosses_field)($v0)
    nop
    beq $v0, $zero, .L801B0DE0
     sh $zero, 0x6($s1)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0BA4
     ori $s0, $zero, 0xFC0
    addiu $v0, $v1, 0xFFF
.L801B0BA4:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0xC($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    ori $v1, $zero, 0xD80
    sh $v1, 0x10($s1)
    ori $v1, $zero, 0x1B00
    sh $v1, 0x12($s1)
    ori $v1, $zero, 0x2507
    sh $v1, 0x14($s1)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x48
    jal func_80042BE0
     sh $v0, 0xE($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B0C18
     nop
    break 7
.L801B0C18:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B0C30
     lui $at, 0x8000
    bne $v0, $at, .L801B0C30
     nop
    break 6
.L801B0C30:
    mfhi $v1
    nop
    addiu $v1, $v1, -0x7E0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x10($sp)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B0C5C
     nop
    break 7
.L801B0C5C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B0C74
     lui $at, 0x8000
    bne $v0, $at, .L801B0C74
     nop
    break 6
.L801B0C74:
    mfhi $v1
    nop
    addiu $v1, $v1, -0x7E0
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sh $a2, 0x14($sp)
    lhu $v0, 0x4($s1)
    lhu $v1, 0x10($sp)
    sh $zero, 0x1A($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    lhu $v0, 0x8($s1)
    nop
    subu $v0, $v0, $a2
    sh $v0, 0x1C($sp)
    lhu $v0, 0x4($s1)
    lui $s0, %hi(whirlwind_way)
    addiu $s0, $s0, %lo(whirlwind_way)
    sh $zero, 0x12($sp)
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x8($s1)
    addu $a0, $s0, $zero
    addu $v0, $v0, $a2
    sh $v0, 0x14($sp)
    lui $v0, %hi(whirlwind_path_place)
    addiu $v0, $v0, %lo(whirlwind_path_place)
    lwl $v1, 0x13($sp)
    lwr $v1, 0x10($sp)
    lwl $a2, 0x17($sp)
    lwr $a2, 0x14($sp)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a2, 0x7($v0)
    swr $a2, 0x4($v0)
    lwl $v1, 0x3($v0)
    lwr $v1, 0x0($v0)
    lwl $a2, 0x7($v0)
    lwr $a2, 0x4($v0)
    swl $v1, 0x7($s1)
    swr $v1, 0x4($s1)
    swl $a2, 0xB($s1)
    swr $a2, 0x8($s1)
    lh $v0, 0x18($sp)
    lh $a2, 0x10($sp)
    lh $v1, 0x1C($sp)
    lh $a3, 0x14($sp)
    lui $at, %hi(D_801CFCCC)
    sw $zero, %lo(D_801CFCCC)($at)
    subu $v0, $v0, $a2
    subu $v1, $v1, $a3
    sw $v0, 0x0($s0)
    lui $at, %hi(D_801CFCD0)
    sw $v1, %lo(D_801CFCD0)($at)
    jal func_80039EC4
     addu $a1, $s0, $zero
    jal SquareRoot0
     addu $a0, $v0, $zero
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    lw $a1, 0x0($s0)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    sra $v0, $v0, 31
    subu $v1, $v1, $v0
    mult $v1, $a1
    mflo $a0
    lui $v0, %hi(D_801CFCD0)
    lw $v0, %lo(D_801CFCD0)($v0)
    nop
    mult $v1, $v0
    lui $at, %hi(D_801CFCDC)
    sw $zero, %lo(D_801CFCDC)($at)
    lui $at, %hi(D_801CFCEC)
    sw $zero, %lo(D_801CFCEC)($at)
    lui $at, %hi(D_801CFCE0)
    sw $a1, %lo(D_801CFCE0)($at)
    subu $v0, $zero, $v0
    sra $a0, $a0, 12
    lui $at, %hi(whirlwind_side)
    sw $v0, %lo(whirlwind_side)($at)
    lui $at, %hi(whirlwind_step)
    sw $a0, %lo(whirlwind_step)($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801CFCF0)
    sw $v0, %lo(D_801CFCF0)($at)
    j .L801B0DF8
     sh $v1, 0x18($s1)
.L801B0DE0:
    ori $v0, $zero, 0x900
    sh $v0, 0x10($s1)
    ori $v0, $zero, 0x1200
    sh $v0, 0x12($s1)
    ori $v0, $zero, 0x1EA0
    sh $v0, 0x14($s1)
.L801B0DF8:
    lui $a1, %hi(whirlwind_place)
    addiu $a1, $a1, %lo(whirlwind_place)
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_daisenp 801B0E38 StartGreatWhirlwind
# WHAT IT DOES: Starts the whirlwind in the form that was chosen before.
# HOW: Starts the task that changes the drawing buffers, sends the textures to video RAM, starts the task that sets the whirlwind up and plays the
#      sound.
# Entry: targets as bits, attacker. Exit: the targets and the first grain's number in the effect's globals.
.section .text.StartGreatWhirlwind, "ax", @progbits
.globl StartGreatWhirlwind
StartGreatWhirlwind:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(GreatWhirlwindPacketBufferTask)
    addiu $a0, $a0, %lo(GreatWhirlwindPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(whirlwind_textures)
    addiu $a0, $a0, %lo(whirlwind_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(whirlwind_packet_task)
    sw $v0, %lo(whirlwind_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(BeginGreatWhirlwind)
    addiu $a0, $a0, %lo(BeginGreatWhirlwind)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(whirlwind_targets)
    sw $a0, %lo(whirlwind_targets)($at)
    lui $at, %hi(whirlwind_next_grain)
    sw $zero, %lo(whirlwind_next_grain)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x16A
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
