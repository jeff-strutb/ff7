# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_titan 801B30F8 DrawTitanDustTask
# WHAT IT DOES: Draws one puff of dust.
# HOW: An animated sprite that stands still, drawn a little nearer than it is. The task ends with the sprite's last frame.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.DrawTitanDustTask, "ax", @progbits
.globl DrawTitanDustTask
DrawTitanDustTask:
    addiu $sp, $sp, -0x18
    addiu $a2, $zero, -0x80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D389C)
    addiu $v1, $v1, %lo(D_801D389C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B31A4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801C0A2C)
    lbu $v1, %lo(D_801C0A2C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B31A4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B31A4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_titan 801B31B8 RaiseTitanDust
# WHAT IT DOES: Raises five puffs of dust round the middle of the scene.
# HOW: Each lies on the ground in a random direction, 500 to 1999 from the middle, and has a random size.
# Entry: nothing. Exit: nothing.
.section .text.RaiseTitanDust, "ax", @progbits
.globl RaiseTitanDust
RaiseTitanDust:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x300
    sw $s6, 0x28($sp)
    lui $s6, 0x1F80
    ori $s6, $s6, 0x310
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x314
    sw $s0, 0x10($sp)
    lui $s0, %hi(titan_scene_matrix)
    addiu $s0, $s0, %lo(titan_scene_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x2C($sp)
    sw $s4, 0x20($sp)
    sw $s2, 0x18($sp)
    jal SetRotMatrix
     sw $s1, 0x14($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s4, $zero, $zero
    lui $at, %hi(D_1F800316)
    sh $zero, %lo(D_1F800316)($at)
.L801B3218:
    lui $a0, %hi(DrawTitanDustTask)
    addiu $a0, $a0, %lo(DrawTitanDustTask)
    jal StartEffectTask
     addiu $s4, $s4, 0x1
    sll $s2, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $s2, $v0
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    addu $s1, $v0, $zero
    mult $s1, $v1
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s1, $s1, $v0
    jal func_80042BE0
     addiu $s1, $s1, 0x1F4
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    mult $s1, $v0
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x0($s5)
    mult $s1, $v0
    addu $a0, $s5, $zero
    addu $a1, $s3, $zero
    addu $a2, $s6, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal RotTrans
     sh $v0, 0x4($s5)
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x4($s2)
    lhu $v0, 0x4($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    jal func_80042BE0
     sh $v0, 0x8($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 13
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3000
    sh $v0, 0x14($s2)
    slti $v0, $s4, 0x5
    bne $v0, $zero, .L801B3218
     nop
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_titan 801B37B0 DrawTitanSmokeTask
# WHAT IT DOES: Draws one puff of the smoke that the falling slab blows out.
# HOW: An animated sprite that stands along its own direction and is tilted out of the ground, but always shows its face to the camera. The task
#      ends with the sprite's last frame.
# Entry: nothing; the running task holds the place, the direction, the size and the tilt. Exit: the packet pointer moves on.
.section .text.DrawTitanSmokeTask, "ax", @progbits
.globl DrawTitanSmokeTask
DrawTitanSmokeTask:
    addiu $sp, $sp, -0x18
    lui $a1, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s0, 0xC
    lui $a0, %hi(titan_smoke_tilt)
    addiu $a0, $a0, %lo(titan_smoke_tilt)
    lui $a1, 0x1F80
    lhu $v0, 0x16($s0)
    ori $a1, $a1, 0x20
    jal RotMatrixYXZ
     sh $v0, 0x0($a0)
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    jal MulMatrix
     ori $a1, $a1, 0x20
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lh $v0, 0x6($s0)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
    jal CompMatrix
     lui $a2, 0x1F80
    jal OrthonormalizeFromSecondColumn
     lui $a0, 0x1F80
    lui $a0, 0x1F80
    lui $a1, 0x1F80
    lh $v0, 0x14($s0)
    nop
    lui $at, %hi(D_1F800048)
    sw $v0, %lo(D_1F800048)($at)
    lui $at, %hi(D_1F800044)
    sw $v0, %lo(D_1F800044)($at)
    lui $at, %hi(D_1F800040)
    sw $v0, %lo(D_1F800040)($at)
    jal ScaleMatrix
     ori $a1, $a1, 0x40
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    lui $v1, %hi(D_801D38E8)
    addiu $v1, $v1, %lo(D_801D38E8)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3908
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801C0AF4)
    lbu $v1, %lo(D_801C0AF4)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3908
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B3908:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_titan 801B391C BlowTitanSmokeTask
# WHAT IT DOES: Blows smoke out from under the slab when it has fallen.
# HOW: Ten puffs in each of six frames. Each begins near a random corner of the pit, moved by up to 300 along x and z, and points away from the
#      pit's middle. Its size and its tilt are random.
# Entry: nothing; the running task holds the slab's place and counts the frames. Exit: nothing.
.section .text.BlowTitanSmokeTask, "ax", @progbits
.globl BlowTitanSmokeTask
BlowTitanSmokeTask:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3BF8
     addu $s5, $v0, $v1
    lui $s3, 0x1F80
    ori $s3, $s3, 0x20
    lui $s2, 0x1F80
    lui $v0, %hi(titan_pit_mesh)
    lw $v0, %lo(titan_pit_mesh)($v0)
    lui $fp, %hi(titan_pit_corners)
    addiu $fp, $fp, %lo(titan_pit_corners)
    bgez $v0, .L801B3994
     ori $s2, $s2, 0x30
    addiu $v0, $v0, 0x7
.L801B3994:
    lui $a0, %hi(titan_pit_angles)
    addiu $a0, $a0, %lo(titan_pit_angles)
    lui $a1, 0x1F80
    jal RotMatrixYXZ
     sra $s7, $v0, 3
    lui $a0, %hi(titan_scene_matrix)
    addiu $a0, $a0, %lo(titan_scene_matrix)
    lui $a1, 0x1F80
    lui $a2, 0x1F80
    lh $v0, 0x4($s5)
    addu $s4, $zero, $zero
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    lh $v0, 0x6($s5)
    lui $s6, 0x1B4E
    lui $at, %hi(D_1F800018)
    sw $v0, %lo(D_1F800018)($at)
    lh $v0, 0x8($s5)
    nop
    lui $at, %hi(D_1F80001C)
    sw $v0, %lo(D_1F80001C)($at)
    jal CompMatrix
     ori $s6, $s6, 0x81B5
    lui $a1, %hi(titan_pit_scale)
    addiu $a1, $a1, %lo(titan_pit_scale)
    jal ScaleMatrix
     lui $a0, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
.L801B3A10:
    lui $a0, %hi(DrawTitanSmokeTask)
    addiu $a0, $a0, %lo(DrawTitanSmokeTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    div $zero, $v0, $s7
    bne $s7, $zero, .L801B3A44
     nop
    break 7
.L801B3A44:
    addiu $at, $zero, -0x1
    bne $s7, $at, .L801B3A5C
     lui $at, 0x8000
    bne $v0, $at, .L801B3A5C
     nop
    break 6
.L801B3A5C:
    mfhi $s0
    nop
    sll $s0, $s0, 3
    jal func_80042BE0
     addu $s0, $fp, $s0
    mult $v0, $s6
    lhu $a1, 0x0($s0)
    sra $a0, $v0, 31
    sh $zero, 0x2($s2)
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x12C
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x0($s2)
    mult $v0, $s6
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x12C
    lhu $v1, 0x4($s0)
    lui $a0, %hi(D_801D35B6)
    lh $a0, %lo(D_801D35B6)($a0)
    addu $v1, $v1, $v0
    bne $a0, $zero, .L801B3B14
     sh $v1, 0x4($s2)
    lhu $v0, 0x0($s2)
    sh $zero, 0xE($s1)
    sh $v0, 0xC($s1)
    lhu $v0, 0x4($s2)
    j .L801B3B28
     subu $v0, $zero, $v0
.L801B3B14:
    lhu $v0, 0x0($s2)
    sh $zero, 0xE($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xC($s1)
    lhu $v0, 0x4($s2)
.L801B3B28:
    nop
    sh $v0, 0x10($s1)
    addu $a0, $s2, $zero
    addu $a1, $s3, $zero
    jal RotTrans
     addiu $a2, $sp, 0x10
    lhu $v0, 0x0($s3)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x4($s3)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s3)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 12
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 11
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2800
    jal func_80042BE0
     sh $v0, 0x14($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3BAC
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0x1FF
.L801B3BAC:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x200
    subu $v0, $zero, $v0
    sh $v0, 0x16($s1)
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L801B3A10
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B3BF8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B3BF8:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_titan 801B3C2C DrawTitanClodTask
# WHAT IT DOES: Draws and moves one clod of earth that falls off the slab.
# HOW: It falls 20 faster in each frame, turns, and bounces off the ground with a quarter of its speed. Solid for ten frames, then half clear and
#      faded more and more for five.
# Entry: nothing; the running task is the clod. Exit: the packet pointer moves on.
.section .text.DrawTitanClodTask, "ax", @progbits
.globl DrawTitanClodTask
DrawTitanClodTask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x8
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $a2, %hi(D_1F800000)
    bne $v0, $zero, .L801B3CF8
     sw $ra, 0x1C($sp)
    lbu $v0, 0x18($s0)
    lbu $v1, 0x1C($s0)
    lbu $a0, 0x1D($s0)
    lbu $a1, 0x1E($s0)
    addu $v0, $v0, $v1
    sb $v0, 0x18($s0)
    lbu $v0, 0x19($s0)
    lbu $v1, 0x1A($s0)
    addu $v0, $v0, $a0
    sb $v0, 0x19($s0)
    lhu $v0, 0x4($s0)
    addu $v1, $v1, $a1
    sb $v1, 0x1A($s0)
    lhu $v1, 0xC($s0)
    lhu $a1, 0x6($s0)
    lhu $a0, 0xE($s0)
    addu $v0, $v0, $v1
    addu $v1, $a1, $a0
    sh $v0, 0x4($s0)
    sll $v0, $v1, 16
    blez $v0, .L801B3CE8
     sh $v1, 0x6($s0)
    lh $v0, 0xE($s0)
    subu $v1, $zero, $v1
    sh $v1, 0x6($s0)
    subu $v0, $zero, $v0
    sra $v0, $v0, 2
    sh $v0, 0xE($s0)
.L801B3CE8:
    lhu $v0, 0xE($s0)
    nop
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s0)
.L801B3CF8:
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B3D24
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801D3910)
    sw $v0, %lo(D_801D3910)($at)
    lui $at, %hi(D_801D3916)
    sh $zero, %lo(D_801D3916)($at)
    j .L801B3D7C
     nop
.L801B3D24:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B3D70
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 11
    mult $v1, $v0
    ori $v0, $zero, 0x88
    sra $v1, $v1, 31
    lui $at, %hi(D_801D3910)
    sw $v0, %lo(D_801D3910)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_801D3916)
    sh $v0, %lo(D_801D3916)($at)
    j .L801B3D7C
     nop
.L801B3D70:
    addiu $v0, $zero, -0x1
    j .L801B3E64
     sh $v0, 0x0($s0)
.L801B3D7C:
    lbu $v0, 0x18($s0)
    nop
    sll $v0, $v0, 4
    sh $v0, %lo(D_1F800000)($a2)
    lbu $v0, 0x19($s0)
    addu $a0, $a2, $zero
    sll $v0, $v0, 4
    sh $v0, 0x2($a0)
    lbu $v0, 0x1A($s0)
    addu $a1, $s1, $zero
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    addu $a0, $s1, $zero
    lh $v0, 0x14($s0)
    addu $a1, $s2, $zero
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x14($s1)
    lh $v0, 0x6($s0)
    addu $a1, $s1, $zero
    sw $v0, 0x18($s1)
    lh $v0, 0x8($s0)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, 0x1C($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(titan_clod_request)
    addiu $a0, $a0, %lo(titan_clod_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3E64
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3E64:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_titan 801B40A0 RaiseTitanSlabDustTask
# WHAT IT DOES: Raises thirty puffs of dust round the slab as it comes loose.
# HOW: Each begins at a random corner of the pit and has a random size.
# Entry: nothing; the running task holds the slab's place. It ends at once. Exit: nothing.
.section .text.RaiseTitanSlabDustTask, "ax", @progbits
.globl RaiseTitanSlabDustTask
RaiseTitanSlabDustTask:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x20
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x30
    lui $t0, %hi(titan_pit_mesh)
    addiu $t0, $t0, %lo(titan_pit_mesh)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lw $a3, 0x0($t0)
    sll $v0, $v0, 5
    bgez $a3, .L801B4100
     addu $s4, $v0, $v1
    addiu $a3, $a3, 0x7
.L801B4100:
    lui $a0, %hi(titan_scene_matrix)
    addiu $a0, $a0, %lo(titan_scene_matrix)
    lui $v0, %hi(D_801D3930)
    addiu $v0, $v0, %lo(D_801D3930)
    addiu $a1, $v0, -0x14
    lui $a2, 0x1F80
    lh $v1, 0x4($s4)
    addu $s2, $zero, $zero
    sw $v1, 0x0($v0)
    lh $v0, 0x6($s4)
    sra $s3, $a3, 3
    lui $at, %hi(D_801D3934)
    sw $v0, %lo(D_801D3934)($at)
    lh $v0, 0x8($s4)
    nop
    lui $at, %hi(D_801D3938)
    sw $v0, %lo(D_801D3938)($at)
    jal CompMatrix
     addiu $s6, $t0, 0x4
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
.L801B415C:
    lui $a0, %hi(DrawTitanDustTask)
    addiu $a0, $a0, %lo(DrawTitanDustTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s0, $v0, $v1
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B4190
     nop
    break 7
.L801B4190:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B41A8
     lui $at, 0x8000
    bne $v0, $at, .L801B41A8
     nop
    break 6
.L801B41A8:
    mfhi $a0
    addu $a1, $s1, $zero
    addu $a2, $s5, $zero
    sll $a0, $a0, 3
    jal RotTrans
     addu $a0, $s6, $a0
    lhu $v0, 0x0($s1)
    nop
    sh $v0, 0x4($s0)
    lhu $v0, 0x4($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B41F4
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0xFFF
.L801B41F4:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2000
    sh $v0, 0x14($s0)
    slti $v0, $s2, 0x1E
    bne $v0, $zero, .L801B415C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
