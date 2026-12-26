# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_dia 801B04C8 DrawDiamondFlashBurst
# WHAT IT DOES: Draws one burst of light at the weapon's body.
# HOW: A model that faces the camera, 1000 nearer than its place. It grows and gets dark with a quarter of a sine wave, over 20 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashBurst, "ax", @progbits
.globl DrawDiamondFlashBurst
DrawDiamondFlashBurst:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    addiu $a0, $s0, 0x4
    lui $a1, %hi(diamond_flash_burst_turn)
    addiu $a1, $a1, %lo(diamond_flash_burst_turn)
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 17
    sra $a2, $a2, 16
    jal PlaceTurnedSprite
     addiu $a3, $zero, -0x3E8
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    lui $v1, %hi(D_801D6A1A)
    addiu $v1, $v1, %lo(D_801D6A1A)
    addiu $a0, $v1, -0xA
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    bne $v1, $zero, .L801B05C0
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B05C0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_dia 801B05D4 DrawDiamondFlashCharge
# WHAT IT DOES: Draws the light that gathers at the weapon's body.
# HOW: Grows over 80 frames; it is brightest in the middle of that time and black at both ends.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashCharge, "ax", @progbits
.globl DrawDiamondFlashCharge
DrawDiamondFlashCharge:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 2
    addiu $a0, $s0, 0x4
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 17
    sra $a1, $a1, 16
    jal PlaceScaledBillboard
     addiu $a2, $zero, -0x3E8
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    jal rsin
     addu $a0, $a0, $v0
    lui $a1, %hi(D_801D6A32)
    addiu $a1, $a1, %lo(D_801D6A32)
    addiu $a0, $a1, -0xA
    ori $a2, $zero, 0xC
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    sh $v1, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    bne $v1, $zero, .L801B06D0
     ori $v1, $zero, 0x50
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B06D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B06D0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_dia 801B06E4 DrawDiamondFlashSpark
# WHAT IT DOES: Draws one spark that is drawn into the light, and moves it on.
# HOW: Its size goes up and down again with a sine wave. Ends after 15 frames.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashSpark, "ax", @progbits
.globl DrawDiamondFlashSpark
DrawDiamondFlashSpark:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 2
    addiu $a0, $s0, 0x4
    lui $a1, %hi(diamond_flash_spark_turn)
    addiu $a1, $a1, %lo(diamond_flash_spark_turn)
    sll $v0, $v0, 15
    sra $a2, $v0, 16
    jal PlaceTurnedSprite
     addiu $a3, $zero, -0x3E8
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(diamond_flash_spark_request)
    addiu $a0, $a0, %lo(diamond_flash_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    bne $v1, $zero, .L801B07DC
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0xF
    bne $v0, $v1, .L801B07DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B07DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_dia 801B07F0 DrawDiamondFlashLine
# WHAT IT DOES: Draws one line of light that comes in to the weapon's body.
# HOW: The task's turn gives the side it comes from, its distance gets 533 less each frame. It comes out of the dark within its 15 frames.
# Entry: nothing; the running task holds the turn (step) and the distance (stepD). Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashLine, "ax", @progbits
.globl DrawDiamondFlashLine
DrawDiamondFlashLine:
    addiu $sp, $sp, -0x80
    sw $s0, 0x70($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    jal RotMatrixZYX
     addiu $a0, $s2, 0xC
    addu $a0, $s0, $zero
    lui $s1, %hi(diamond_flash_line_place)
    addiu $s1, $s1, %lo(diamond_flash_line_place)
    addu $a1, $s1, $zero
    sh $zero, 0x0($s1)
    lui $at, %hi(D_801D6B3E)
    sh $zero, %lo(D_801D6B3E)($at)
    lhu $v0, 0x1A($s2)
    nop
    lui $at, %hi(D_801D6B40)
    sh $v0, %lo(D_801D6B40)($at)
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lui $a0, %hi(diamond_flash_line_turn)
    addiu $a0, $a0, %lo(diamond_flash_line_turn)
    lhu $v0, 0x0($s1)
    lui $v1, %hi(diamond_flash_source)
    lhu $v1, %lo(diamond_flash_source)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lui $v0, %hi(D_801D6B3E)
    lhu $v0, %lo(D_801D6B3E)($v0)
    lui $a2, %hi(D_801EEB62)
    lhu $a2, %lo(D_801EEB62)($a2)
    lui $v1, %hi(D_801D6B40)
    lhu $v1, %lo(D_801D6B40)($v1)
    lui $a3, %hi(D_801EEB64)
    lhu $a3, %lo(D_801EEB64)($a3)
    addu $v0, $v0, $a2
    addu $v1, $v1, $a3
    lui $at, %hi(D_801D6B3E)
    sh $v0, %lo(D_801D6B3E)($at)
    lui $at, %hi(D_801D6B40)
    sh $v1, %lo(D_801D6B40)($at)
    jal RotMatrix
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(diamond_flash_line_scale)
    addiu $a1, $a1, %lo(diamond_flash_line_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    addiu $s0, $sp, 0x50
    lh $v0, 0x0($s1)
    lui $v1, %hi(D_801D6B3E)
    lh $v1, %lo(D_801D6B3E)($v1)
    lui $a3, %hi(D_801D6B40)
    lh $a3, %lo(D_801D6B40)($a3)
    addu $a2, $s0, $zero
    sw $v0, 0x24($sp)
    sw $v1, 0x28($sp)
    jal CompMatrix
     sw $a3, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rcos
     sll $a0, $a0, 2
    lui $v1, %hi(D_801D6A72)
    addiu $v1, $v1, %lo(D_801D6A72)
    addiu $a0, $v1, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    bne $v1, $zero, .L801B09C4
     nop
    lhu $v0, 0x1A($s2)
    lhu $v1, 0x2($s2)
    addiu $v0, $v0, -0x215
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s2)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x1A($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B09C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B09C4:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_dia 801B09E0 DrawDiamondFlashSmoke
# WHAT IT DOES: Draws one cloud of smoke and moves it on.
# HOW: One of two animated sprites, two frames for each picture. The step loses an eighth in each frame. Once the ball of light is on its way the
#      cloud gets dark in 12 frames and is pushed away, the more the nearer it is to the ball's way; the depth does not count.
# Entry: nothing; the running task holds place, step, sprite (stepC) and brightness (valueD). Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashSmoke, "ax", @progbits
.globl DrawDiamondFlashSmoke
DrawDiamondFlashSmoke:
    addiu $sp, $sp, -0x38
    ori $a1, $zero, 0x4000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(diamond_flash_smoke_request)
    addiu $a0, $a0, %lo(diamond_flash_smoke_request)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 2
    lui $at, %hi(diamond_flash_smoke_animations)
    addiu $at, $at, %lo(diamond_flash_smoke_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    lui $at, %hi(D_801D6A88)
    sh $v0, %lo(D_801D6A88)($at)
    lh $v1, 0x18($s0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_801D6A86)
    sb $v0, %lo(D_801D6A86)($at)
    lui $at, %hi(D_801D6A85)
    sb $v0, %lo(D_801D6A85)($at)
    lui $at, %hi(D_801D6A84)
    sb $v0, %lo(D_801D6A84)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    bne $v1, $zero, .L801B0CAC
     nop
    lh $v0, 0xC($s0)
    nop
    bgez $v0, .L801B0AC4
     addu $v1, $v0, $zero
    addiu $v0, $v0, 0x7
.L801B0AC4:
    sra $v0, $v0, 3
    lh $a0, 0xE($s0)
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    bgez $a0, .L801B0AE0
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0x7
.L801B0AE0:
    sra $v0, $a0, 3
    lh $v1, 0x10($s0)
    subu $v0, $a1, $v0
    sh $v0, 0xE($s0)
    bgez $v1, .L801B0AFC
     addu $a0, $v1, $zero
    addiu $v1, $v1, 0x7
.L801B0AFC:
    sra $v0, $v1, 3
    subu $v0, $a0, $v0
    sh $v0, 0x10($s0)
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
    lui $a0, %hi(diamond_flash_smoke_parts)
    lh $a0, %lo(diamond_flash_smoke_parts)($a0)
    addu $v0, $v0, $v1
    beq $a0, $zero, .L801B0C64
     sh $v0, 0x8($s0)
    lhu $v0, 0x18($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x18($s0)
    sll $v0, $v0, 16
    beq $v0, $zero, .L801B0CA8
     addiu $v0, $zero, -0x1
    lhu $v1, 0x4($s0)
    lui $v0, %hi(diamond_flash_smoke_middle)
    lhu $v0, %lo(diamond_flash_smoke_middle)($v0)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $s1, %hi(diamond_flash_smoke_push)
    addiu $s1, $s1, %lo(diamond_flash_smoke_push)
    sh $v1, 0x0($s1)
    lhu $v1, 0x6($s0)
    lui $v0, %hi(D_801EEB6A)
    lhu $v0, %lo(D_801EEB6A)($v0)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    lui $at, %hi(D_801D6B48)
    sh $zero, %lo(D_801D6B48)($at)
    sh $v1, 0x2($s1)
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addu $a0, $v0, $zero
    lui $at, %hi(diamond_flash_smoke_distance)
    sw $a0, %lo(diamond_flash_smoke_distance)($at)
    beq $a0, $zero, .L801B0CA4
     slti $v0, $a0, 0x7D0
    beq $v0, $zero, .L801B0C64
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    ori $v1, $zero, 0x7D0
    subu $v1, $v1, $a0
    mult $v1, $v0
    addu $a0, $s1, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(diamond_flash_smoke_distance)
    sw $v0, %lo(diamond_flash_smoke_distance)($at)
    jal func_80039EF0
     addu $a1, $s1, $zero
    lh $v0, 0x0($s1)
    lui $a0, %hi(diamond_flash_smoke_distance)
    lw $a0, %lo(diamond_flash_smoke_distance)($a0)
    nop
    mult $v0, $a0
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lui $v0, %hi(D_801D6B46)
    lh $v0, %lo(D_801D6B46)($v0)
    nop
    mult $v0, $a0
    lhu $v1, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s0)
.L801B0C64:
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    sh $v0, 0x2($s0)
    lui $at, %hi(diamond_flash_smoke_animations)
    addiu $at, $at, %lo(diamond_flash_smoke_animations)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    sll $v1, $v1, 1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0CAC
     nop
.L801B0CA4:
    addiu $v0, $zero, -0x1
.L801B0CA8:
    sh $v0, 0x0($s0)
.L801B0CAC:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_dia 801B0CC4 DrawDiamondFlashShot
# WHAT IT DOES: Draws one shot and moves it on.
# HOW: Three models over each other that point the way the shot flies; there are two kinds. It gets longer by a sine wave. Ends after 8 frames or
#      when it goes into the ground.
# Entry: nothing; the running task holds place, step and kind (stepC). Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashShot, "ax", @progbits
.globl DrawDiamondFlashShot
DrawDiamondFlashShot:
    addiu $sp, $sp, -0x68
    addiu $a1, $sp, 0x10
    sw $s2, 0x58($sp)
    addu $s2, $zero, $zero
    sw $s3, 0x5C($sp)
    lui $s3, %hi(diamond_flash_shot_request)
    addiu $s3, $s3, %lo(diamond_flash_shot_request)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s4, 0x60($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lh $a0, 0x2($s1)
    lui $s4, %hi(diamond_flash_shot_models)
    addiu $s4, $s4, %lo(diamond_flash_shot_models)
    jal rsin
     sll $a0, $a0, 7
    addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801D6A9C)
    addiu $v1, $v1, %lo(D_801D6A9C)
    addiu $a1, $v1, -0x8
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x1000
    jal ScaleMatrix
     sw $v0, 0x0($v1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s3, $zero
.L801B0D9C:
    ori $a2, $zero, 0xC
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    lh $a1, 0x16($s1)
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lw $v0, 0x0($v0)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sw $v0, 0x0($s3)
    addiu $v1, $s2, 0x1
    addu $s2, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    bne $v1, $zero, .L801B0D9C
     addu $a0, $s3, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0E7C
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x2($s1)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x8($s1)
    ori $v1, $zero, 0x8
    beq $v0, $v1, .L801B0E78
     addiu $v0, $zero, -0x1
    lh $v0, 0x6($s1)
    nop
    blez $v0, .L801B0E7C
     addiu $v0, $zero, -0x1
.L801B0E78:
    sh $v0, 0x0($s1)
.L801B0E7C:
    lw $ra, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_dia 801B0EA0 DrawDiamondFlashExplosion
# WHAT IT DOES: Draws one explosion among the targets and moves it on.
# HOW: An animated sprite, one picture for each frame; every second one on average has palette 64 instead of its own. The step loses an eighth in
#      each frame.
# Entry: nothing; the running drawing task holds place, step and, in stepC, whether it has the other palette. Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashExplosion, "ax", @progbits
.globl DrawDiamondFlashExplosion
DrawDiamondFlashExplosion:
    addiu $sp, $sp, -0x30
    ori $a1, $zero, 0x2800
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lhu $v1, 0x2($s0)
    lui $a0, %hi(D_801D6AD4)
    addiu $a0, $a0, %lo(D_801D6AD4)
    sh $v1, 0x0($a0)
    lh $v0, 0x16($s0)
    nop
    beq $v0, $zero, .L801B0F08
     ori $a2, $zero, 0xC
    ori $v0, $v1, 0x8000
    sh $v0, 0x0($a0)
    ori $v0, $zero, 0x40
    lui $at, %hi(D_801D6AD6)
    sh $v0, %lo(D_801D6AD6)($at)
.L801B0F08:
    addiu $a0, $a0, -0x8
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
    bne $v1, $zero, .L801B0FF0
     nop
    lh $v0, 0xC($s0)
    nop
    bgez $v0, .L801B0F50
     addu $v1, $v0, $zero
    addiu $v0, $v0, 0x7
.L801B0F50:
    sra $v0, $v0, 3
    lh $a0, 0xE($s0)
    subu $v0, $v1, $v0
    sh $v0, 0xC($s0)
    bgez $a0, .L801B0F6C
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0x7
.L801B0F6C:
    sra $v0, $a0, 3
    lh $v1, 0x10($s0)
    subu $v0, $a1, $v0
    sh $v0, 0xE($s0)
    bgez $v1, .L801B0F88
     addu $a0, $v1, $zero
    addiu $v1, $v1, 0x7
.L801B0F88:
    sra $v0, $v1, 3
    subu $v0, $a0, $v0
    sh $v0, 0x10($s0)
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801D6758)
    lw $v1, %lo(D_801D6758)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0FF0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0FF0:
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_dia 801B1004 DrawDiamondFlashRing
# WHAT IT DOES: Draws one ring that the ball of light leaves behind.
# HOW: It stands across the way to the targets, is not seen in its first three frames, gets smaller by 600 a frame and darker with a sine wave.
#      Ends after 20 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashRing, "ax", @progbits
.globl DrawDiamondFlashRing
DrawDiamondFlashRing:
    addiu $sp, $sp, -0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B113C
     nop
    lui $a0, %hi(diamond_flash_ring_turn)
    addiu $a0, $a0, %lo(diamond_flash_ring_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    lui $a0, %hi(diamond_flash_direction)
    addiu $a0, $a0, %lo(diamond_flash_direction)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x6000
    subu $v0, $v0, $v1
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    lui $v1, %hi(D_801D6AEA)
    addiu $v1, $v1, %lo(D_801D6AEA)
    addiu $a0, $v1, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
.L801B113C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1174
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1174
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1174:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_dia 801B118C DrawDiamondFlashWave
# WHAT IT DOES: Draws the wave the ball of light starts with.
# HOW: Two models across the way to the targets. They get narrower by 450 a frame and grow along the way for six frames, and get half dark. Ends
#      after 20 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawDiamondFlashWave, "ax", @progbits
.globl DrawDiamondFlashWave
DrawDiamondFlashWave:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(diamond_flash_wave_turn)
    addiu $a0, $a0, %lo(diamond_flash_wave_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $v1
    lui $a0, %hi(diamond_flash_direction)
    addiu $a0, $a0, %lo(diamond_flash_direction)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lh $v1, 0x2($s2)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    ori $v1, $zero, 0x6000
    subu $v1, $v1, $v0
    sw $v1, 0x58($sp)
    sw $v1, 0x50($sp)
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x7
    bne $v0, $zero, .L801B1220
     addiu $a0, $sp, 0x10
    ori $v1, $zero, 0x6
.L801B1220:
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal ScaleMatrix
     sw $v0, 0x54($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    lui $s0, %hi(D_801D6AFA)
    addiu $s0, $s0, %lo(D_801D6AFA)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    srl $v0, $v0, 1
    sh $v0, 0x0($s0)
    lui $v0, %hi(diamond_flash_wave_model)
    addiu $v0, $v0, %lo(diamond_flash_wave_model)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(diamond_flash_wave_model_2)
    addiu $v0, $v0, %lo(diamond_flash_wave_model_2)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $a3, %lo(diamond_flash_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    bne $v1, $zero, .L801B1358
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1358
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1358:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_dia 801B1374 RunDiamondFlashBall
# WHAT IT DOES: Draws the ball of light, moves it on and leaves a ring behind it in each frame.
# HOW: Three models that point to the targets and a sprite over them with two pictures by turns. Ends after 6 frames.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.RunDiamondFlashBall, "ax", @progbits
.globl RunDiamondFlashBall
RunDiamondFlashBall:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(diamond_flash_ball_turn)
    addiu $a0, $a0, %lo(diamond_flash_ball_turn)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a1, $sp, 0x10
    sw $s3, 0x64($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s2, $v0, $s3
    lui $a0, %hi(diamond_flash_direction)
    addiu $a0, $a0, %lo(diamond_flash_direction)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(diamond_flash_ball_scale)
    addiu $a1, $a1, %lo(diamond_flash_ball_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rcos
     addu $a0, $a0, $v0
    lui $s0, %hi(D_801D6B22)
    addiu $s0, $s0, %lo(D_801D6B22)
    addiu $s1, $s0, -0xA
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    srl $v0, $v0, 5
    sh $v0, 0x0($s0)
    lui $v0, %hi(diamond_flash_ball_model)
    addiu $v0, $v0, %lo(diamond_flash_ball_model)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(diamond_flash_ball_model_2)
    addiu $v0, $v0, %lo(diamond_flash_ball_model_2)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $a3, %lo(diamond_flash_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(diamond_flash_ball_model_3)
    addiu $v0, $v0, %lo(diamond_flash_ball_model_3)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $a3, %lo(diamond_flash_packet_pointer)($at)
    sw $v0, -0xA($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s2, 0x4
    ori $a1, $zero, 0x4000
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lh $v0, 0x2($s2)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    jal rsin
     addu $a0, $a0, $v0
    srl $v0, $v0, 5
    lui $v1, %hi(D_801D6B2C)
    addiu $v1, $v1, %lo(D_801D6B2C)
    addiu $a0, $v1, -0x4
    lui $a3, %hi(diamond_flash_packet_pointer)
    lw $a3, %lo(diamond_flash_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801D6B2E)
    sb $v0, %lo(D_801D6B2E)($at)
    lui $at, %hi(D_801D6B2D)
    sb $v0, %lo(D_801D6B2D)($at)
    sb $v0, 0x0($v1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lhu $v0, 0x2($s2)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D6B30)
    sh $v1, %lo(D_801D6B30)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(diamond_flash_packet_pointer)
    sw $v0, %lo(diamond_flash_packet_pointer)($at)
    bne $v1, $zero, .L801B1614
     nop
    lui $a0, %hi(DrawDiamondFlashRing)
    addiu $a0, $a0, %lo(DrawDiamondFlashRing)
    lhu $v0, 0x4($s2)
    lhu $v1, 0xC($s2)
    lhu $a1, 0xE($s2)
    lhu $a2, 0x10($s2)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x8($s2)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s2)
    jal StartEffectTask
     sh $v1, 0x8($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $v0, $v0, $s3
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s2)
    nop
    sh $v1, 0x6($v0)
    lhu $v1, 0x8($s2)
    nop
    sh $v1, 0x8($v0)
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x6
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1614
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B1614:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_dia 801B1634 FlashDiamondFlashScreen
# WHAT IT DOES: Lets the screen flash white.
# HOW: Adds a grey to the whole screen that goes up and down again with a sine wave. Ends after 30 frames.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.FlashDiamondFlashScreen, "ax", @progbits
.globl FlashDiamondFlashScreen
FlashDiamondFlashScreen:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 2
    sll $a0, $v0, 8
    subu $a0, $a0, $v0
    sll $a0, $a0, 4
    sra $a0, $a0, 16
    addu $a1, $a0, $zero
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B16C8
     ori $v1, $zero, 0x1E
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B16C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B16C8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_dia 801B16DC RunDiamondFlash
# WHAT IT DOES: Runs Diamond Flash frame by frame.
# HOW: Light gathers at the weapon from frame 0 on, with sparks until 19 and lines from 10 to 24. From 30 to 59 four shots a frame leave a circle
#      round the weapon's body for a circle round the targets, with explosions from 35 and smoke from 40 on. Frame 60 sends out the ball and its
#      wave, bursts follow every five frames. The screen flashes in 70; all targets are hit in 80. The task ends at 90.
# Entry: nothing; the running task holds the middle of the targets. Exit: nothing.
.section .text.RunDiamondFlash, "ax", @progbits
.globl RunDiamondFlash
RunDiamondFlash:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B22C8
     addu $s4, $v0, $s0
    lh $v0, 0x2($s4)
    nop
    bne $v0, $zero, .L801B17CC
     nop
    lui $a0, %hi(DrawDiamondFlashCharge)
    addiu $a0, $a0, %lo(DrawDiamondFlashCharge)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(diamond_flash_source)
    lhu $v1, %lo(diamond_flash_source)($v1)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lui $v0, %hi(D_801EEB62)
    lhu $v0, %lo(D_801EEB62)($v0)
    lui $v1, %hi(diamond_flash_attacker)
    lh $v1, %lo(diamond_flash_attacker)($v1)
    sh $v0, 0x6($s2)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    addu $a0, $a0, $v0
    lui $v1, %hi(D_801EEB64)
    lhu $v1, %lo(D_801EEB64)($v1)
    ori $v0, $zero, 0x28
    sh $v1, 0x8($s2)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetSoundPan
     nop
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x2A8
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B17CC:
    lhu $v0, 0x2($s4)
    nop
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B197C
     nop
    lui $a0, %hi(DrawDiamondFlashSpark)
    addiu $a0, $a0, %lo(DrawDiamondFlashSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(diamond_flash_source)
    lhu $v1, %lo(diamond_flash_source)($v1)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lui $v0, %hi(D_801EEB62)
    lhu $v0, %lo(D_801EEB62)($v0)
    lui $s0, 0x51EB
    sh $v0, 0x6($s2)
    lui $v0, %hi(D_801EEB64)
    lhu $v0, %lo(D_801EEB64)($v0)
    ori $s0, $s0, 0x851F
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0xFA0
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    jal func_80042BE0
     sh $v0, 0x14($sp)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x320
    jal func_80042BE0
     sh $v0, 0x18($sp)
    mult $v0, $s0
    addiu $a0, $sp, 0x18
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v1, $v0, 31
    sh $zero, 0x1C($sp)
    mfhi $a2
    sra $a2, $a2, 9
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x320
    jal RotMatrix
     sh $v0, 0x1A($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x4($s2)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x14($sp)
    lui $a0, 0x8888
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    lh $v1, 0x10($sp)
    ori $a0, $a0, 0x8889
    subu $v1, $zero, $v1
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s2)
    lh $v1, 0x12($sp)
    nop
    subu $v1, $zero, $v1
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s2)
    lh $v1, 0x14($sp)
    nop
    subu $v1, $zero, $v1
    mult $v1, $a0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s2)
.L801B197C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0xA
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B1A40
     nop
    addu $s3, $zero, $zero
.L801B1998:
    lui $a0, %hi(DrawDiamondFlashLine)
    addiu $a0, $a0, %lo(DrawDiamondFlashLine)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0xE($s2)
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x320
    jal func_80042BE0
     sh $v0, 0xC($s2)
    addu $a0, $v0, $zero
    bgez $a0, .L801B1A10
     addu $v1, $a0, $zero
    addiu $v1, $a0, 0xFFF
.L801B1A10:
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sra $v1, $v1, 12
    sll $v1, $v1, 12
    subu $v1, $a0, $v1
    sh $v1, 0x10($s2)
    ori $v1, $zero, 0x1F40
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B1998
     sh $v1, 0x1A($s2)
.L801B1A40:
    lhu $a0, 0x2($s4)
    nop
    addiu $v0, $a0, -0x3C
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B1ADC
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B1ADC
     nop
    lui $a0, %hi(DrawDiamondFlashBurst)
    addiu $a0, $a0, %lo(DrawDiamondFlashBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(diamond_flash_source)
    lhu $a0, %lo(diamond_flash_source)($a0)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lui $v0, %hi(D_801EEB62)
    lhu $v0, %lo(D_801EEB62)($v0)
    nop
    sh $v0, 0x6($s2)
    lui $v0, %hi(D_801EEB64)
    lhu $v0, %lo(D_801EEB64)($v0)
    nop
    sh $v0, 0x8($s2)
.L801B1ADC:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x1E
    bne $v1, $v0, .L801B1B44
     ori $v0, $zero, 0x29
    lui $v1, %hi(diamond_flash_attacker)
    lh $v1, %lo(diamond_flash_attacker)($v1)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x12E
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B1B44:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x1E
    sltiu $v0, $v0, 0x1E
    beq $v0, $zero, .L801B1D3C
     nop
    addu $s3, $zero, $zero
    lui $s5, %hi(diamond_flash_source)
    addiu $s5, $s5, %lo(diamond_flash_source)
.L801B1B68:
    lui $a0, %hi(DrawDiamondFlashShot)
    addiu $a0, $a0, %lo(DrawDiamondFlashShot)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    bgez $v0, .L801B1B98
     addu $s1, $v0, $zero
    addiu $s1, $v0, 0xFFF
.L801B1B98:
    sra $s1, $s1, 12
    sll $s1, $s1, 12
    subu $s1, $v0, $s1
    sll $s0, $s1, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lhu $v1, 0x0($s5)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x4($s2)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lhu $v1, 0x2($s5)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s2)
    lhu $v0, 0x4($s5)
    addu $a0, $s0, $zero
    jal rcos
     sh $v0, 0x8($s2)
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lhu $a1, 0x4($s4)
    sra $v1, $v1, 12
    sh $zero, 0x12($sp)
    addu $a1, $a1, $v1
    jal rsin
     sh $a1, 0x10($sp)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    sra $v1, $v1, 12
    lhu $a2, 0x8($s4)
    lhu $v0, 0x10($sp)
    subu $a2, $a2, $v1
    sh $a2, 0x14($sp)
    lhu $v1, 0x4($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x6($s2)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x8($s2)
    addu $a1, $a0, $zero
    subu $a2, $a2, $v0
    jal func_80039EF0
     sh $a2, 0x14($sp)
    lh $v1, 0x10($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 9
    sh $v0, 0xC($s2)
    lh $v1, 0x12($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 9
    sh $v0, 0xE($s2)
    lh $v1, 0x14($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 9
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addiu $a0, $s3, 0x1
    addu $s3, $a0, $zero
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x4
    sh $v0, 0x16($s2)
    bne $a0, $zero, .L801B1B68
     sh $s1, 0x14($s2)
.L801B1D3C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x23
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B1EF4
     nop
    addu $s3, $zero, $zero
.L801B1D58:
    lui $a0, %hi(DrawDiamondFlashExplosion)
    addiu $a0, $a0, %lo(DrawDiamondFlashExplosion)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    jal func_80042BE0
     sh $zero, 0x10($sp)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $a0, $v0, 31
    sh $zero, 0x14($sp)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x12($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1DDC
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B1DDC:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x400
    jal func_80042BE0
     sh $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1E00
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B1E00:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x1A($sp)
    jal RotMatrixYXZ
     sh $zero, 0x1C($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x4($s4)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s4)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s4)
    lhu $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    lh $v0, 0x10($sp)
    nop
    bgez $v0, .L801B1E80
     nop
    addiu $v0, $v0, 0x3
.L801B1E80:
    sra $v0, $v0, 2
    sh $v0, 0xC($s2)
    lh $v0, 0x12($sp)
    nop
    bgez $v0, .L801B1E9C
     nop
    addiu $v0, $v0, 0x3
.L801B1E9C:
    sra $v0, $v0, 2
    sh $v0, 0xE($s2)
    lh $v0, 0x14($sp)
    nop
    bgez $v0, .L801B1EB8
     nop
    addiu $v0, $v0, 0x3
.L801B1EB8:
    sra $v0, $v0, 2
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addiu $a0, $s3, 0x1
    addu $s3, $a0, $zero
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    bne $a0, $zero, .L801B1D58
     sh $v0, 0x16($s2)
.L801B1EF4:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x28
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B20B8
     addu $s3, $zero, $zero
.L801B1F0C:
    lui $a0, %hi(DrawDiamondFlashSmoke)
    addiu $a0, $a0, %lo(DrawDiamondFlashSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    jal func_80042BE0
     sh $zero, 0x10($sp)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x14($sp)
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x12($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F98
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B1F98:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x400
    jal func_80042BE0
     sh $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1FBC
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B1FBC:
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x1A($sp)
    jal RotMatrixYXZ
     sh $zero, 0x1C($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x4($s4)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s4)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s4)
    lhu $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s2)
    lh $v0, 0x10($sp)
    nop
    bgez $v0, .L801B203C
     nop
    addiu $v0, $v0, 0x3
.L801B203C:
    sra $v0, $v0, 2
    sh $v0, 0xC($s2)
    lh $v0, 0x12($sp)
    nop
    bgez $v0, .L801B2058
     nop
    addiu $v0, $v0, 0x3
.L801B2058:
    sra $v0, $v0, 2
    sh $v0, 0xE($s2)
    lh $v0, 0x14($sp)
    nop
    bgez $v0, .L801B2074
     nop
    addiu $v0, $v0, 0x3
.L801B2074:
    sra $v0, $v0, 2
    jal func_80042BE0
     sh $v0, 0x10($s2)
    addiu $a0, $s3, 0x1
    addu $s3, $a0, $zero
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s2)
    ori $v0, $zero, 0xC
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    bne $a0, $zero, .L801B1F0C
     sh $v0, 0x18($s2)
.L801B20B8:
    lh $s3, 0x2($s4)
    ori $v0, $zero, 0x3C
    bne $s3, $v0, .L801B21A8
     nop
    lui $a0, %hi(DrawDiamondFlashWave)
    addiu $a0, $a0, %lo(DrawDiamondFlashWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    lui $s1, %hi(diamond_flash_source)
    addiu $s1, $s1, %lo(diamond_flash_source)
    lhu $v1, 0x0($s1)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lui $v0, %hi(D_801EEB62)
    lhu $v0, %lo(D_801EEB62)($v0)
    nop
    sh $v0, 0x6($s2)
    lui $v0, %hi(D_801EEB64)
    lhu $v0, %lo(D_801EEB64)($v0)
    lui $a0, %hi(RunDiamondFlashBall)
    addiu $a0, $a0, %lo(RunDiamondFlashBall)
    jal StartEffectTask
     sh $v0, 0x8($s2)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lhu $v0, 0x0($s1)
    lui $a0, %hi(diamond_flash_direction)
    addiu $a0, $a0, %lo(diamond_flash_direction)
    sh $v0, 0x4($s2)
    lui $v0, %hi(D_801EEB62)
    lhu $v0, %lo(D_801EEB62)($v0)
    addiu $a1, $sp, 0x10
    sh $v0, 0x6($s2)
    lui $v0, %hi(D_801EEB64)
    lhu $v0, %lo(D_801EEB64)($v0)
    addiu $a2, $s2, 0xC
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0x4B0
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    jal ApplyMatrixSV
     sh $v0, 0x14($sp)
    lh $v0, 0x2($s4)
    nop
    bne $v0, $s3, .L801B21A8
     addiu $v0, $zero, -0x3E8
    lhu $v1, 0x4($s4)
    lui $at, %hi(D_801EEB6A)
    sh $v0, %lo(D_801EEB6A)($at)
    lui $at, %hi(diamond_flash_smoke_middle)
    sh $v1, %lo(diamond_flash_smoke_middle)($at)
    lhu $v1, 0x8($s4)
    ori $v0, $zero, 0x1
    lui $at, %hi(diamond_flash_smoke_parts)
    sh $v0, %lo(diamond_flash_smoke_parts)($at)
    lui $at, %hi(D_801EEB6C)
    sh $v1, %lo(D_801EEB6C)($at)
.L801B21A8:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801B222C
     ori $v0, $zero, 0x50
    lui $a0, %hi(FlashDiamondFlashScreen)
    addiu $a0, $a0, %lo(FlashDiamondFlashScreen)
    jal StartEffectTask
     nop
    lui $v1, %hi(diamond_flash_attacker)
    lh $v1, %lo(diamond_flash_attacker)($v1)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    lui $v0, %hi(D_80151E48)
    addiu $v0, $v0, %lo(D_80151E48)
    jal GetSoundPan
     addu $a0, $a0, $v0
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x176
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x50
.L801B222C:
    bne $v1, $v0, .L801B2298
     ori $v0, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $zero, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     addu $s3, $zero, $zero
.L801B2254:
    lui $v1, %hi(diamond_flash_targets)
    lh $v1, %lo(diamond_flash_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B2280
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B2280:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B2254
     nop
.L801B2298:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x5A
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B22C8
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B22C8:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_dia 801B22F0 StartDiamondFlash
# WHAT IT DOES: Starts Diamond Flash.
# HOW: Starts the task of the packet buffer and the timetable and loads the textures. Keeps the place of the weapon's body part the light gathers at,
#      and as a matrix the way from there to 800 over the middle of the targets. The stage gets nearly black in 20 frames.
# Entry: the targets as bits, the attacker. Exit: targets, attacker, place and way in globals.
.section .text.StartDiamondFlash, "ax", @progbits
.globl StartDiamondFlash
StartDiamondFlash:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(DiamondFlashPacketBufferTask)
    addiu $a0, $a0, %lo(DiamondFlashPacketBufferTask)
    sw $ra, 0x24($sp)
    jal StartEffectTask
     sw $s1, 0x1C($sp)
    lui $a0, %hi(diamond_flash_textures)
    addiu $a0, $a0, %lo(diamond_flash_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunDiamondFlash)
    addiu $a0, $a0, %lo(RunDiamondFlash)
    lui $at, %hi(diamond_flash_attacker)
    sh $s0, %lo(diamond_flash_attacker)($at)
    lui $at, %hi(diamond_flash_targets)
    sh $s2, %lo(diamond_flash_targets)($at)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $s1, %hi(diamond_flash_source)
    addiu $s1, $s1, %lo(diamond_flash_source)
    sh $a0, 0x1E($s0)
    lui $at, %hi(D_80151D14)
    addiu $at, $at, %lo(D_80151D14)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    addu $a0, $s2, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    lhu $v0, 0x4($s0)
    lhu $v1, 0x0($s1)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801EEB62)
    lhu $v0, %lo(D_801EEB62)($v0)
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, 0x320
    subu $v1, $v1, $v0
    sh $v1, 0x12($sp)
    lhu $v0, 0x8($s0)
    lui $v1, %hi(D_801EEB64)
    lhu $v1, %lo(D_801EEB64)($v1)
    lui $a1, %hi(diamond_flash_direction)
    addiu $a1, $a1, %lo(diamond_flash_direction)
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x14($sp)
    ori $a0, $zero, 0xE00
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
