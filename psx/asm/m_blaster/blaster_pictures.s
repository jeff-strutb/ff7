# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_blaster 801B0080 DrawBlasterExplosion
# WHAT IT DOES: Draws an explosion at the target.
# HOW: One of two sprites. The first is smaller, flies outwards and rises by 100 a frame; the second stays. Ends after the last picture.
# Entry: nothing; the running task holds place, step and in stepC which of the two it is. Exit: the packet pointer moves on.
.section .text.DrawBlasterExplosion, "ax", @progbits
.globl DrawBlasterExplosion
DrawBlasterExplosion:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x5000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x16($s0)
    nop
    bne $v0, $zero, .L801B00C0
     addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x4000
.L801B00C0:
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D98A8)
    addiu $v1, $v1, %lo(D_801D98A8)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(blaster_explosion_animations)
    addiu $at, $at, %lo(blaster_explosion_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(blaster_explosion_animations)
    addiu $s1, $s1, %lo(blaster_explosion_animations)
    bne $v0, $zero, .L801B01A8
     nop
    lh $v0, 0x16($s0)
    nop
    bne $v0, $zero, .L801B0170
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $v1, 0x6($s0)
    addu $v0, $v0, $a0
    addiu $v1, $v1, -0x64
    sh $v0, 0x8($s0)
    sh $v1, 0x6($s0)
.L801B0170:
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B01A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01A8:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_blaster 801B01C0 DrawBlasterRing
# WHAT IT DOES: Draws a ring that closes in on the muzzle.
# HOW: Shrinks by 800 a frame and fades a little. Ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawBlasterRing, "ax", @progbits
.globl DrawBlasterRing
DrawBlasterRing:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(blaster_ring_turn)
    addiu $a0, $a0, %lo(blaster_ring_turn)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    lui $a1, %hi(blaster_ring_size)
    addiu $a1, $a1, %lo(blaster_ring_size)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x4000
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D99C8)
    sw $v1, %lo(D_801D99C8)($at)
    lui $at, %hi(D_801D99C4)
    sw $v1, %lo(D_801D99C4)($at)
    jal ScaleMatrix
     sw $v1, 0x0($a1)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $t0, %hi(D_801D98CA)
    addiu $t0, $t0, %lo(D_801D98CA)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    bne $v1, $zero, .L801B02F4
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B02F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02F4:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_blaster 801B030C DrawBlasterCharge
# WHAT IT DOES: Draws the ball of light that gathers at the muzzle.
# HOW: A still model, a second one that turns, and a light that flickers between two pictures. All get brighter for nine frames. The ball grows
#      by 500 a frame, from frame 23 on it shrinks by 1300 and gets darker. Ends at 30.
# Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
.section .text.DrawBlasterCharge, "ax", @progbits
.globl DrawBlasterCharge
DrawBlasterCharge:
    addiu $sp, $sp, -0x78
    sw $s5, 0x6C($sp)
    addiu $s5, $sp, 0x50
    addu $a0, $s5, $zero
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x50($sp)
    sh $zero, 0x52($sp)
    sh $zero, 0x54($sp)
    sll $v1, $v1, 5
    jal RotMatrixYXZ
     addu $s6, $v1, $v0
    addu $a0, $s0, $zero
    lui $s2, %hi(blaster_charge_size)
    addiu $s2, $s2, %lo(blaster_charge_size)
    lh $v0, 0x18($s6)
    addu $a1, $s2, $zero
    lui $at, %hi(D_801D99D8)
    sw $v0, %lo(D_801D99D8)($at)
    lui $at, %hi(D_801D99D4)
    sw $v0, %lo(D_801D99D4)($at)
    jal ScaleMatrix
     sw $v0, 0x0($s2)
    lui $s4, %hi(battle_camera_matrix)
    addiu $s4, $s4, %lo(battle_camera_matrix)
    lh $v0, 0x4($s6)
    addu $a0, $s4, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s6)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s6)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $s1, %hi(D_801D98DE)
    addiu $s1, $s1, %lo(D_801D98DE)
    lui $v1, %hi(blaster_charge_brightness)
    lh $v1, %lo(blaster_charge_brightness)($v1)
    lui $v0, %hi(blaster_charge_model)
    addiu $v0, $v0, %lo(blaster_charge_model)
    sw $v0, -0xA($s1)
    ori $v0, $zero, 0x1000
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    jal SetFarColor
     sh $v0, 0x0($s1)
    addiu $s3, $s1, -0xA
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lhu $v1, 0x2($s6)
    addu $a0, $s5, $zero
    sll $v1, $v1, 8
    sh $v1, 0x50($sp)
    lhu $v1, 0x2($s6)
    addu $a1, $s0, $zero
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    sh $zero, 0x54($sp)
    sll $v1, $v1, 9
    jal RotMatrixYXZ
     sh $v1, 0x52($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x18($s6)
    addu $a1, $s2, $zero
    lui $at, %hi(D_801D99D8)
    sw $v0, %lo(D_801D99D8)($at)
    lui $at, %hi(D_801D99D4)
    sw $v0, %lo(D_801D99D4)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lh $v0, 0x4($s6)
    addu $a0, $s4, $zero
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s6)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s6)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(blaster_charge_turning_model)
    addiu $v0, $v0, %lo(blaster_charge_turning_model)
    sw $v0, -0xA($s1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s6, 0x4
    ori $a1, $zero, 0x2000
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D98E8)
    addiu $v1, $v1, %lo(D_801D98E8)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $v0, %hi(blaster_charge_brightness)
    lh $v0, %lo(blaster_charge_brightness)($v0)
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    sll $v0, $v0, 4
    lui $at, %hi(D_801D98EA)
    sb $v0, %lo(D_801D98EA)($at)
    lui $at, %hi(D_801D98E9)
    sb $v0, %lo(D_801D98E9)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s6)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D98EC)
    sh $v1, %lo(D_801D98EC)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    bne $v1, $zero, .L801B0628
     nop
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0x9
    beq $v0, $zero, .L801B05BC
     nop
    lui $v0, %hi(blaster_charge_brightness)
    lhu $v0, %lo(blaster_charge_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(blaster_charge_brightness)
    sh $v0, %lo(blaster_charge_brightness)($at)
.L801B05BC:
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L801B05F4
     nop
    lui $v0, %hi(blaster_charge_brightness)
    lhu $v0, %lo(blaster_charge_brightness)($v0)
    lhu $v1, 0x18($s6)
    addiu $v0, $v0, -0x1
    addiu $v1, $v1, -0x514
    lui $at, %hi(blaster_charge_brightness)
    sh $v0, %lo(blaster_charge_brightness)($at)
    j .L801B0604
     sh $v1, 0x18($s6)
.L801B05F4:
    lhu $v0, 0x18($s6)
    nop
    addiu $v0, $v0, 0x1F4
    sh $v0, 0x18($s6)
.L801B0604:
    lhu $v0, 0x2($s6)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0628
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B0628:
    lw $ra, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_blaster 801B0654 DrawBlasterFlash
# WHAT IT DOES: Shows the flash that ends the shot.
# HOW: In frame 2 a model is drawn twice over the target; in frame 3 the whole screen gets lighter and the task ends.
# Entry: nothing; the running task holds the place. Exit: the packet pointers move on.
.section .text.DrawBlasterFlash, "ax", @progbits
.globl DrawBlasterFlash
DrawBlasterFlash:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B075C
     addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B0728
     ori $v0, $zero, 0x3
    addiu $a0, $s2, 0x4
    ori $a1, $zero, 0x2000
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s0, %hi(blaster_flash_request)
    addiu $s0, $s0, %lo(blaster_flash_request)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(blaster_next_packet)
    lw $a3, %lo(blaster_next_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $s1, %hi(blaster_flash_model)
    addiu $s1, $s1, %lo(blaster_flash_model)
    sw $s1, 0x0($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $v0, $zero
    lui $at, %hi(blaster_next_packet)
    sw $a3, %lo(blaster_next_packet)($at)
    sw $s1, 0x0($a0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(blaster_next_packet)
    sw $v0, %lo(blaster_next_packet)($at)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x3
.L801B0728:
    bne $v1, $v0, .L801B074C
     ori $a0, $zero, 0x80
    ori $a1, $zero, 0x80
    jal AddScreenColour
     ori $a2, $zero, 0x80
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B074C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B075C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
