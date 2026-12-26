# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mytyg 801B0074 DrawBigGuardShield
# WHAT IT DOES: Draws the shield before the target and lets it grow.
# HOW: It stands as far before the actor as the body reaches, turned the same way. It gets darker from frame 8 on and ends after 17 frames.
# Entry: nothing; the running task holds the actor's place, the turn in stepX, the distance in stepZ, the size and its growth in valueD and
#        stepD. Exit: the packet pointer moves on.
.section .text.DrawBigGuardShield, "ax", @progbits
.globl DrawBigGuardShield
DrawBigGuardShield:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x20
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    lhu $v0, 0x10($s1)
    addiu $a2, $sp, 0x34
    subu $v0, $zero, $v0
    jal ApplyMatrix
     sh $v0, 0x1C($sp)
    lh $v0, 0x4($s1)
    lw $v1, 0x34($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    lw $v1, 0x38($sp)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    lw $v1, 0x3C($sp)
    addu $a0, $s0, $zero
    addu $v0, $v0, $v1
    sw $v0, 0x3C($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x40
    sw $v0, 0x48($sp)
    sw $v0, 0x44($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(big_guard_shield_model)
    addiu $v0, $v0, %lo(big_guard_shield_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B01C4
     addu $a1, $zero, $zero
    addiu $v0, $v1, -0x8
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B01C4:
    addu $a0, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(big_guard_packet_pointer)
    lw $a3, %lo(big_guard_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(big_guard_packet_pointer)
    sw $v0, %lo(big_guard_packet_pointer)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B020C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B020C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B023C
     nop
    lhu $v0, 0x18($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x1A($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x18($s1)
    sh $v1, 0x2($s1)
.L801B023C:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_mytyg 801B0254 DrawBigGuardLight
# WHAT IT DOES: Draws one beam of light round the target and moves it on.
# HOW: The model turns about all three axes and grows. It goes to black from frame 2 on and ends after 11 frames.
# Entry: nothing; the running task holds the place, the turns in stepX, stepZ and valueC with their speeds behind them, the size and its growth in
#        valueD and stepD. Exit: the packet pointer moves on.
.section .text.DrawBigGuardLight, "ax", @progbits
.globl DrawBigGuardLight
DrawBigGuardLight:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    addiu $a0, $sp, 0x10
    sh $v0, 0x10($sp)
    lhu $v0, 0x10($s1)
    addiu $s0, $sp, 0x18
    sh $v0, 0x12($sp)
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x18($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(big_guard_light_model)
    addiu $v0, $v0, %lo(big_guard_light_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2
    bne $v0, $zero, .L801B0364
     addu $a0, $zero, $zero
    addiu $v0, $v1, -0x2
    sll $v0, $v0, 9
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B0364:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(big_guard_packet_pointer)
    lw $a3, %lo(big_guard_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(big_guard_packet_pointer)
    sw $v0, %lo(big_guard_packet_pointer)($at)
    slti $v1, $v1, 0xA
    bne $v1, $zero, .L801B03AC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03AC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B040C
     nop
    lhu $a2, 0x2($s1)
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0x10($s1)
    lhu $a1, 0x12($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x10($s1)
    lhu $v1, 0x18($s1)
    lhu $a1, 0x1A($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x14($s1)
    sh $v1, 0x18($s1)
.L801B040C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_mytyg 801B0424 DrawBigGuardSpark
# WHAT IT DOES: Draws one spark that rises round the target and moves it on.
# HOW: A part of a texture that faces the camera, eight pictures side by side, one for each frame.
# Entry: nothing; the running task holds the place, the way up in stepY and the size in valueD. Exit: the packet pointer moves on.
.section .text.DrawBigGuardSpark, "ax", @progbits
.globl DrawBigGuardSpark
DrawBigGuardSpark:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    lui $s0, %hi(D_801C1960)
    addiu $s0, $s0, %lo(D_801C1960)
    sll $v0, $v0, 5
    sb $v0, 0x0($s0)
    lhu $a2, 0x18($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(big_guard_packet_pointer)
    lw $a3, %lo(big_guard_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(big_guard_packet_pointer)
    sw $v0, %lo(big_guard_packet_pointer)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B04B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04B8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04E8
     nop
    lhu $v0, 0x6($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0xE($s1)
    addiu $v1, $v1, 0x1
    subu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    sh $v1, 0x2($s1)
.L801B04E8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mytyg 801B0500 RunBigGuard
# WHAT IT DOES: Runs Big Guard at one target.
# HOW: Every second frame up to 43 starts three sparks at random places round the body, frames 6, 12 and 18 one beam of light each, and
#      frame 26 the shield. Frame 48 tells the battle of the effect. The task ends after 56 frames; it stands still while the battle is paused.
# Entry: nothing; the running task holds the target's place, how far its body reaches in valueD, its turn in stepD and its number in valueE.
# Exit: nothing.
.section .text.RunBigGuard, "ax", @progbits
.globl RunBigGuard
RunBigGuard:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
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
    bne $a0, $zero, .L801B094C
     addu $s3, $v0, $v1
    lhu $v1, 0x2($s3)
    nop
    addiu $v0, $v1, -0x1
    sltiu $v0, $v0, 0x2C
    beq $v0, $zero, .L801B071C
     andi $v0, $v1, 0x1
    beq $v0, $zero, .L801B071C
     lui $v0, 0x5D9F
    lh $s1, 0x18($s3)
    ori $v0, $v0, 0x7391
    sll $v1, $s1, 12
    mult $v1, $v0
    addu $s4, $zero, $zero
    sll $s2, $s1, 1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $s5, $v0, $v1
.L801B058C:
    lui $a0, %hi(DrawBigGuardSpark)
    addiu $a0, $a0, %lo(DrawBigGuardSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B05E4
     nop
    break 7
.L801B05E4:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B05FC
     lui $at, 0x8000
    bne $v0, $at, .L801B05FC
     nop
    break 6
.L801B05FC:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B0624
     nop
    break 7
.L801B0624:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B063C
     lui $at, 0x8000
    bne $v0, $at, .L801B063C
     nop
    break 6
.L801B063C:
    mfhi $v1
    nop
    subu $v1, $zero, $v1
    jal func_80042DA8
     sh $v1, 0x6($s0)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B0660
     nop
    break 7
.L801B0660:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B0678
     lui $at, 0x8000
    bne $v0, $at, .L801B0678
     nop
    break 6
.L801B0678:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s1
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    addu $a0, $v0, $zero
    mult $a0, $v1
    addu $a1, $a0, $zero
    sra $v1, $a0, 31
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $a0, $v0
    addiu $v0, $v0, 0x32
    bgez $a0, .L801B06E0
     sh $v0, 0xE($s0)
    addiu $a1, $a0, 0xFFF
.L801B06E0:
    sra $v0, $a1, 12
    sll $v0, $v0, 12
    subu $v0, $a0, $v0
    addiu $v0, $v0, 0x800
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    mult $v0, $s5
    addiu $s4, $s4, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x18($s0)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B058C
     nop
    lhu $v1, 0x2($s3)
.L801B071C:
    nop
    addiu $v0, $v1, -0x2
    sltiu $v0, $v0, 0x11
    beq $v0, $zero, .L801B0878
     lui $s1, 0x2AAA
    ori $s1, $s1, 0xAAAB
    sll $v0, $v1, 16
    sra $a0, $v0, 16
    mult $a0, $s1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B0878
     nop
    lui $a0, %hi(DrawBigGuardLight)
    addiu $a0, $a0, %lo(DrawBigGuardLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     sh $zero, 0xC($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    sh $v0, 0xE($s0)
    lhu $v1, 0x2($s3)
    nop
    mult $v0, $v1
    mflo $v0
    jal func_80042DA8
     sh $v0, 0x10($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    sh $zero, 0x14($s0)
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x14
    jal func_80042DA8
     sh $v0, 0x12($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0838
     lui $a0, 0x7482
    addiu $v0, $v1, 0x1F
.L801B0838:
    sra $v0, $v0, 5
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x46
    subu $v0, $zero, $v0
    sh $v0, 0x16($s0)
    sh $zero, 0x18($s0)
    lh $v1, 0x18($s3)
    ori $a0, $a0, 0x296B
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    sh $v0, 0x1A($s0)
.L801B0878:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B0910
     ori $v0, $zero, 0x30
    lui $a0, %hi(DrawBigGuardShield)
    addiu $a0, $a0, %lo(DrawBigGuardShield)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lhu $v0, 0x1A($s3)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0x18($s3)
    lui $a0, 0x2572
    sh $zero, 0x18($s0)
    sh $v0, 0x10($s0)
    lh $v1, 0x18($s3)
    ori $a0, $a0, 0xFB07
    sll $v1, $v1, 12
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    sh $v0, 0x1A($s0)
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x30
.L801B0910:
    bne $v1, $v0, .L801B0924
     nop
    lh $a0, 0x1C($s3)
    jal ShowTargetHit
     nop
.L801B0924:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B093C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B093C:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B094C:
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

# @routine m_mytyg 801B0974 StartBigGuardOnTarget
# WHAT IT DOES: Starts Big Guard at one target.
# HOW: The task gets the middle of the body, how far the body reaches and 224 more, at most 1900, the way it looks, and its number.
# Entry: the target's number. Exit: nothing.
.section .text.StartBigGuardOnTarget, "ax", @progbits
.globl StartBigGuardOnTarget
StartBigGuardOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(RunBigGuard)
    addiu $a0, $a0, %lo(RunBigGuard)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $s0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s2, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0xE0
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801B0A08
     nop
    ori $v1, $zero, 0x76C
.L801B0A08:
    sh $v1, 0x18($s2)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sh $s1, 0x1C($s2)
    sh $v0, 0x1A($s2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mytyg 801B0A40 BeginBigGuard
# WHAT IT DOES: Starts Big Guard.
# HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the effect at every target, and plays its sound.
# Entry: the targets as bits, the caster's number. Exit: nothing.
.section .text.BeginBigGuard, "ax", @progbits
.globl BeginBigGuard
BeginBigGuard:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(BigGuardPacketBufferTask)
    addiu $a0, $a0, %lo(BigGuardPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(big_guard_textures)
    addiu $a0, $a0, %lo(big_guard_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(big_guard_packet_task)
    sw $v0, %lo(big_guard_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBigGuardOnTarget)
    addiu $a3, $a3, %lo(StartBigGuardOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x3
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x170
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
