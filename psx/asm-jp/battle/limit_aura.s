# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D6840 DrawLimitAuraModel
# WHAT IT DOES: Draws the light of a limit from the model of one quarter of it.
# HOW: Four times, turned over along x, then along x and z, then along z. Each time the matrix is set again, since the
#      drawing turns it over in place. The scroll and the palette that the caller may have set go back to 0.
# Entry: the matrix. Exit: nothing.
.section .text.DrawLimitAuraModel, "ax", @progbits
.globl DrawLimitAuraModel
DrawLimitAuraModel:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal SetFarColor
     sw $s0, 0x10($sp)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $s0, %hi(D_800F1C24)
    addiu $s0, $s0, %lo(D_800F1C24)
    addiu $s2, $s0, -0x4
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    addiu $v1, $zero, -0x6
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lw $v0, 0x0($s0)
    addiu $a1, $a1, 0x70
    and $v0, $v0, $v1
    jal DrawEffectModel
     sw $v0, 0x0($s0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x0($s0)
    addiu $a1, $a1, 0x70
    ori $v0, $v0, 0x1
    jal DrawEffectModel
     sw $v0, 0x0($s0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x0($s0)
    addiu $a1, $a1, 0x70
    ori $v0, $v0, 0x4
    jal DrawEffectModel
     sw $v0, 0x0($s0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    addiu $v1, $zero, -0x2
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lw $v0, 0x0($s0)
    addiu $a1, $a1, 0x70
    and $v0, $v0, $v1
    jal DrawEffectModel
     sw $v0, 0x0($s0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    sh $zero, 0x4($s0)
    sh $zero, 0xA($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D6998 DrawSpreadingLimitAura
# WHAT IT DOES: The task of a ring of light that spreads over the ground from a unit.
# HOW: Its width grows by a quarter in each frame, its height rises and falls with a sine. In the second half it
#      goes out.
# Entry: nothing. Exit: nothing; the task ends after 16 frames.
.section .text.DrawSpreadingLimitAura, "ax", @progbits
.globl DrawSpreadingLimitAura
DrawSpreadingLimitAura:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x2($s0)
    jal rsin
     sll $a0, $a0, 7
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_800F1C38)
    sh $v0, %lo(D_800F1C38)($at)
    lh $v0, 0x2($s0)
    nop
    sll $v0, $v0, 10
    lui $at, %hi(D_800F1C40)
    sh $v0, %lo(D_800F1C40)($at)
    lui $at, %hi(limit_ground_matrix)
    sh $v0, %lo(limit_ground_matrix)($at)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800D6A14
     addiu $v0, $v1, -0x8
    lui $at, %hi(D_800F1C2A)
    sh $zero, %lo(D_800F1C2A)($at)
    j .L800D6A20
     nop
.L800D6A14:
    sll $v0, $v0, 9
    lui $at, %hi(D_800F1C2A)
    sh $v0, %lo(D_800F1C2A)($at)
.L800D6A20:
    lui $a1, %hi(D_800F1C44)
    addiu $a1, $a1, %lo(D_800F1C44)
    lh $v0, 0x4($s0)
    lui $a2, %hi(limit_ground_view)
    lw $a2, %lo(limit_ground_view)($a2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_800F1C48)
    sw $zero, %lo(D_800F1C48)($at)
    sw $v0, 0x0($a1)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_800F1C4C)
    sw $v0, %lo(D_800F1C4C)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    lui $a0, %hi(limit_ground_view)
    lw $a0, %lo(limit_ground_view)($a0)
    lui $v0, %hi(limit_aura_ground_model)
    addiu $v0, $v0, %lo(limit_aura_ground_model)
    lui $at, %hi(limit_aura_request)
    sw $v0, %lo(limit_aura_request)($at)
    jal DrawLimitAuraModel
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L800D6AB8
     ori $v1, $zero, 0x10
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800D6AB8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L800D6AB8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D6ACC DrawRisingLimitAura
# WHAT IT DOES: The task of a pillar of light that rises from a unit.
# HOW: It widens all the time and grows in height for the first half. In the second half it goes out.
# Entry: nothing. Exit: nothing; the task ends after 16 frames.
.section .text.DrawRisingLimitAura, "ax", @progbits
.globl DrawRisingLimitAura
DrawRisingLimitAura:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    lui $at, %hi(D_800F1C64)
    sh $v0, %lo(D_800F1C64)($at)
    lui $at, %hi(limit_pillar_matrix)
    sh $v0, %lo(limit_pillar_matrix)($at)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800D6B48
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    lui $at, %hi(D_800F1C5C)
    sh $v0, %lo(D_800F1C5C)($at)
    lui $at, %hi(D_800F1C2A)
    sh $zero, %lo(D_800F1C2A)($at)
    j .L800D6B74
     nop
.L800D6B48:
    slti $v0, $v1, 0x10
    beq $v0, $zero, .L800D6B74
     ori $v0, $zero, 0x6000
    lui $at, %hi(D_800F1C5C)
    sh $v0, %lo(D_800F1C5C)($at)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, -0x8
    sll $v0, $v0, 9
    lui $at, %hi(D_800F1C2A)
    sh $v0, %lo(D_800F1C2A)($at)
.L800D6B74:
    lui $a1, %hi(D_800F1C68)
    addiu $a1, $a1, %lo(D_800F1C68)
    lh $v0, 0x4($s0)
    lui $a2, %hi(limit_pillar_view)
    lw $a2, %lo(limit_pillar_view)($a2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_800F1C6C)
    sw $zero, %lo(D_800F1C6C)($at)
    sw $v0, 0x0($a1)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_800F1C70)
    sw $v0, %lo(D_800F1C70)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    lui $a0, %hi(limit_pillar_view)
    lw $a0, %lo(limit_pillar_view)($a0)
    lui $v0, %hi(limit_aura_pillar_model)
    addiu $v0, $v0, %lo(limit_aura_pillar_model)
    lui $at, %hi(limit_aura_request)
    sw $v0, %lo(limit_aura_request)($at)
    jal DrawLimitAuraModel
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L800D6C0C
     ori $v1, $zero, 0x10
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800D6C0C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L800D6C0C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D6C20 DrawClosingLimitAura
# WHAT IT DOES: The task of a ring of light that draws together around a unit.
# HOW: The spreading ring run backwards, from frame 14. It lights up in the first half and goes out in the second, with
#      another part of the texture and another palette.
# Entry: nothing. Exit: nothing; the task ends after 16 frames.
.section .text.DrawClosingLimitAura, "ax", @progbits
.globl DrawClosingLimitAura
DrawClosingLimitAura:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x2($s1)
    ori $s0, $zero, 0xE
    subu $a0, $s0, $a0
    jal rsin
     sll $a0, $a0, 7
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_800F1C80)
    sh $v0, %lo(D_800F1C80)($at)
    lh $v0, 0x2($s1)
    nop
    subu $s0, $s0, $v0
    sll $s0, $s0, 10
    lui $at, %hi(D_800F1C88)
    sh $s0, %lo(D_800F1C88)($at)
    lui $at, %hi(limit_closing_matrix)
    sh $s0, %lo(limit_closing_matrix)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800D6CB8
     sll $v0, $v1, 12
    subu $v0, $zero, $v0
    bgez $v0, .L800D6CAC
     nop
    addiu $v0, $v0, 0x7
.L800D6CAC:
    sra $v0, $v0, 3
    j .L800D6CC0
     addiu $v0, $v0, 0x1000
.L800D6CB8:
    addiu $v0, $v1, -0x8
    sll $v0, $v0, 9
.L800D6CC0:
    lui $at, %hi(D_800F1C2A)
    sh $v0, %lo(D_800F1C2A)($at)
    lui $a1, %hi(D_800F1C8C)
    addiu $a1, $a1, %lo(D_800F1C8C)
    lh $v0, 0x4($s1)
    lui $a2, %hi(limit_closing_view)
    lw $a2, %lo(limit_closing_view)($a2)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_800F1C90)
    sw $zero, %lo(D_800F1C90)($at)
    sw $v0, 0x0($a1)
    lh $v0, 0x8($s1)
    nop
    lui $at, %hi(D_800F1C94)
    sw $v0, %lo(D_800F1C94)($at)
    jal CompMatrix
     addiu $a1, $a1, -0x14
    lui $a0, %hi(limit_closing_view)
    lw $a0, %lo(limit_closing_view)($a0)
    lui $v0, %hi(limit_aura_ground_model)
    addiu $v0, $v0, %lo(limit_aura_ground_model)
    lui $at, %hi(limit_aura_request)
    sw $v0, %lo(limit_aura_request)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_800F1C28)
    sh $v0, %lo(D_800F1C28)($at)
    lui $at, %hi(D_800F1C2E)
    sh $v0, %lo(D_800F1C2E)($at)
    jal DrawLimitAuraModel
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L800D6D74
     ori $v1, $zero, 0x10
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800D6D74
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L800D6D74:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D6D8C LimitSparkTask
# WHAT IT DOES: The task of a spark that flies in to the middle of a unit.
# HOW: The way that is left goes from 1 to 0. The spark swings to one side on its way and becomes smaller, and it comes
#      nearer to the camera at first.
# Entry: nothing. Exit: nothing; the task ends after 8 frames.
.section .text.LimitSparkTask, "ax", @progbits
.globl LimitSparkTask
LimitSparkTask:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    sll $v0, $v0, 12
    bgez $v0, .L800D6DD4
     ori $s1, $zero, 0x1000
    addiu $v0, $v0, 0x7
.L800D6DD4:
    sra $v0, $v0, 3
    subu $s1, $s1, $v0
    srl $a0, $s1, 31
    addu $a0, $s1, $a0
    jal rsin
     sra $a0, $a0, 1
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     addu $s2, $v0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s0, $s3, 0x4
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal RotTrans
     addiu $a2, $sp, 0x20
    lw $v1, 0x18($sp)
    ori $v0, $zero, 0x200
    subu $v0, $v0, $v1
    mult $v0, $s1
    addu $a0, $s0, $zero
    sll $a1, $s1, 2
    addu $a1, $a1, $s1
    sll $a1, $a1, 8
    subu $a1, $zero, $a1
    sra $a1, $a1, 12
    addiu $a1, $a1, 0xA00
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    mflo $a2
    jal PlaceScaledBillboard
     sra $a2, $a2, 12
    lh $v1, 0xC($s3)
    nop
    mult $v1, $s1
    mflo $a0
    lh $v1, 0x14($s3)
    nop
    mult $v1, $s2
    lw $a1, 0x14($v0)
    sra $a0, $a0, 12
    mflo $v1
    sra $v1, $v1, 11
    addu $a0, $a0, $v1
    addu $a0, $a0, $a1
    sw $a0, 0x14($v0)
    lh $v1, 0xE($s3)
    nop
    mult $v1, $s1
    mflo $v1
    lh $a0, 0x16($s3)
    nop
    mult $a0, $s2
    addu $a0, $v0, $zero
    sra $v1, $v1, 12
    lw $a1, 0x18($a0)
    mflo $v0
    sra $v0, $v0, 11
    addu $v1, $v1, $v0
    addu $v1, $v1, $a1
    jal SetTransMatrix
     sw $v1, 0x18($a0)
    lui $v1, %hi(D_800F1CA6)
    addiu $v1, $v1, %lo(D_800F1CA6)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lh $v0, 0x0($s3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 1
    lui $at, %hi(limit_spark_palettes)
    addiu $at, $at, %lo(limit_spark_palettes)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L800D6F58
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800D6F58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L800D6F58:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine battle 800D6F78 StartLimitSparksTask
# WHAT IT DOES: The task that sends out the sparks, one in each frame.
# HOW: Each comes from a direction by chance, 200 away on the screen, and swings at a right angle to it.
#      Bug: the number that picks its palette has a part that was never set, so it holds what the register held.
# Entry: nothing. Exit: nothing; the task ends after 23 frames.
.section .text.StartLimitSparksTask, "ax", @progbits
.globl StartLimitSparksTask
StartLimitSparksTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x70
    sw $s0, 0x60($sp)
    lui $s0, %hi(drawTasks)
    addiu $s0, $s0, %lo(drawTasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L800D70A4
     addu $s2, $v0, $s0
    lui $a0, %hi(LimitSparkTask)
    addiu $a0, $a0, %lo(LimitSparkTask)
    jal StartDrawTask
     nop
    lui $v1, 0x6666
    lh $a0, 0x2($s2)
    ori $v1, $v1, 0x6667
    addu $a0, $a0, $s1
    mult $a0, $v1
    sll $s1, $v0, 5
    addu $s1, $s1, $s0
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sh $a0, 0x0($s1)
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042BE0
     nop
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rcos
     sh $v1, 0xC($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0xC($s1)
    sra $v1, $v1, 12
    sh $v1, 0xE($s1)
    sh $v1, 0x14($s1)
    subu $v0, $zero, $v0
    sh $v0, 0x16($s1)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L800D70A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L800D70A4:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine battle 800D70C0 RepeatLimitAuraTask
# WHAT IT DOES: The task that starts one light after the other at a unit.
# HOW: One in every fourth frame, by the routine the task holds, at the task's own place.
# Entry: nothing. Exit: nothing; the task ends after 13 frames, with four lights started.
.section .text.RepeatLimitAuraTask, "ax", @progbits
.globl RepeatLimitAuraTask
RepeatLimitAuraTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(drawTasks)
    addiu $s1, $s1, %lo(drawTasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L800D7160
     addu $s0, $v0, $s1
    lhu $v0, 0x2($s0)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L800D713C
     nop
    lw $a0, 0x1C($s0)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
.L800D713C:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0xD
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800D7160
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L800D7160:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D7178 StartLimitAura
# WHAT IT DOES: Starts one of the lights of a limit at the middle of a unit.
# HOW: 0 spreads over the ground, 1 rises, 2 draws together, 3 spreads and has sparks fly in as well.
# Entry: the unit, the kind. Exit: nothing.
.section .text.StartLimitAura, "ax", @progbits
.globl StartLimitAura
StartLimitAura:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(RepeatLimitAuraTask)
    addiu $a0, $a0, %lo(RepeatLimitAuraTask)
    sw $ra, 0x1C($sp)
    jal StartDrawTask
     sw $s2, 0x18($sp)
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    addu $s0, $v0, $s2
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    ori $v0, $zero, 0x1
    beq $s1, $v0, .L800D7238
     slti $v0, $s1, 0x2
    beq $v0, $zero, .L800D720C
     nop
    beq $s1, $zero, .L800D7228
     nop
    j .L800D7298
     nop
.L800D720C:
    ori $v0, $zero, 0x2
    beq $s1, $v0, .L800D7248
     ori $v0, $zero, 0x3
    beq $s1, $v0, .L800D7258
     nop
    j .L800D7298
     nop
.L800D7228:
    lui $v0, %hi(DrawSpreadingLimitAura)
    addiu $v0, $v0, %lo(DrawSpreadingLimitAura)
    j .L800D7298
     sw $v0, 0x1C($s0)
.L800D7238:
    lui $v0, %hi(DrawRisingLimitAura)
    addiu $v0, $v0, %lo(DrawRisingLimitAura)
    j .L800D7298
     sw $v0, 0x1C($s0)
.L800D7248:
    lui $v0, %hi(DrawClosingLimitAura)
    addiu $v0, $v0, %lo(DrawClosingLimitAura)
    j .L800D7298
     sw $v0, 0x1C($s0)
.L800D7258:
    lui $v0, %hi(DrawSpreadingLimitAura)
    addiu $v0, $v0, %lo(DrawSpreadingLimitAura)
    lui $a0, %hi(StartLimitSparksTask)
    addiu $a0, $a0, %lo(StartLimitSparksTask)
    jal StartDrawTask
     sw $v0, 0x1C($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
.L800D7298:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D72B4 ShortScreenFadeTask
# WHAT IT DOES: The task that makes the screen white for two frames.
# HOW: Goes to full white at once in the first frame and back at once in the third.
# Entry: nothing. Exit: nothing; the task ends after 3 frames.
.section .text.ShortScreenFadeTask, "ax", @progbits
.globl ShortScreenFadeTask
ShortScreenFadeTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L800D732C
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L800D72FC
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L800D72FC:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800D731C
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x1
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L800D731C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L800D732C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
