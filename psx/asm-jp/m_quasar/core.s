# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_quasar 801B07BC DrawKueisaCore
# WHAT IT DOES: Draws the core for 50 frames and lets sparks and rocks fly out of it.
# HOW: Three models lie in one place: one of ten that follow each other, one that turns fast and flickers, and one that turns slowly and comes
#      out of black. Their light comes in 8 frames and goes in the last seven. Every second frame a spark starts, every third a rock. They fly
#      to the targets, but turned by any small angle, and are there after 15 frames.
# Entry: nothing; the running task has the place. Exit: the program's packet pointer moves on.
.section .text.DrawKueisaCore, "ax", @progbits
.globl DrawKueisaCore
DrawKueisaCore:
    addiu $sp, $sp, -0x90
    addiu $a0, $sp, 0x10
    sw $s3, 0x74($sp)
    addiu $s3, $sp, 0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a1, $s3, $zero
    sw $fp, 0x88($sp)
    lui $fp, %hi(effect_tasks)
    addiu $fp, $fp, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s7, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $fp
    addu $a0, $s3, $zero
    lui $s1, %hi(kueisa_core_scale)
    addiu $s1, $s1, %lo(kueisa_core_scale)
    addu $a1, $s1, $zero
    ori $s4, $zero, 0x1000
    sw $s4, 0x8($s1)
    sw $s4, 0x4($s1)
    jal ScaleMatrix
     sw $s4, 0x0($s1)
    lui $s7, %hi(battle_camera_matrix)
    addiu $s7, $s7, %lo(battle_camera_matrix)
    addu $a0, $s7, $zero
    lh $v0, 0x4($s2)
    addu $a1, $s3, $zero
    sw $v0, 0x54($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x20
    sw $v0, 0x58($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x5C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x6666
    lui $s5, %hi(D_801D74C4)
    addiu $s5, $s5, %lo(D_801D74C4)
    lui $v0, %hi(kueisa_core_brightness)
    lhu $v0, %lo(kueisa_core_brightness)($v0)
    ori $v1, $zero, 0x8
    sw $v1, 0x0($s5)
    sll $v0, $v0, 4
    lui $at, %hi(D_801D74CA)
    sh $v0, %lo(D_801D74CA)($at)
    lhu $v0, 0x2($s2)
    ori $a0, $a0, 0x6667
    sll $v0, $v0, 16
    sra $t0, $v0, 16
    mult $t0, $a0
    addiu $s6, $s5, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kueisa_packet_pointer)
    lw $a3, %lo(kueisa_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $t0, $t0, $v0
    sll $t0, $t0, 16
    sra $t0, $t0, 14
    lui $at, %hi(kueisa_core_models)
    addiu $at, $at, %lo(kueisa_core_models)
    addu $at, $at, $t0
    lw $v0, 0x0($at)
    addu $a0, $s6, $zero
    jal DrawEffectModel
     sw $v0, -0x4($s5)
    sh $zero, 0x10($sp)
    lhu $v1, 0x2($s2)
    addiu $a0, $sp, 0x10
    sll $v1, $v1, 9
    sh $v1, 0x12($sp)
    lhu $v1, 0x2($s2)
    addu $a1, $s3, $zero
    lui $at, %hi(kueisa_packet_pointer)
    sw $v0, %lo(kueisa_packet_pointer)($at)
    sll $v1, $v1, 8
    jal RotMatrixYXZ
     sh $v1, 0x14($sp)
    addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    sw $s4, 0x8($s1)
    sw $s4, 0x4($s1)
    jal ScaleMatrix
     sw $s4, 0x0($s1)
    lh $v0, 0x4($s2)
    addu $a0, $s7, $zero
    sw $v0, 0x54($sp)
    lh $v0, 0x6($s2)
    addu $a1, $s3, $zero
    sw $v0, 0x58($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x5C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(kueisa_core_flicker_model)
    addiu $v0, $v0, %lo(kueisa_core_flicker_model)
    jal func_80042BE0
     sw $v0, -0x4($s5)
    addu $v1, $v0, $zero
    bgez $v1, .L801B09C4
     sra $v0, $v0, 6
    addiu $v0, $v1, 0x3F
    sra $v0, $v0, 6
.L801B09C4:
    sll $v0, $v0, 6
    subu $v0, $v1, $v0
    lui $v1, %hi(kueisa_core_brightness)
    lh $v1, %lo(kueisa_core_brightness)($v1)
    addiu $v0, $v0, 0x40
    mult $v0, $v1
    mflo $v0
    bgez $v0, .L801B09EC
     addu $a0, $s6, $zero
    addiu $v0, $v0, 0x7
.L801B09EC:
    ori $a2, $zero, 0xC
    lui $a3, %hi(kueisa_packet_pointer)
    lw $a3, %lo(kueisa_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sra $v0, $v0, 3
    lui $at, %hi(D_801D74CA)
    sh $v0, %lo(D_801D74CA)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    sh $zero, 0x10($sp)
    lhu $v1, 0x2($s2)
    addiu $a0, $sp, 0x10
    sll $v1, $v1, 6
    sh $v1, 0x12($sp)
    lhu $v1, 0x2($s2)
    addu $a1, $s3, $zero
    lui $at, %hi(kueisa_packet_pointer)
    sw $v0, %lo(kueisa_packet_pointer)($at)
    sll $v1, $v1, 6
    jal RotMatrixYXZ
     sh $v1, 0x14($sp)
    addu $a0, $s3, $zero
    addu $a1, $s1, $zero
    sw $s4, 0x8($a1)
    sw $s4, 0x4($a1)
    jal ScaleMatrix
     sw $s4, 0x0($a1)
    lh $v0, 0x4($s2)
    addu $a0, $s7, $zero
    sw $v0, 0x54($sp)
    lh $v0, 0x6($s2)
    addu $a1, $s3, $zero
    sw $v0, 0x58($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x5C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s6, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(kueisa_packet_pointer)
    lw $a3, %lo(kueisa_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x80
    sw $v0, 0x0($s5)
    lui $v0, %hi(kueisa_core_dark_model)
    addiu $v0, $v0, %lo(kueisa_core_dark_model)
    sw $v0, -0x4($s5)
    lui $v0, %hi(kueisa_core_brightness)
    lh $v0, %lo(kueisa_core_brightness)($v0)
    nop
    sll $v0, $v0, 9
    subu $v0, $s4, $v0
    lui $at, %hi(D_801D74CA)
    sh $v0, %lo(D_801D74CA)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kueisa_packet_pointer)
    sw $v0, %lo(kueisa_packet_pointer)($at)
    bne $v1, $zero, .L801B0E54
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0B38
     nop
    lui $v0, %hi(kueisa_core_brightness)
    lhu $v0, %lo(kueisa_core_brightness)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(kueisa_core_brightness)
    sh $v0, %lo(kueisa_core_brightness)($at)
.L801B0B38:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x2B
    bne $v0, $zero, .L801B0B64
     nop
    lui $v0, %hi(kueisa_core_brightness)
    lhu $v0, %lo(kueisa_core_brightness)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(kueisa_core_brightness)
    sh $v0, %lo(kueisa_core_brightness)($at)
.L801B0B64:
    lhu $v0, 0x2($s2)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B0CAC
     lui $v1, 0x5555
    lui $a0, %hi(DrawKueisaSpark)
    addiu $a0, $a0, %lo(DrawKueisaSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $fp
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0BC4
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B0BC4:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    jal func_80042BE0
     sh $v0, 0x18($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0BEC
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B0BEC:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x200
    jal func_80042BE0
     sh $v0, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0C10
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0x3FF
.L801B0C10:
    addu $a1, $s3, $zero
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x200
    sh $v0, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    lui $a1, %hi(kueisa_matrix)
    addiu $a1, $a1, %lo(kueisa_matrix)
    jal MulMatrix
     addu $a0, $s3, $zero
    addu $a0, $s3, $zero
    sw $zero, 0x5C($sp)
    sw $zero, 0x58($sp)
    jal SetRotMatrix
     sw $zero, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s3, $zero
    lui $v0, 0x8888
    lui $v1, %hi(kueisa_distance)
    lhu $v1, %lo(kueisa_distance)($v1)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 16
    sra $a3, $v1, 16
    mult $a3, $v0
    addiu $a0, $sp, 0x18
    addiu $a1, $s1, 0xC
    addiu $a2, $sp, 0x60
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a3
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal RotTransSV
     sh $v0, 0x1C($sp)
    lui $v1, 0x5555
.L801B0CAC:
    lhu $v0, 0x2($s2)
    ori $v1, $v1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0E30
     nop
    lui $a0, %hi(DrawKueisaRock)
    addiu $a0, $a0, %lo(DrawKueisaRock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    ori $v1, $zero, 0x800
    sh $v1, 0x18($s1)
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x16($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0D70
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B0D70:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    jal func_80042BE0
     sh $v0, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0D94
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0x1FF
.L801B0D94:
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    sh $v0, 0x12($sp)
    jal RotMatrix
     sh $zero, 0x14($sp)
    lui $a1, %hi(kueisa_matrix)
    addiu $a1, $a1, %lo(kueisa_matrix)
    jal MulMatrix
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sw $zero, 0x5C($sp)
    sw $zero, 0x58($sp)
    jal SetRotMatrix
     sw $zero, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, 0x8888
    lui $v1, %hi(kueisa_distance)
    lhu $v1, %lo(kueisa_distance)($v1)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 16
    sra $a3, $v1, 16
    mult $a3, $v0
    addiu $a0, $sp, 0x18
    addiu $a1, $s1, 0xC
    addiu $a2, $sp, 0x60
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a3
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal RotTransSV
     sh $v0, 0x1C($sp)
.L801B0E30:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E54
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0E54:
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_quasar 801B0E88 DrawKueisaRing
# WHAT IT DOES: Draws the ring that goes out from the core, for 16 frames.
# HOW: It grows by half of the full size in each frame, and its light goes down.
# Entry: nothing; the running task has the place and the size. Exit: the program's packet pointer moves on.
.section .text.DrawKueisaRing, "ax", @progbits
.globl DrawKueisaRing
DrawKueisaRing:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D74FC)
    addiu $v1, $v1, %lo(D_801D74FC)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $v0, %hi(kueisa_ring_brightness)
    lh $v0, %lo(kueisa_ring_brightness)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(kueisa_packet_pointer)
    lw $a3, %lo(kueisa_packet_pointer)($a3)
    sll $v0, $v0, 3
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D74FE)
    sb $v0, %lo(D_801D74FE)($at)
    lui $at, %hi(D_801D74FD)
    sb $v0, %lo(D_801D74FD)($at)
    jal DrawEffectSpriteFrame
     sb $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(kueisa_packet_pointer)
    sw $v0, %lo(kueisa_packet_pointer)($at)
    bne $v1, $zero, .L801B0F60
     nop
    lui $a0, %hi(kueisa_ring_brightness)
    lhu $a0, %lo(kueisa_ring_brightness)($a0)
    lhu $v1, 0x18($s0)
    lhu $v0, 0x2($s0)
    addiu $a0, $a0, -0x1
    addiu $v1, $v1, 0x800
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x18($s0)
    ori $v1, $zero, 0x10
    lui $at, %hi(kueisa_ring_brightness)
    sh $a0, %lo(kueisa_ring_brightness)($at)
    bne $v0, $v1, .L801B0F60
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0F60:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
