# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B3C08 RaisePhoenix
# WHAT IT DOES: Raises Phoenix for 45 frames.
# HOW: Its height goes from 1000 to 2500 above the ground of the scene. The scene's matrix then gives its place in the battle.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RaisePhoenix, "ax", @progbits
.globl RaisePhoenix
RaisePhoenix:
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
    bne $a0, $zero, .L801B3D1C
     addu $a1, $v0, $v1
    lh $a0, 0x2($a1)
    nop
    slti $v0, $a0, 0x2D
    beq $v0, $zero, .L801B3C9C
     lui $v0, 0xB60B
    ori $v0, $v0, 0x60B7
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $zero, $v1
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x3E8
    lui $at, %hi(D_801EC552)
    sh $v0, %lo(D_801EC552)($at)
    j .L801B3CA4
     nop
.L801B3C9C:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
.L801B3CA4:
    lui $s0, %hi(phoenix_scene_matrix)
    addiu $s0, $s0, %lo(phoenix_scene_matrix)
    lhu $v0, 0x2($a1)
    addu $a0, $s0, $zero
    addiu $v0, $v0, 0x1
    jal SetRotMatrix
     sh $v0, 0x2($a1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a1, %hi(phoenix_rise_work)
    lw $a1, %lo(phoenix_rise_work)($a1)
    lui $a0, %hi(phoenix_place)
    addiu $a0, $a0, %lo(phoenix_place)
    jal RotTrans
     addiu $a2, $a1, 0x10
    lui $v1, %hi(phoenix_rise_work)
    lw $v1, %lo(phoenix_rise_work)($v1)
    nop
    lhu $v0, 0x0($v1)
    nop
    lui $at, %hi(battle_creature_place)
    sh $v0, %lo(battle_creature_place)($at)
    lhu $v0, 0x4($v1)
    nop
    lui $at, %hi(D_8015411E)
    sh $v0, %lo(D_8015411E)($at)
    lhu $v0, 0x8($v1)
    nop
    lui $at, %hi(D_80154120)
    sh $v0, %lo(D_80154120)($at)
.L801B3D1C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_phoenix 801B3D30 DrawPhoenixShine
# WHAT IT DOES: Draws the shine behind Phoenix for 60 frames.
# HOW: The model faces the camera and lies 300 above Phoenix and 1000 farther from the camera. It grows from half its size to one and a half,
#      and goes to the far colour in the last ten frames.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawPhoenixShine, "ax", @progbits
.globl DrawPhoenixShine
DrawPhoenixShine:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x32
    beq $v0, $zero, .L801B3D80
     addiu $v1, $v1, -0x32
    lui $at, %hi(D_801EC826)
    sh $zero, %lo(D_801EC826)($at)
    j .L801B3DC4
     lui $v0, 0x8888
.L801B3D80:
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B3DB8
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EC826)
    sh $v0, %lo(D_801EC826)($at)
    j .L801B3DC4
     lui $v0, 0x8888
.L801B3DB8:
    addiu $v0, $zero, -0x1
    j .L801B3F68
     sh $v0, 0x0($s2)
.L801B3DC4:
    lh $v1, 0x2($s2)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $s0, %hi(phoenix_view_matrix)
    addiu $s0, $s0, %lo(phoenix_view_matrix)
    addu $a0, $s0, $zero
    lui $s1, %hi(phoenix_shine_matrix)
    addiu $s1, $s1, %lo(phoenix_shine_matrix)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_801EC834)
    sh $v0, %lo(D_801EC834)($at)
    jal SetRotMatrix
     sh $v0, 0x0($s1)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(phoenix_shine_work)
    lw $a0, %lo(phoenix_shine_work)($a0)
    lui $v0, %hi(phoenix_place)
    lhu $v0, %lo(phoenix_place)($v0)
    nop
    sh $v0, 0x0($a0)
    lui $v0, %hi(D_801EC552)
    lhu $v0, %lo(D_801EC552)($v0)
    addiu $a1, $a0, 0x8
    addiu $v0, $v0, -0x12C
    sh $v0, 0x2($a0)
    lui $v0, %hi(D_801EC554)
    lhu $v0, %lo(D_801EC554)($v0)
    addiu $a2, $a0, 0x28
    jal RotTrans
     sh $v0, 0x4($a0)
    lui $a1, %hi(phoenix_shine_work)
    lw $a1, %lo(phoenix_shine_work)($a1)
    nop
    addiu $a0, $a1, 0x8
    jal func_80039EC4
     addiu $a1, $a1, 0x18
    lui $a1, %hi(phoenix_shine_work)
    lw $a1, %lo(phoenix_shine_work)($a1)
    nop
    lw $v1, 0x18($a1)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lw $v1, 0x8($a1)
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_801EC840)
    sw $v0, %lo(D_801EC840)($at)
    lw $v1, 0x1C($a1)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lw $v1, 0xC($a1)
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_801EC844)
    sw $v0, %lo(D_801EC844)($at)
    lw $v1, 0x20($a1)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lw $v1, 0x10($a1)
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    lui $at, %hi(D_801EC848)
    sw $v0, %lo(D_801EC848)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(phoenix_shine_request)
    addiu $a0, $a0, %lo(phoenix_shine_request)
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
    bne $v1, $zero, .L801B3F68
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B3F68:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_phoenix 801B3F84 RunPhoenixBurst
# WHAT IT DOES: Draws the burst of lights for 30 frames.
# HOW: All lights grow to their size in five frames and get darker in the last five. Each one gets slower by a sixteenth in every frame.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunPhoenixBurst, "ax", @progbits
.globl RunPhoenixBurst
RunPhoenixBurst:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B3FF8
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801EC854)
    sw $v0, %lo(D_801EC854)($at)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B4080
     subu $s2, $v0, $v1
.L801B3FF8:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B401C
     lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801EC854)
    sw $v0, %lo(D_801EC854)($at)
    j .L801B4080
     ori $s2, $zero, 0x1000
.L801B401C:
    addiu $v1, $v1, -0x14
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B4038
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B41A0
     sh $v0, 0x0($s3)
.L801B4038:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $s2, $zero, 0x1000
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 7
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801EC856)
    sb $v0, %lo(D_801EC856)($at)
    lui $at, %hi(D_801EC855)
    sb $v0, %lo(D_801EC855)($at)
    lui $at, %hi(D_801EC854)
    sb $v0, %lo(D_801EC854)($at)
.L801B4080:
    addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L801B4088:
    lui $a0, %hi(phoenix_burst_lights)
    lw $a0, %lo(phoenix_burst_lights)($a0)
    nop
    addu $a0, $s0, $a0
    lw $v0, 0x10($a0)
    nop
    mult $s2, $v0
    addu $a2, $zero, $zero
    mflo $a1
    sll $a1, $a1, 4
    jal SetPhoenixSpriteMatrix
     sra $a1, $a1, 16
    lui $a0, %hi(phoenix_burst_request)
    addiu $a0, $a0, %lo(phoenix_burst_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B4170
     addiu $s1, $s1, 0x1
    lui $v1, %hi(phoenix_burst_lights)
    lw $v1, %lo(phoenix_burst_lights)($v1)
    nop
    addu $v1, $s0, $v1
    lhu $v0, 0x0($v1)
    lhu $a1, 0x8($v1)
    lhu $a0, 0x2($v1)
    lhu $a2, 0xA($v1)
    addu $v0, $v0, $a1
    sh $v0, 0x0($v1)
    lhu $v0, 0x4($v1)
    addu $a0, $a0, $a2
    sh $a0, 0x2($v1)
    lhu $a0, 0xC($v1)
    lh $a1, 0x8($v1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($v1)
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    lh $a0, 0xA($v1)
    sra $v0, $v0, 4
    sh $v0, 0x8($v1)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $a0, 0xC($v1)
    sra $v0, $v0, 4
    sh $v0, 0xA($v1)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sra $v0, $v0, 4
    sh $v0, 0xC($v1)
.L801B4170:
    slti $v0, $s1, 0x64
    bne $v0, $zero, .L801B4088
     addiu $s0, $s0, 0x14
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B41A0
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B41A0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
