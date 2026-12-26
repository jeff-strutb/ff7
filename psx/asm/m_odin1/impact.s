# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B41C4 DrawOdinLanceWind
# WHAT IT DOES: Draws a wind that turns round the place of the impact, for ten frames.
# HOW: The model grows by half its size, turns and rises. It comes out of the dark in five frames and goes back in five.
# Entry: nothing; the running task has the place, the turn (step), the size (valueC) and the frame. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceWind, "ax", @progbits
.globl DrawOdinLanceWind
DrawOdinLanceWind:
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
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B4244
     lui $s1, %hi(D_1F80001C)
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    lui $at, %hi(D_801F296A)
    sh $v0, %lo(D_801F296A)($at)
    j .L801B42A0
     lui $v0, 0x6666
.L801B4244:
    addiu $v1, $v1, -0x5
    bgez $v1, .L801B4260
     slti $v0, $v1, 0x5
    lui $at, %hi(D_801F296A)
    sh $zero, %lo(D_801F296A)($at)
    j .L801B42A0
     lui $v0, 0x6666
.L801B4260:
    beq $v0, $zero, .L801B4294
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F296A)
    sh $v0, %lo(D_801F296A)($at)
    j .L801B42A0
     lui $v0, 0x6666
.L801B4294:
    addiu $v0, $zero, -0x1
    j .L801B43A8
     sh $v0, 0x0($s0)
.L801B42A0:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 11
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lh $v1, 0x14($s0)
    addiu $v0, $v0, 0x1000
    mult $v1, $v0
    addiu $a0, $s0, 0xC
    addu $a1, $s1, $zero
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x8($s2)
    sw $v0, 0x4($s2)
    jal RotMatrix
     sw $v0, 0x0($s2)
    lh $v0, 0x4($s0)
    nop
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0x6($s0)
    addu $a0, $s1, $zero
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0x8($s0)
    addu $a1, $s2, $zero
    jal ScaleMatrix
     sw $v0, %lo(D_1F80001C)($s1)
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(odin_lance_wind_request)
    addiu $a0, $a0, %lo(odin_lance_wind_request)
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
    bne $v1, $zero, .L801B43A8
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0xE($s0)
    addiu $v1, $v1, -0x32
    sh $v1, 0x6($s0)
    addiu $v0, $v0, 0x80
    sh $v0, 0xE($s0)
.L801B43A8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_odin1 801B43C4 DrawOdinLanceRing
# WHAT IT DOES: Draws the ring that grows out of the place of the impact, for fifteen frames.
# HOW: It grows to three times its size along a sine. After five frames it goes to the far colour.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceRing, "ax", @progbits
.globl DrawOdinLanceRing
DrawOdinLanceRing:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B4410
     lui $s1, 0x1F80
    lui $at, %hi(D_801F297A)
    sh $zero, %lo(D_801F297A)($at)
    j .L801B4458
     lui $v0, 0x8888
.L801B4410:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B444C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F297A)
    sh $v0, %lo(D_801F297A)($at)
    j .L801B4458
     lui $v0, 0x8888
.L801B444C:
    addiu $v0, $zero, -0x1
    j .L801B4520
     sh $v0, 0x0($s0)
.L801B4458:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    bgez $v0, .L801B4488
     addu $a0, $v0, $zero
    addiu $a0, $v0, 0x3
.L801B4488:
    jal rsin
     sra $a0, $a0, 2
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    lui $a1, %hi(odin_lance_ring_matrix)
    addiu $a1, $a1, %lo(odin_lance_ring_matrix)
    addu $a2, $s1, $zero
    lui $at, %hi(D_801F2990)
    sh $v1, %lo(D_801F2990)($at)
    lui $at, %hi(D_801F2988)
    sh $v1, %lo(D_801F2988)($at)
    jal CompMatrix
     sh $v1, 0x0($a1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(odin_lance_ring_request)
    addiu $a0, $a0, %lo(odin_lance_ring_request)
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
    bne $v1, $zero, .L801B4520
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B4520:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_odin1 801B4538 DrawOdinLanceFlash
# WHAT IT DOES: Draws the flash of the impact, for ten frames.
# HOW: A model that always faces the camera, behind everything. It grows to four times its size in five frames and then goes to the far colour.
# Entry: nothing; the running task has the place and the frame. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceFlash, "ax", @progbits
.globl DrawOdinLanceFlash
DrawOdinLanceFlash:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B4598
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 14
    mult $v1, $v0
    lui $at, %hi(D_801F29AA)
    sh $zero, %lo(D_801F29AA)($at)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B45E0
     subu $a1, $v0, $v1
.L801B4598:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B45D4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F29AA)
    sh $v0, %lo(D_801F29AA)($at)
    j .L801B45E0
     ori $a1, $zero, 0x4000
.L801B45D4:
    addiu $v0, $zero, -0x1
    j .L801B4640
     sh $v0, 0x0($s0)
.L801B45E0:
    addiu $a0, $s0, 0x4
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(odin_lance_flash_request)
    addiu $a0, $a0, %lo(odin_lance_flash_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x4084
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B4640
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B4640:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_odin1 801B4C8C DrawOdinLanceImpactSmoke
# WHAT IT DOES: Draws one puff of smoke that flies away from the impact.
# HOW: A sprite that always faces the camera, brought a little nearer by its size. One picture in each frame. It gets slower along the ground
#      and rises faster.
# Entry: nothing; the running task has the place, the step, the size (valueC) and the frame. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceImpactSmoke, "ax", @progbits
.globl DrawOdinLanceImpactSmoke
DrawOdinLanceImpactSmoke:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a1, 4
    subu $a2, $zero, $a2
    jal PlaceOdinLanceBillboard
     sra $a2, $a2, 9
    lui $v1, %hi(D_801F2A2C)
    addiu $v1, $v1, %lo(D_801F2A2C)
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
    bne $v1, $zero, .L801B4DA8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801DBF28)
    lbu $v1, %lo(D_801DBF28)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B4D44
     addiu $v0, $zero, -0x1
    j .L801B4DA8
     sh $v0, 0x0($s0)
.L801B4D44:
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sra $v0, $v0, 3
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s0)
    lh $v1, 0x10($s0)
    addiu $v0, $v0, -0xF
    sh $v0, 0xE($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    sh $v0, 0x10($s0)
.L801B4DA8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
