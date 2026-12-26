# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_heart2 801B0F9C DrawHeartVortex
# WHAT IT DOES: Draws the vortex on the ground.
# HOW: Two sprites laid flat by a matrix that is written by hand. The palettes with the turning colours are put into video memory one after the
#      other, one a frame, so that it seems to spin. Opens for 20 frames, stays 40 and closes in 10.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawHeartVortex, "ax", @progbits
.globl DrawHeartVortex
DrawHeartVortex:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B1008
     nop
    lui $v0, %hi(vortex_size)
    lw $v0, %lo(vortex_size)($v0)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B1078
     subu $v1, $v0, $v1
.L801B1008:
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L801B1028
     addiu $v1, $v1, -0x28
    lui $v1, %hi(vortex_size)
    lw $v1, %lo(vortex_size)($v1)
    j .L801B107C
     addu $v0, $v1, $zero
.L801B1028:
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B1070
     addiu $v0, $zero, -0x1
    lui $a0, %hi(vortex_size)
    lw $a0, %lo(vortex_size)($a0)
    nop
    subu $v0, $zero, $a0
    mult $v0, $v1
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    j .L801B1078
     addu $v1, $v0, $a0
.L801B1070:
    j .L801B11B0
     sh $v0, 0x0($s0)
.L801B1078:
    addu $v0, $v1, $zero
.L801B107C:
    lui $a1, %hi(vortex_matrix)
    addiu $a1, $a1, %lo(vortex_matrix)
    lui $at, %hi(D_801CFB4E)
    sh $v0, %lo(D_801CFB4E)($at)
    sh $v0, 0x0($a1)
    subu $v0, $zero, $v1
    lui $at, %hi(D_801CFB4A)
    sh $v0, %lo(D_801CFB4A)($at)
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801CFB58)
    sw $zero, %lo(D_801CFB58)($at)
    lui $at, %hi(D_801CFB54)
    sw $v0, %lo(D_801CFB54)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801CFB5C)
    sw $v0, %lo(D_801CFB5C)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(vortex_lower_request)
    addiu $a0, $a0, %lo(vortex_lower_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(vortex_packet_pointer)
    lw $a3, %lo(vortex_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $a0, %hi(vortex_upper_request)
    addiu $a0, $a0, %lo(vortex_upper_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $v0, $zero
    lui $at, %hi(vortex_packet_pointer)
    sw $a3, %lo(vortex_packet_pointer)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $a0, 0x8888
    lhu $v1, 0x2($s0)
    ori $a0, $a0, 0x8889
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    mult $a1, $a0
    lui $at, %hi(vortex_packet_pointer)
    sw $v0, %lo(vortex_packet_pointer)($at)
    lui $a0, %hi(vortex_palette_area)
    addiu $a0, $a0, %lo(vortex_palette_area)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    sra $a1, $a1, 11
    lui $v0, %hi(vortex_palettes)
    addiu $v0, $v0, %lo(vortex_palettes)
    jal ImageQueueLoad
     addu $a1, $a1, $v0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B11B0
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B11B0:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_heart2 801B11C4 DrawHeartVortexLight
# WHAT IT DOES: Moves and draws a light that is drawn into the vortex.
# HOW: Goes straight to the middle in 32 frames, but is shown higher by half a sine wave, up to 1000, so that it flies in a bow.
# Entry: nothing; in the running task valueC is the size. Exit: the packet pointer moves on.
.section .text.DrawHeartVortexLight, "ax", @progbits
.globl DrawHeartVortexLight
DrawHeartVortexLight:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B120C
     sll $v0, $v1, 6
    addiu $v1, $v1, -0x2
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B122C
     ori $v0, $zero, 0x80
.L801B120C:
    lui $at, %hi(D_801CFB72)
    sb $v0, %lo(D_801CFB72)($at)
    lui $at, %hi(D_801CFB71)
    sb $v0, %lo(D_801CFB71)($at)
    lui $at, %hi(D_801CFB70)
    sb $v0, %lo(D_801CFB70)($at)
    j .L801B1238
     nop
.L801B122C:
    addiu $v0, $zero, -0x1
    j .L801B1304
     sh $v0, 0x0($s0)
.L801B1238:
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x10($sp)
    lh $a0, 0x2($s0)
    jal rsin
     sll $a0, $a0, 6
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x6($s0)
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x8($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x14($sp)
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(vortex_light_request)
    addiu $a0, $a0, %lo(vortex_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(vortex_packet_pointer)
    lw $a3, %lo(vortex_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(vortex_packet_pointer)
    sw $v0, %lo(vortex_packet_pointer)($at)
    bne $v1, $zero, .L801B1304
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $a1, 0x10($s0)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    lhu $a0, 0xE($s0)
    sh $v1, 0x4($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B1304:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_heart2 801B1318 DrawHeartVortexColumn
# WHAT IT DOES: Draws the model that stands on the vortex.
# HOW: Gets wider for 20 frames, stays 30 and gets dark in 10; its height stays the same. Turns by 32 a frame.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawHeartVortexColumn, "ax", @progbits
.globl DrawHeartVortexColumn
DrawHeartVortexColumn:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B13A8
     nop
    lui $v0, %hi(vortex_column_size)
    lw $v0, %lo(vortex_column_size)($v0)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    ori $v0, $zero, 0x80
    sra $v1, $v1, 31
    lui $at, %hi(D_801CFB9A)
    sh $v0, %lo(D_801CFB9A)($at)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801CFB88)
    sw $v0, %lo(D_801CFB88)($at)
    lui $at, %hi(vortex_column_scale)
    sw $v0, %lo(vortex_column_scale)($at)
    j .L801B1448
     nop
.L801B13A8:
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B13E0
     ori $v0, $zero, 0x80
    lui $v1, %hi(vortex_column_size)
    lw $v1, %lo(vortex_column_size)($v1)
    lui $at, %hi(D_801CFB9A)
    sh $v0, %lo(D_801CFB9A)($at)
    lui $at, %hi(D_801CFB88)
    sw $v1, %lo(D_801CFB88)($at)
    lui $at, %hi(vortex_column_scale)
    sw $v1, %lo(vortex_column_scale)($at)
    j .L801B1448
     nop
.L801B13E0:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B143C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    lui $v0, %hi(vortex_column_size)
    lw $v0, %lo(vortex_column_size)($v0)
    sra $v1, $v1, 31
    lui $at, %hi(D_801CFB88)
    sw $v0, %lo(D_801CFB88)($at)
    lui $at, %hi(vortex_column_scale)
    sw $v0, %lo(vortex_column_scale)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801CFB9A)
    sh $v0, %lo(D_801CFB9A)($at)
    j .L801B1448
     nop
.L801B143C:
    addiu $v0, $zero, -0x1
    j .L801B1500
     sh $v0, 0x0($s1)
.L801B1448:
    lui $v1, %hi(D_801CFB7A)
    addiu $v1, $v1, %lo(D_801CFB7A)
    addiu $a0, $v1, -0x2
    lh $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    lui $a1, %hi(vortex_column_scale)
    addiu $a1, $a1, %lo(vortex_column_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    lh $v0, 0x4($s1)
    addiu $s0, $sp, 0x30
    sw $zero, 0x28($sp)
    sw $v0, 0x24($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(vortex_column_request)
    addiu $a0, $a0, %lo(vortex_column_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(vortex_packet_pointer)
    lw $a3, %lo(vortex_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(vortex_packet_pointer)
    sw $v0, %lo(vortex_packet_pointer)($at)
    bne $v1, $zero, .L801B1500
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1500:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_heart2 801B17A0 RunHeartVortex
# WHAT IT DOES: Runs the vortex frame by frame.
# HOW: Frame 0 opens the vortex, frame 2 the model that turns on it. For 30 frames three lights a frame start at random places around it and are
#      drawn in within 32 frames. In frame 20 every target that the action hits is drawn in too; for the others the battle is told at once. The
#      task ends at 30.
# Entry: nothing; the targets and the sizes are kept in globals. Exit: nothing.
.section .text.RunHeartVortex, "ax", @progbits
.globl RunHeartVortex
RunHeartVortex:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1C38
     addu $s4, $v0, $s0
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B1834
     nop
    lui $a0, %hi(DrawHeartVortex)
    addiu $a0, $a0, %lo(DrawHeartVortex)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lui $a1, %hi(vortex_middle)
    addiu $a1, $a1, %lo(vortex_middle)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
.L801B1834:
    lhu $v0, 0x2($s4)
    nop
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B1A30
     nop
    addu $s1, $zero, $zero
    lui $s2, %hi(vortex_middle)
    addiu $s2, $s2, %lo(vortex_middle)
    lui $s3, %hi(vortex_reach)
    addiu $s3, $s3, %lo(vortex_reach)
.L801B185C:
    lui $a0, %hi(DrawHeartVortexLight)
    addiu $a0, $a0, %lo(DrawHeartVortexLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lui $v1, %hi(vortex_reach)
    lw $v1, %lo(vortex_reach)($v1)
    nop
    sll $v1, $v1, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B18A0
     nop
    break 7
.L801B18A0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B18B8
     lui $at, 0x8000
    bne $v0, $at, .L801B18B8
     nop
    break 6
.L801B18B8:
    mfhi $a0
    lhu $v0, 0x0($s2)
    lhu $v1, 0x0($s3)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, %hi(vortex_reach)
    lw $v1, %lo(vortex_reach)($v1)
    subu $v0, $zero, $v0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B18F0
     nop
    break 7
.L801B18F0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1908
     lui $at, 0x8000
    bne $v0, $at, .L801B1908
     nop
    break 6
.L801B1908:
    mfhi $v1
    jal func_80042DA8
     sh $v1, 0x6($s0)
    lui $v1, %hi(vortex_reach)
    lw $v1, %lo(vortex_reach)($v1)
    nop
    sll $v1, $v1, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1934
     nop
    break 7
.L801B1934:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B194C
     lui $at, 0x8000
    bne $v0, $at, .L801B194C
     nop
    break 6
.L801B194C:
    mfhi $a0
    lhu $v0, 0x4($s2)
    lhu $v1, 0x0($s3)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lh $v1, 0x0($s2)
    lh $v0, 0x4($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1980
     nop
    addiu $v0, $v0, 0x1F
.L801B1980:
    lh $v1, 0x6($s0)
    sra $v0, $v0, 5
    sh $v0, 0xC($s0)
    subu $v0, $zero, $v1
    bgez $v0, .L801B199C
     nop
    addiu $v0, $v0, 0x1F
.L801B199C:
    sra $v0, $v0, 5
    sh $v0, 0xE($s0)
    lh $v1, 0x4($s2)
    lh $v0, 0x8($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B19C0
     addiu $s1, $s1, 0x1
    addiu $v0, $v0, 0x1F
.L801B19C0:
    sra $v0, $v0, 5
    jal func_80042DA8
     sh $v0, 0x10($s0)
    lui $v1, %hi(vortex_largest_light)
    lw $v1, %lo(vortex_largest_light)($v1)
    lui $a0, %hi(vortex_smallest_light)
    lw $a0, %lo(vortex_smallest_light)($a0)
    nop
    subu $v1, $v1, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B19F4
     nop
    break 7
.L801B19F4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1A0C
     lui $at, 0x8000
    bne $v0, $at, .L801B1A0C
     nop
    break 6
.L801B1A0C:
    mfhi $v1
    lui $v0, %hi(vortex_smallest_light)
    lhu $v0, %lo(vortex_smallest_light)($v0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B185C
     nop
.L801B1A30:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B1A94
     ori $v0, $zero, 0x14
    lui $a0, %hi(DrawHeartVortexColumn)
    addiu $a0, $a0, %lo(DrawHeartVortexColumn)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(vortex_middle)
    addiu $a1, $a1, %lo(vortex_middle)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    sh $zero, 0x6($s0)
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x14
.L801B1A94:
    bne $v1, $v0, .L801B1C14
     nop
    addu $s1, $zero, $zero
    lui $s5, %hi(vortex_middle)
    addiu $s5, $s5, %lo(vortex_middle)
    lui $s3, 0x8888
    ori $s3, $s3, 0x8889
    addu $s2, $zero, $zero
.L801B1AB4:
    ori $v0, $zero, 0x1
    lui $v1, %hi(vortex_targets)
    lw $v1, %lo(vortex_targets)($v1)
    sllv $v0, $v0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B1C04
     nop
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    nop
    srav $v0, $v0, $s1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1BFC
     nop
    lui $a0, %hi(PullTargetIntoHeartVortex)
    addiu $a0, $a0, %lo(PullTargetIntoHeartVortex)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $s2
    lwl $v0, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s2
    lwr $v0, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $s2
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s2
    lwr $v1, 0x0($at)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    sh $s1, 0x16($s0)
    sh $v0, 0x14($s0)
    lh $v1, 0x0($s5)
    lh $v0, 0x4($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s3
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0x2($s5)
    lh $v0, 0x6($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s3
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x4($s5)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s3
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    j .L801B1C04
     sh $v0, 0x10($s0)
.L801B1BFC:
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B1C04:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B1AB4
     addiu $s2, $s2, 0xB9C
.L801B1C14:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B1C28
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1C28:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1C38:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_heart2 801B1C60 OpenHeartVortex
# WHAT IT DOES: Prepares the turning colours of the vortex and starts its task and its sound.
# HOW: Reads 15 colours of a palette in the loaded textures and writes 15 palettes, in each of which they stand one place further round; the
#      first colour is always clear. The vortex lies at the middle of the targets.
# Entry: the target, the attacker; neither is used. Exit: the palettes, the middle.
.section .text.OpenHeartVortex, "ax", @progbits
.globl OpenHeartVortex
OpenHeartVortex:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(vortex_targets)
    lw $a0, %lo(vortex_targets)($a0)
    lui $a1, %hi(vortex_middle)
    addiu $a1, $a1, %lo(vortex_middle)
    sw $ra, 0x10($sp)
    jal GetTargetsCentre
     nop
    lui $t2, %hi(vortex_colours)
    addiu $t2, $t2, %lo(vortex_colours)
    addu $a3, $zero, $zero
    lui $t4, %hi(vortex_palettes)
    addiu $t4, $t4, %lo(vortex_palettes)
    lui $t3, 0x8888
    ori $t3, $t3, 0x8889
    addu $t0, $zero, $zero
.L801B1CA0:
    lhu $t1, 0x0($t2)
    addiu $t2, $t2, 0x2
    addu $a1, $zero, $zero
    addu $a2, $t4, $zero
    lui $at, %hi(vortex_palettes)
    addiu $at, $at, %lo(vortex_palettes)
    addu $at, $at, $t0
    sh $zero, 0x0($at)
.L801B1CC0:
    addu $a0, $a1, $a3
    mult $a0, $t3
    addiu $a1, $a1, 0x1
    sra $v1, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    addu $a0, $a0, $a2
    sh $t1, 0x2($a0)
    slti $v0, $a1, 0xF
    bne $v0, $zero, .L801B1CC0
     addiu $a2, $a2, 0x20
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xF
    bne $v0, $zero, .L801B1CA0
     addiu $t0, $t0, 0x20
    lui $a0, %hi(RunHeartVortex)
    addiu $a0, $a0, %lo(RunHeartVortex)
    jal StartEffectTask
     nop
    lui $a0, %hi(vortex_targets)
    lw $a0, %lo(vortex_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x4F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_heart2 801B1D54 AwaitHeartVortexEnd
# WHAT IT DOES: Waits until the card has hit, works out the sizes of the vortex and starts it.
# HOW: In frame 90 the size of the target's body and 224 more, but not over 1900, gives the size of the vortex, the space it draws lights from,
#      the size of the lights and that of the model on it. Then the task ends.
# Entry: nothing; the target is kept in a global. Exit: the sizes.
.section .text.AwaitHeartVortexEnd, "ax", @progbits
.globl AwaitHeartVortexEnd
AwaitHeartVortexEnd:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1F04
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B1EF4
     nop
    lui $t3, %hi(vortex_target)
    lw $t3, %lo(vortex_target)($t3)
    nop
    sll $v1, $t3, 1
    addu $v1, $v1, $t3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $t3
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $a2, $v0, 0xE0
    slti $v0, $a2, 0x76D
    bne $v0, $zero, .L801B1DE4
     lui $a1, 0xCA6D
    ori $a2, $zero, 0x76C
.L801B1DE4:
    lui $v0, 0xEA0E
    ori $v0, $v0, 0xA0EB
    sll $a0, $a2, 12
    mult $a0, $v0
    ori $a1, $a1, 0x8441
    sll $v0, $a2, 2
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 4
    mfhi $v1
    addu $v0, $v0, $a2
    sll $v0, $v0, 3
    mult $v0, $a1
    lui $t2, 0xDD67
    ori $t2, $t2, 0xC8A7
    addu $v1, $v1, $a0
    sra $v1, $v1, 9
    sra $a0, $a0, 31
    subu $v1, $v1, $a0
    sll $a3, $v1, 1
    mfhi $a1
    addu $a3, $a3, $v1
    sll $a3, $a3, 12
    mult $a3, $t2
    sll $t0, $v1, 2
    mfhi $a2
    addu $t0, $t0, $v1
    sll $t0, $t0, 8
    mult $t0, $t2
    sll $t1, $v1, 3
    addu $t1, $t1, $v1
    sll $t1, $t1, 9
    lui $at, %hi(vortex_size)
    sw $v1, %lo(vortex_size)($at)
    addu $a1, $a1, $v0
    sra $a1, $a1, 10
    sra $v0, $v0, 31
    subu $a1, $a1, $v0
    mfhi $a0
    lui $at, %hi(vortex_reach)
    sw $a1, %lo(vortex_reach)($at)
    lui $a1, %hi(vortex_attacker)
    lw $a1, %lo(vortex_attacker)($a1)
    mult $t1, $t2
    addu $a2, $a2, $a3
    sra $a2, $a2, 13
    sra $a3, $a3, 31
    subu $a2, $a2, $a3
    lui $at, %hi(vortex_column_size)
    sw $a2, %lo(vortex_column_size)($at)
    addu $a0, $a0, $t0
    sra $a0, $a0, 13
    sra $t0, $t0, 31
    subu $a0, $a0, $t0
    lui $at, %hi(vortex_smallest_light)
    sw $a0, %lo(vortex_smallest_light)($at)
    mfhi $v0
    addu $v0, $v0, $t1
    sra $v0, $v0, 13
    sra $t1, $t1, 31
    subu $v0, $v0, $t1
    lui $at, %hi(vortex_largest_light)
    sw $v0, %lo(vortex_largest_light)($at)
    jal OpenHeartVortex
     addu $a0, $t3, $zero
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1EF4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1F04:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
