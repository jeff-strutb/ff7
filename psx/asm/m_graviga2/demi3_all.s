# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_graviga2 801B09D0 DrawDemi3AllTunnel
# WHAT IT DOES: Draws the tunnel behind the ball.
# HOW: A model that points from the camera to the ball's place and is made five and a half times as large. It turns by 24 in every frame. It comes
#      out of the far colour in 15 frames, stands for 30 and goes back in 10. The loop draws it once; it could draw several one behind the other.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawDemi3AllTunnel, "ax", @progbits
.globl DrawDemi3AllTunnel
DrawDemi3AllTunnel:
    addiu $sp, $sp, -0x30
    sw $s0, 0x10($sp)
    lui $s0, 0x1F80
    ori $s0, $s0, 0x8
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x28
    sw $s1, 0x14($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x48
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B0A64
     lui $s2, %hi(D_1F800004)
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    j .L801B0AB8
     addiu $v0, $v0, 0x1000
.L801B0A64:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B0A84
     addiu $v1, $v1, -0x1E
    lui $at, %hi(D_801D3C06)
    sh $zero, %lo(D_801D3C06)($at)
    j .L801B0AC0
     nop
.L801B0A84:
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0A9C
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B0C50
     sh $v0, 0x0($s4)
.L801B0A9C:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
.L801B0AB8:
    lui $at, %hi(D_801D3C06)
    sh $v0, %lo(D_801D3C06)($at)
.L801B0AC0:
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $s4, 0x4
    jal ApplyMatrixSV
     addu $a2, $s2, $zero
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    lhu $v0, %lo(D_1F800000)($s2)
    lui $v1, %hi(D_800FA650)
    lhu $v1, %lo(D_800FA650)($v1)
    addu $s3, $zero, $zero
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s2)
    lhu $v0, %lo(D_1F800002)($s2)
    lui $a2, %hi(D_800FA654)
    lhu $a2, %lo(D_800FA654)($a2)
    lhu $v1, %lo(D_1F800004)($s2)
    lui $a3, %hi(D_800FA658)
    lhu $a3, %lo(D_800FA658)($a3)
    addu $v0, $v0, $a2
    addu $v1, $v1, $a3
    sh $v0, %lo(D_1F800002)($s2)
    jal BuildDirectionMatrix
     sh $v1, %lo(D_1F800004)($s2)
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x5800
    sw $v0, 0x8($s1)
    sw $v0, 0x4($s1)
    jal ScaleMatrix
     sw $v0, 0x0($s1)
    lui $a2, %hi(D_801D3C10)
    addiu $a2, $a2, %lo(D_801D3C10)
    addiu $a0, $a2, -0x4
    lh $v1, 0x2($s4)
    addu $a1, $s5, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal RotMatrixYXZ
     sh $v0, 0x0($a2)
    addu $a0, $s0, $zero
    addu $a1, $s5, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    lhu $v1, %lo(D_1F800002)($s2)
    lh $v0, %lo(D_1F800000)($s2)
    sll $v1, $v1, 16
    sw $v0, 0x14($s0)
    lhu $v0, %lo(D_1F800004)($s2)
    sra $v1, $v1, 16
    sw $v1, 0x18($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal SetRotMatrix
     sw $v0, 0x1C($s0)
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    addiu $v0, $zero, -0x3E8
    sh $zero, 0x0($a0)
    sh $zero, 0x2($a0)
    jal ApplyRotMatrix
     sh $v0, 0x4($a0)
.L801B0BC0:
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(demi_3_all_tunnel_request)
    addiu $a0, $a0, %lo(demi_3_all_tunnel_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_all_packet_pointer)
    lw $a3, %lo(demi_3_all_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lw $v1, 0x14($s0)
    lw $a0, 0x0($s1)
    addiu $s3, $s3, 0x1
    lui $at, %hi(demi_3_all_packet_pointer)
    sw $v0, %lo(demi_3_all_packet_pointer)($at)
    lw $v0, 0x18($s0)
    addu $v1, $v1, $a0
    sw $v1, 0x14($s0)
    lw $a0, 0x4($s1)
    lw $v1, 0x1C($s0)
    lw $a1, 0x8($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x18($s0)
    blez $s3, .L801B0BC0
     sw $v1, 0x1C($s0)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0C50
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0C50:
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

# @routine m_graviga2 801B0C78 DrawDemi3AllLight
# WHAT IT DOES: Draws one light.
# HOW: A part of a texture in the colour that is wanted.
# Entry: its place, its colour, how much nearer to the camera it is drawn. Exit: the packet pointer moves on.
.section .text.DrawDemi3AllLight, "ax", @progbits
.globl DrawDemi3AllLight
DrawDemi3AllLight:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x14($sp)
    jal PlaceScaledBillboard
     ori $a1, $zero, 0x900
    lui $v0, %hi(D_801D3C1C)
    addiu $v0, $v0, %lo(D_801D3C1C)
    lbu $v1, 0x0($s0)
    addiu $a0, $v0, -0x8
    sb $v1, 0x0($v0)
    lbu $v0, 0x1($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_all_packet_pointer)
    lw $a3, %lo(demi_3_all_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D3C1D)
    sb $v0, %lo(D_801D3C1D)($at)
    lbu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801D3C1E)
    sb $v0, %lo(D_801D3C1E)($at)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(demi_3_all_packet_pointer)
    sw $v0, %lo(demi_3_all_packet_pointer)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_graviga2 801B0CF8 DrawDemi3AllGatherLight
# WHAT IT DOES: Moves and draws one light that flies to the middle.
# HOW: It comes up in 5 frames and is there after 10.
# Entry: nothing; the running task has the place and the step. Exit: the packet pointer moves on.
.section .text.DrawDemi3AllGatherLight, "ax", @progbits
.globl DrawDemi3AllGatherLight
DrawDemi3AllGatherLight:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sll $v0, $v0, 5
    addu $a2, $v0, $v1
    lh $v1, 0x2($a2)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0D4C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B0D5C
     subu $v0, $v0, $v1
.L801B0D4C:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0D6C
     ori $v0, $zero, 0x80
.L801B0D5C:
    sb $v0, 0x12($sp)
    sb $v0, 0x11($sp)
    j .L801B0D78
     sb $v0, 0x10($sp)
.L801B0D6C:
    addiu $v0, $zero, -0x1
    j .L801B0DD8
     sh $v0, 0x0($a2)
.L801B0D78:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0DCC
     addiu $a0, $a2, 0x4
    lhu $v0, 0x2($a2)
    lhu $v1, 0x4($a2)
    lhu $a0, 0xC($a2)
    lhu $a1, 0x10($a2)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($a2)
    lhu $v0, 0x6($a2)
    lhu $a0, 0xE($a2)
    sh $v1, 0x4($a2)
    lhu $v1, 0x8($a2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($a2)
    sh $v1, 0x8($a2)
    addiu $a0, $a2, 0x4
.L801B0DCC:
    addiu $a1, $sp, 0x10
    jal DrawDemi3AllLight
     addiu $a2, $zero, -0xE
.L801B0DD8:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_graviga2 801B0DE8 DrawDemi3AllBurstLight
# WHAT IT DOES: Moves and draws one light that flies off a ring.
# HOW: It stays bright for 10 frames and goes in 5.
# Entry: nothing; the running task has the place and the step. Exit: the packet pointer moves on.
.section .text.DrawDemi3AllBurstLight, "ax", @progbits
.globl DrawDemi3AllBurstLight
DrawDemi3AllBurstLight:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sll $v0, $v0, 5
    addu $a2, $v0, $v1
    lh $v1, 0x2($a2)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0E50
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0E60
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B0E50:
    sb $v0, 0x12($sp)
    sb $v0, 0x11($sp)
    j .L801B0E6C
     sb $v0, 0x10($sp)
.L801B0E60:
    addiu $v0, $zero, -0x1
    j .L801B0ECC
     sh $v0, 0x0($a2)
.L801B0E6C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0EC0
     addiu $a0, $a2, 0x4
    lhu $v0, 0x2($a2)
    lhu $v1, 0x4($a2)
    lhu $a0, 0xC($a2)
    lhu $a1, 0x10($a2)
    addiu $v0, $v0, 0x1
    addu $v1, $v1, $a0
    sh $v0, 0x2($a2)
    lhu $v0, 0x6($a2)
    lhu $a0, 0xE($a2)
    sh $v1, 0x4($a2)
    lhu $v1, 0x8($a2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($a2)
    sh $v1, 0x8($a2)
    addiu $a0, $a2, 0x4
.L801B0EC0:
    addiu $a1, $sp, 0x10
    jal DrawDemi3AllLight
     addiu $a2, $zero, -0xE
.L801B0ECC:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_graviga2 801B0EDC DrawDemi3AllRing
# WHAT IT DOES: Draws a ring of twelve lights round the ball and breaks it up at the end.
# HOW: It grows to its size in 5 frames and stands for 20, turning about all three axes. Then a task of its own sends each light off outwards at a
#      chance speed.
# Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
.section .text.DrawDemi3AllRing, "ax", @progbits
.globl DrawDemi3AllRing
DrawDemi3AllRing:
    addiu $sp, $sp, -0x30
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0F48
     lui $s2, %hi(D_1F800004)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    j .L801B10E4
     sll $s1, $v0, 3
.L801B0F48:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B10E4
     ori $s1, $zero, 0x3E8
    addiu $a0, $s3, 0xC
    lui $a1, 0x1F80
    jal RotMatrixYXZ
     ori $a1, $a1, 0x8
    addu $s4, $zero, $zero
.L801B0F6C:
    lui $a0, %hi(DrawDemi3AllBurstLight)
    addiu $a0, $a0, %lo(DrawDemi3AllBurstLight)
    jal StartEffectTask
     nop
    lui $a0, 0x2AAA
    ori $a0, $a0, 0xAAAB
    sll $v1, $s4, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    mfhi $s0
    sra $s0, $s0, 1
    subu $s0, $s0, $v1
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, %lo(D_1F800000)($s2)
    jal rcos
     sh $zero, %lo(D_1F800002)($s2)
    addu $a0, $s5, $zero
    addu $a1, $s2, $zero
    addu $a2, $s2, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    jal ApplyMatrixSV
     sh $v1, %lo(D_1F800004)($s2)
    lhu $v0, %lo(D_1F800000)($s2)
    lhu $v1, 0x4($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, %lo(D_1F800002)($s2)
    lhu $v1, 0x6($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, %lo(D_1F800004)($s2)
    lhu $v1, 0x8($s3)
    nop
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 10
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 8
    subu $v0, $v0, $a0
    lh $v1, %lo(D_1F800000)($s2)
    addiu $v0, $v0, 0x500
    mult $v1, $v0
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xC($s1)
    lhu $v1, %lo(D_1F800002)($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v1, $v0
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($s1)
    lhu $v1, %lo(D_1F800004)($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v1, $v0
    addiu $s4, $s4, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x10($s1)
    slti $v0, $s4, 0xC
    bne $v0, $zero, .L801B0F6C
     addiu $v0, $zero, -0x1
    j .L801B11F8
     sh $v0, 0x0($s3)
.L801B10E4:
    addiu $a0, $s3, 0xC
    jal RotMatrixYXZ
     addu $a1, $s5, $zero
    addu $s4, $zero, $zero
    lui $v1, 0x2AAA
.L801B10F8:
    ori $v1, $v1, 0xAAAB
    sll $v0, $s4, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $s0
    sra $s0, $s0, 1
    subu $s0, $s0, $v0
    jal rsin
     addu $a0, $s0, $zero
    mult $s1, $v0
    addu $a0, $s0, $zero
    sh $zero, %lo(D_1F800002)($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, %lo(D_1F800000)($s2)
    mult $s1, $v0
    addiu $s4, $s4, 0x1
    addu $a0, $s5, $zero
    addu $a1, $s2, $zero
    addu $a2, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal ApplyMatrixSV
     sh $v0, %lo(D_1F800004)($s2)
    addu $a0, $s2, $zero
    lhu $v0, %lo(D_1F800000)($s2)
    lhu $v1, 0x4($s3)
    lui $a1, %hi(demi_3_all_ring_colour)
    addiu $a1, $a1, %lo(demi_3_all_ring_colour)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800000)($s2)
    lhu $v0, %lo(D_1F800002)($s2)
    lhu $v1, 0x6($s3)
    lui $a2, %hi(demi_3_all_ball_nearness)
    lw $a2, %lo(demi_3_all_ball_nearness)($a2)
    addu $v0, $v0, $v1
    sh $v0, %lo(D_1F800002)($s2)
    lhu $v0, %lo(D_1F800004)($s2)
    lhu $v1, 0x8($s3)
    addiu $a2, $a2, -0xE
    addu $v0, $v0, $v1
    jal DrawDemi3AllLight
     sh $v0, %lo(D_1F800004)($s2)
    slti $v0, $s4, 0xC
    bne $v0, $zero, .L801B10F8
     lui $v1, 0x2AAA
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B11F8
     nop
    lhu $v0, 0x2($s3)
    lhu $v1, 0xC($s3)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    lhu $v0, 0xE($s3)
    addiu $v1, $v1, 0x8
    sh $v1, 0xC($s3)
    lhu $v1, 0x10($s3)
    addiu $v0, $v0, 0x80
    addiu $v1, $v1, 0x20
    sh $v0, 0xE($s3)
    sh $v1, 0x10($s3)
.L801B11F8:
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

# @routine m_graviga2 801B1220 StartDemi3AllLights
# WHAT IT DOES: Starts the lights that gather, and later the rings.
# HOW: In the first 15 frames two lights a frame set off from a chance place 3000 to 5999 away. Ten frames later three rings start,
#      each turned in another way, and the task ends.
# Entry: nothing. Exit: nothing.
.section .text.StartDemi3AllLights, "ax", @progbits
.globl StartDemi3AllLights
StartDemi3AllLights:
    addiu $sp, $sp, -0x38
    sw $s4, 0x20($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x8
    sw $s5, 0x24($sp)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    sw $s7, 0x2C($sp)
    sw $s2, 0x18($sp)
    sll $v0, $v0, 5
    addu $s7, $v0, $a0
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s2, %hi(D_1F800004)
    sw $ra, 0x30($sp)
    sw $s6, 0x28($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B14F0
     sw $s0, 0x10($sp)
    lh $v1, 0x2($s7)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B1438
     addu $s1, $zero, $zero
    lui $s3, 0x6666
    ori $s3, $s3, 0x6667
    lui $s6, %hi(demi_3_all_center)
    addiu $s6, $s6, %lo(demi_3_all_center)
.L801B12A4:
    lui $a0, %hi(DrawDemi3AllGatherLight)
    addiu $a0, $a0, %lo(DrawDemi3AllGatherLight)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, %lo(D_1F800002)($s2)
    sh $zero, %lo(D_1F800004)($s2)
    sh $zero, 0x0($s4)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xBB8
    jal func_80042DA8
     sh $v0, %lo(D_1F800000)($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042DA8
     sh $v0, 0x2($s4)
    mult $v0, $s3
    addu $a0, $s4, $zero
    addu $a1, $s5, $zero
    sra $v1, $v0, 31
    mfhi $a2
    sra $a2, $a2, 10
    subu $a2, $a2, $v1
    sll $v1, $a2, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x100
    jal RotMatrixYXZ
     sh $v0, 0x4($s4)
    addu $a0, $s5, $zero
    addu $a1, $s2, $zero
    jal ApplyMatrixSV
     addu $a2, $s2, $zero
    lhu $v0, 0x0($s6)
    lhu $v1, %lo(D_1F800000)($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s6)
    lhu $v1, %lo(D_1F800002)($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($s6)
    lhu $v1, %lo(D_1F800004)($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lh $v1, %lo(D_1F800000)($s2)
    nop
    subu $v1, $zero, $v1
    mult $v1, $s3
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lhu $v0, %lo(D_1F800002)($s2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $zero, $v0
    mult $v0, $s3
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sh $v1, 0xE($s0)
    lhu $v0, %lo(D_1F800004)($s2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v0, $zero, $v0
    mult $v0, $s3
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801B12A4
     sh $v1, 0x10($s0)
    j .L801B14E0
     nop
.L801B1438:
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B14E0
     nop
    addu $s1, $zero, $zero
    addu $s3, $a0, $zero
    lui $s2, 0x5555
    ori $s2, $s2, 0x5556
.L801B1458:
    lui $a0, %hi(DrawDemi3AllRing)
    addiu $a0, $a0, %lo(DrawDemi3AllRing)
    jal StartEffectTask
     nop
    sll $v1, $s1, 9
    mult $v1, $s2
    mfhi $a1
    sll $a0, $s1, 11
    mult $a0, $s2
    sll $v0, $v0, 5
    addu $s0, $v0, $s3
    lui $t0, %hi(demi_3_all_center)
    addiu $t0, $t0, %lo(demi_3_all_center)
    lwl $v0, 0x3($t0)
    lwr $v0, 0x0($t0)
    lwl $a2, 0x7($t0)
    lwr $a2, 0x4($t0)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $a2, 0xB($s0)
    swr $a2, 0x8($s0)
    addiu $s1, $s1, 0x1
    sra $v1, $v1, 31
    sh $zero, 0xE($s0)
    subu $a1, $a1, $v1
    sra $a0, $a0, 31
    sh $a1, 0xC($s0)
    mfhi $v0
    subu $v0, $v0, $a0
    sh $v0, 0x10($s0)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B1458
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
.L801B14E0:
    lhu $v0, 0x2($s7)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
.L801B14F0:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_graviga2 801B1520 DrawDemi3AllBall
# WHAT IT DOES: Draws the ball.
# HOW: It grows to three times its size in 15 frames, stands for 35 and closes in 15. Two pictures of a moving sprite lie over each other, each
#      stretched in its own way and five pictures apart, one depth in front of the half clear mesh of the ball. The rings' lights are brought
#      as far forward as the ball is.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawDemi3AllBall, "ax", @progbits
.globl DrawDemi3AllBall
DrawDemi3AllBall:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $a0, 0x2($s4)
    nop
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B159C
     lui $s5, %hi(D_1F80001C)
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    j .L801B15FC
     subu $v0, $v0, $v1
.L801B159C:
    addiu $a0, $a0, -0xF
    slti $v0, $a0, 0x23
    bne $v0, $zero, .L801B15FC
     ori $v0, $zero, 0x3000
    addiu $a0, $a0, -0x23
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B15F0
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    j .L801B15FC
     addiu $v0, $v0, 0x3000
.L801B15F0:
    addiu $v0, $zero, -0x1
    j .L801B1814
     sh $v0, 0x0($s4)
.L801B15FC:
    addiu $a0, $s4, 0x4
    sll $a1, $v0, 16
    sll $a2, $v0, 5
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $zero, $a2
    sra $a2, $a2, 12
    lui $at, %hi(demi_3_all_ball_nearness)
    sw $a2, %lo(demi_3_all_ball_nearness)($at)
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    addu $s1, $v0, $zero
    lw $v0, 0x0($s1)
    lw $v1, 0x4($s1)
    lw $a0, 0x8($s1)
    lw $a1, 0xC($s1)
    sw $v0, %lo(D_1F800000)($s5)
    sw $v1, %lo(D_1F800004)($s5)
    sw $a0, %lo(D_1F800008)($s5)
    sw $a1, %lo(D_1F80000C)($s5)
    lw $v0, 0x10($s1)
    lw $v1, 0x14($s1)
    lw $a0, 0x18($s1)
    lw $a1, 0x1C($s1)
    sw $v0, %lo(D_1F800010)($s5)
    sw $v1, %lo(D_1F800014)($s5)
    sw $a0, %lo(D_1F800018)($s5)
    sw $a1, %lo(D_1F80001C)($s5)
    lui $a1, %hi(demi_3_all_swirl_scale_1)
    addiu $a1, $a1, %lo(demi_3_all_swirl_scale_1)
    jal ScaleMatrix
     addu $a0, $s5, $zero
    jal SetRotMatrix
     addu $a0, $s5, $zero
    lui $s3, %hi(demi_3_all_swirl_frames)
    addiu $s3, $s3, %lo(demi_3_all_swirl_frames)
    lh $v0, 0x2($s4)
    lw $v1, 0x0($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B16B0
     nop
    break 7
.L801B16B0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B16C8
     lui $at, 0x8000
    bne $v0, $at, .L801B16C8
     nop
    break 6
.L801B16C8:
    mfhi $v1
    lui $s0, %hi(D_801D3C40)
    addiu $s0, $s0, %lo(D_801D3C40)
    addiu $s2, $s0, -0x8
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_all_packet_pointer)
    lw $a3, %lo(demi_3_all_packet_pointer)($a3)
    addiu $a1, $a1, 0x6C
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($s0)
    lui $at, %hi(demi_3_all_packet_pointer)
    sw $v0, %lo(demi_3_all_packet_pointer)($at)
    lw $v0, 0x0($s1)
    lw $v1, 0x4($s1)
    lw $a0, 0x8($s1)
    lw $a1, 0xC($s1)
    sw $v0, %lo(D_1F800000)($s5)
    sw $v1, %lo(D_1F800004)($s5)
    sw $a0, %lo(D_1F800008)($s5)
    sw $a1, %lo(D_1F80000C)($s5)
    lw $v0, 0x10($s1)
    lw $v1, 0x14($s1)
    lw $a0, 0x18($s1)
    lw $a1, 0x1C($s1)
    sw $v0, %lo(D_1F800010)($s5)
    sw $v1, %lo(D_1F800014)($s5)
    sw $a0, %lo(D_1F800018)($s5)
    sw $a1, %lo(D_1F80001C)($s5)
    lui $a1, %hi(demi_3_all_swirl_scale_2)
    addiu $a1, $a1, %lo(demi_3_all_swirl_scale_2)
    jal ScaleMatrix
     addu $a0, $s5, $zero
    jal SetRotMatrix
     addu $a0, $s5, $zero
    lh $v0, 0x2($s4)
    lw $v1, 0x0($s3)
    addiu $v0, $v0, 0x5
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1778
     nop
    break 7
.L801B1778:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1790
     lui $at, 0x8000
    bne $v0, $at, .L801B1790
     nop
    break 6
.L801B1790:
    mfhi $v1
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_all_packet_pointer)
    lw $a3, %lo(demi_3_all_packet_pointer)($a3)
    addiu $a1, $a1, 0x6C
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($s0)
    lui $at, %hi(demi_3_all_packet_pointer)
    sw $v0, %lo(demi_3_all_packet_pointer)($at)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(demi_3_all_ball_request)
    addiu $a0, $a0, %lo(demi_3_all_ball_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_all_packet_pointer)
    lw $a3, %lo(demi_3_all_packet_pointer)($a3)
    jal DrawDemi3AllModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(demi_3_all_packet_pointer)
    sw $v0, %lo(demi_3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B1814
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B1814:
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

# @routine m_graviga2 801B183C DrawDemi3AllWave
# WHAT IT DOES: Draws one of the waves that go out when the ball closes.
# HOW: A half clear mesh that grows by the same step in every frame. After its first frame it goes to black in 15.
# Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
.section .text.DrawDemi3AllWave, "ax", @progbits
.globl DrawDemi3AllWave
DrawDemi3AllWave:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    bgtz $v1, .L801B1890
     lui $s1, %hi(D_1F80001C)
    lui $at, %hi(D_801D3C6E)
    sh $zero, %lo(D_801D3C6E)($at)
    j .L801B18DC
     addiu $a0, $s0, 0xC
.L801B1890:
    addiu $v1, $v1, -0x1
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B18D0
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D3C6E)
    sh $v0, %lo(D_801D3C6E)($at)
    j .L801B18DC
     addiu $a0, $s0, 0xC
.L801B18D0:
    addiu $v0, $zero, -0x1
    j .L801B19A4
     sh $v0, 0x0($s0)
.L801B18DC:
    lh $v1, 0x2($s0)
    addu $a1, $s1, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    sw $v0, 0x8($s2)
    sw $v0, 0x4($s2)
    jal RotMatrixYXZ
     sw $v0, 0x0($s2)
    addu $a0, $s1, $zero
    jal ScaleMatrix
     addu $a1, $s2, $zero
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0x6($s0)
    addu $a1, $s1, $zero
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0x8($s0)
    addu $a2, $s1, $zero
    jal CompMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(demi_3_all_wave_request)
    addiu $a0, $a0, %lo(demi_3_all_wave_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(demi_3_all_packet_pointer)
    lw $a3, %lo(demi_3_all_packet_pointer)($a3)
    jal DrawDemi3AllModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(demi_3_all_packet_pointer)
    sw $v0, %lo(demi_3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B19A4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B19A4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_graviga2 801B19C0 StartDemi3AllWaves
# WHAT IT DOES: Starts the four waves.
# HOW: One in every fourth frame, tilted a little by chance.
# Entry: nothing. Exit: nothing.
.section .text.StartDemi3AllWaves, "ax", @progbits
.globl StartDemi3AllWaves
StartDemi3AllWaves:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1A9C
     addu $s1, $v0, $s2
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B1A74
     nop
    lui $a0, %hi(DrawDemi3AllWave)
    addiu $a0, $a0, %lo(DrawDemi3AllWave)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    addu $s0, $s0, $s2
    lui $a1, %hi(demi_3_all_center)
    addiu $a1, $a1, %lo(demi_3_all_center)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    sh $v0, 0xC($s0)
    jal func_80042DA8
     sh $zero, 0xE($s0)
    andi $v0, $v0, 0x3FF
    addiu $v0, $v0, -0x200
    sh $v0, 0x10($s0)
.L801B1A74:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B1A9C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1A9C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_graviga2 801B1AB8 RunDemi3All
# WHAT IT DOES: Runs Demi3 on all enemies frame by frame.
# HOW: Darkens the stage at once, starts the lights and the ball in frame 4, the tunnel in frame 10 and the waves in frame 54. In frame 69 it tells
#      the battle of the hit on each target and ends.
# Entry: nothing. Exit: nothing.
.section .text.RunDemi3All, "ax", @progbits
.globl RunDemi3All
RunDemi3All:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1C9C
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B1B24
     ori $a0, $zero, 0x800
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    ori $v0, $zero, 0x80
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
.L801B1B24:
    lh $s0, 0x2($s1)
    ori $v0, $zero, 0x4
    bne $s0, $v0, .L801B1B94
     nop
    lui $a0, %hi(StartDemi3AllLights)
    addiu $a0, $a0, %lo(StartDemi3AllLights)
    jal StartEffectTask
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $s0, .L801B1B94
     nop
    lui $a0, %hi(DrawDemi3AllBall)
    addiu $a0, $a0, %lo(DrawDemi3AllBall)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lui $a1, %hi(demi_3_all_center)
    addiu $a1, $a1, %lo(demi_3_all_center)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
.L801B1B94:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B1C18
     ori $v0, $zero, 0x36
    lui $a0, %hi(DrawDemi3AllTunnel)
    addiu $a0, $a0, %lo(DrawDemi3AllTunnel)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a2, %hi(demi_3_all_center)
    addiu $a2, $a2, %lo(demi_3_all_center)
    lwl $v1, 0x3($a2)
    lwr $v1, 0x0($a2)
    lwl $a0, 0x7($a2)
    lwr $a0, 0x4($a2)
    lui $at, %hi(D_8016297F)
    addiu $at, $at, %lo(D_8016297F)
    addu $at, $at, $v0
    swl $v1, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v0
    swr $v1, 0x0($at)
    lui $at, %hi(D_80162983)
    addiu $at, $at, %lo(D_80162983)
    addu $at, $at, $v0
    swl $a0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    swr $a0, 0x0($at)
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x36
.L801B1C18:
    bne $v1, $v0, .L801B1C30
     nop
    lui $a0, %hi(StartDemi3AllWaves)
    addiu $a0, $a0, %lo(StartDemi3AllWaves)
    jal StartEffectTask
     nop
.L801B1C30:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x45
    bne $v1, $v0, .L801B1C8C
     nop
    addu $s0, $zero, $zero
.L801B1C44:
    lui $v0, %hi(demi_3_all_targets)
    lw $v0, %lo(demi_3_all_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1C68
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B1C68:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B1C44
     ori $v0, $zero, 0x45
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B1C8C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1C8C:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1C9C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_graviga2 801B1D44 StartDemi3OnAllTargets
# WHAT IT DOES: Starts the spell Demi3 when it goes at all enemies.
# HOW: Brings its textures to the video memory unless another action's effect waits for its turn, starts the task that hands out the packet
#      buffers, keeps the targets and a place 1000 over their middle, starts the timetable and plays the sound.
# Entry: the targets as bits. Exit: nothing.
.section .text.StartDemi3OnAllTargets, "ax", @progbits
.globl StartDemi3OnAllTargets
StartDemi3OnAllTargets:
    lui $v0, %hi(actionEffectWaiting)
    lbu $v0, %lo(actionEffectWaiting)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $v0, $zero, .L801B1D78
     sw $ra, 0x14($sp)
    lui $a0, %hi(demi_3_all_textures)
    addiu $a0, $a0, %lo(demi_3_all_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
.L801B1D78:
    lui $a0, %hi(EndDemi3AllTask)
    addiu $a0, $a0, %lo(EndDemi3AllTask)
    jal StartEffectTask
     nop
    lui $a1, %hi(demi_3_all_center)
    addiu $a1, $a1, %lo(demi_3_all_center)
    lui $at, %hi(demi_3_all_targets)
    sw $s0, %lo(demi_3_all_targets)($at)
    jal GetTargetsCentre
     addu $a0, $s0, $zero
    lui $v0, %hi(D_801E3C7E)
    lhu $v0, %lo(D_801E3C7E)($v0)
    lui $a0, %hi(RunDemi3All)
    addiu $a0, $a0, %lo(RunDemi3All)
    addiu $v0, $v0, -0x3E8
    lui $at, %hi(D_801E3C7E)
    sh $v0, %lo(D_801E3C7E)($at)
    jal StartEffectTask
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x93
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
