# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sdust 801B1424 StardustRaySteadySpinningStarsTask
# WHAT IT DOES: Lets spinning stars fall at a steady speed. Nothing known reaches it.
# HOW: Each star is a sprite turned about the line to the camera, bright for 16 frames and then darker. It ends at the ground or after 31 frames.
#      For 25 frames new ones come, 6 in a frame at first and 3 later. Every second one spins the other way.
# Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
.section .text.StardustRaySteadySpinningStarsTask, "ax", @progbits
.globl StardustRaySteadySpinningStarsTask
StardustRaySteadySpinningStarsTask:
    addiu $sp, $sp, -0x40
    sw $s4, 0x28($sp)
    lui $s4, %hi(D_1F800180)
    sw $s3, 0x24($sp)
    lui $s3, %hi(D_801B95CC)
    addiu $s3, $s3, %lo(D_801B95CC)
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x160
    sw $s1, 0x1C($sp)
    lui $s1, %hi(D_801E26E6)
    addiu $s1, $s1, %lo(D_801E26E6)
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    lui $at, %hi(D_1F8000D0)
    sh $zero, %lo(D_1F8000D0)($at)
    lui $at, %hi(D_1F8000D2)
    sh $zero, %lo(D_1F8000D2)($at)
    lui $at, %hi(D_1F8000D4)
    sh $zero, %lo(D_1F8000D4)($at)
    sll $v1, $v1, 5
    addu $s5, $v1, $v0
.L801B149C:
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B16F4
     nop
    lh $v0, 0x0($s1)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B14F0
     ori $v0, $zero, 0x80
    lbu $v0, 0x0($s1)
    addiu $v1, $zero, -0x80
    addiu $v0, $v0, -0x10
    sll $v0, $v0, 3
    subu $v1, $v1, $v0
    sb $v1, 0x2($s3)
    sb $v1, 0x1($s3)
    j .L801B14FC
     sb $v1, 0x0($s3)
.L801B14F0:
    sb $v0, 0x2($s3)
    sb $v0, 0x1($s3)
    sb $v0, 0x0($s3)
.L801B14FC:
    addiu $a0, $s4, %lo(D_1F8000D0)
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $a1, $s2, $zero
    jal RotMatrix
     sh $v0, %lo(D_1F8000D4)($s4)
    addu $a0, $s2, $zero
    lui $at, %hi(D_801E26FA)
    addiu $at, $at, %lo(D_801E26FA)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    addiu $a1, $s4, %lo(D_1F800180)
    sw $v0, %lo(D_1F800188)($s4)
    sw $v0, %lo(D_1F800184)($s4)
    jal ScaleMatrix
     sw $v0, %lo(D_1F800180)($s4)
    lui $a0, %hi(D_801E26E8)
    addiu $a0, $a0, %lo(D_801E26E8)
    addu $a0, $s0, $a0
    lui $at, %hi(D_801E26FA)
    addiu $at, $at, %lo(D_801E26FA)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    addu $a2, $s2, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 19
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s2, $zero
    jal SetTransMatrix
     addu $a0, $s2, $zero
    lui $a0, %hi(stardust_ray_steady_spinning_star_request)
    addiu $a0, $a0, %lo(stardust_ray_steady_spinning_star_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $v0, %lo(stardust_ray_packet_pointer)($at)
    bne $v1, $zero, .L801B16F4
     nop
    lui $at, %hi(D_801E26E8)
    addiu $at, $at, %lo(D_801E26E8)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E26F0)
    addiu $at, $at, %lo(D_801E26F0)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E26F2)
    addiu $at, $at, %lo(D_801E26F2)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E26F4)
    addiu $at, $at, %lo(D_801E26F4)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E26E8)
    addiu $at, $at, %lo(D_801E26E8)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E26EA)
    addiu $at, $at, %lo(D_801E26EA)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E26EC)
    addiu $at, $at, %lo(D_801E26EC)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_801E26EA)
    addiu $at, $at, %lo(D_801E26EA)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E26EC)
    addiu $at, $at, %lo(D_801E26EC)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801E26F8)
    addiu $at, $at, %lo(D_801E26F8)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E26EA)
    addiu $at, $at, %lo(D_801E26EA)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    bgtz $a0, .L801B16C8
     nop
    lui $at, %hi(D_801E26E6)
    addiu $at, $at, %lo(D_801E26E6)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801B16D8
     nop
.L801B16C8:
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
.L801B16D8:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801E26E6)
    addiu $at, $at, %lo(D_801E26E6)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B16F4:
    addiu $s1, $s1, 0x18
    lui $v0, %hi(D_801E3226)
    addiu $v0, $v0, %lo(D_801E3226)
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B149C
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1AAC
     nop
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B1738
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B1738:
    lhu $v0, 0x2($s5)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x19
    beq $v0, $zero, .L801B1A9C
     sra $v0, $v1, 17
    ori $v1, $zero, 0x6
    subu $s4, $v1, $v0
    slti $v0, $s4, 0x3
    beq $v0, $zero, .L801B176C
     addu $s3, $zero, $zero
    ori $s4, $zero, 0x3
.L801B176C:
    blez $s4, .L801B1A9C
     ori $s7, $zero, 0x10E0
    lui $s6, 0x94F
    ori $s6, $s6, 0x2095
    addu $v1, $zero, $zero
.L801B1780:
    addu $a0, $zero, $zero
.L801B1784:
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B17B4
     slti $v0, $v1, 0x78
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x78
    bne $v0, $zero, .L801B1784
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x78
.L801B17B4:
    beq $v0, $zero, .L801B1A9C
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(stardust_ray_spinning_stars)
    addiu $at, $at, %lo(stardust_ray_spinning_stars)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E26E6)
    addiu $at, $at, %lo(D_801E26E6)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1800
     nop
    addiu $v0, $v1, 0xFFF
.L801B1800:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042DA8
     subu $s0, $v1, $v0
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0x50
    mult $v0, $s1
    lhu $v1, 0x4($s5)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E26E8)
    addiu $at, $at, %lo(D_801E26E8)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    lhu $v0, 0x6($s5)
    nop
    addu $v0, $v0, $s1
    lui $at, %hi(D_801E26EA)
    addiu $at, $at, %lo(D_801E26EA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    lhu $v1, 0x8($s5)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E26EC)
    addiu $at, $at, %lo(D_801E26EC)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s6
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0x5A
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E26F0)
    addiu $at, $at, %lo(D_801E26F0)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x6060
    ori $v1, $v1, 0x6061
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $a1, $v1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x82
    lui $at, %hi(D_801E26F2)
    addiu $at, $at, %lo(D_801E26F2)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    lui $v0, %hi(stardust_ray_random_index)
    lw $v0, %lo(stardust_ray_random_index)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0xFF
    lui $at, %hi(stardust_ray_random_index)
    sw $v0, %lo(stardust_ray_random_index)($at)
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E26F4)
    addiu $at, $at, %lo(D_801E26F4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s6
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801E26F6)
    addiu $at, $at, %lo(D_801E26F6)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    addiu $v0, $v0, 0x96
    lui $at, %hi(D_801E26F8)
    addiu $at, $at, %lo(D_801E26F8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1A30
     subu $v0, $zero, $v0
    lui $at, %hi(D_801E26F8)
    addiu $at, $at, %lo(D_801E26F8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
.L801B1A30:
    jal func_80042DA8
     addiu $s3, $s3, 0x1
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    lh $a0, 0x2($s5)
    subu $v0, $v0, $v1
    sll $a0, $a0, 2
    addiu $a0, $a0, -0x800
    subu $s0, $v0, $a0
    mult $s7, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E26FA)
    addiu $at, $at, %lo(D_801E26FA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slt $v0, $s3, $s4
    bne $v0, $zero, .L801B1780
     addu $v1, $zero, $zero
.L801B1A9C:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B1AAC:
    lw $ra, 0x38($sp)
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

# @routine m_sdust 801B2250 StardustRaySteadyPlainStarsTask
# WHAT IT DOES: Lets stars that do not spin fall at a steady speed. Nothing known reaches it.
# HOW: As the spinning ones, but they face the camera, darken from the start and have sizes that do not depend on the time.
# Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
.section .text.StardustRaySteadyPlainStarsTask, "ax", @progbits
.globl StardustRaySteadyPlainStarsTask
StardustRaySteadyPlainStarsTask:
    addiu $sp, $sp, -0x40
    sw $s2, 0x20($sp)
    lui $s2, %hi(D_801B95E4)
    addiu $s2, $s2, %lo(D_801B95E4)
    sw $s1, 0x1C($sp)
    lui $s1, %hi(D_801E3226)
    addiu $s1, $s1, %lo(D_801E3226)
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B22A4:
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B2434
     addiu $v0, $zero, -0x80
    lbu $v1, 0x0($s1)
    lui $a0, %hi(D_801E3228)
    addiu $a0, $a0, %lo(D_801E3228)
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    sb $v0, 0x2($s2)
    sb $v0, 0x1($s2)
    sb $v0, 0x0($s2)
    lui $at, %hi(D_801E323A)
    addiu $at, $at, %lo(D_801E323A)
    addu $at, $at, $s0
    lhu $a2, 0x0($at)
    addu $a0, $s0, $a0
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s2, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(stardust_ray_packet_pointer)
    lw $a3, %lo(stardust_ray_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(stardust_ray_packet_pointer)
    sw $v0, %lo(stardust_ray_packet_pointer)($at)
    bne $v1, $zero, .L801B2434
     nop
    lui $at, %hi(D_801E3228)
    addiu $at, $at, %lo(D_801E3228)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801E3230)
    addiu $at, $at, %lo(D_801E3230)
    addu $at, $at, $s0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801E322A)
    addiu $at, $at, %lo(D_801E322A)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E3232)
    addiu $at, $at, %lo(D_801E3232)
    addu $at, $at, $s0
    lhu $a1, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_801E3228)
    addiu $at, $at, %lo(D_801E3228)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E322C)
    addiu $at, $at, %lo(D_801E322C)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_801E322A)
    addiu $at, $at, %lo(D_801E322A)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801E3234)
    addiu $at, $at, %lo(D_801E3234)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801E322A)
    addiu $at, $at, %lo(D_801E322A)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_801E322C)
    addiu $at, $at, %lo(D_801E322C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    bgtz $a0, .L801B2408
     nop
    lh $v0, 0x0($s1)
    nop
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L801B2418
     nop
.L801B2408:
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
.L801B2418:
    lhu $v0, 0x0($s1)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801E3226)
    addiu $at, $at, %lo(D_801E3226)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B2434:
    addiu $s1, $s1, 0x18
    lui $v0, %hi(D_801E3D66)
    addiu $v0, $v0, %lo(D_801E3D66)
    slt $v0, $s1, $v0
    bne $v0, $zero, .L801B22A4
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B273C
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B2478
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B2478:
    lhu $v0, 0x2($s4)
    nop
    sll $v1, $v0, 16
    sra $v0, $v1, 16
    slti $v0, $v0, 0x19
    beq $v0, $zero, .L801B272C
     sra $v0, $v1, 17
    ori $v1, $zero, 0x6
    subu $s5, $v1, $v0
    slti $v0, $s5, 0x3
    beq $v0, $zero, .L801B24AC
     addu $s3, $zero, $zero
    ori $s5, $zero, 0x3
.L801B24AC:
    blez $s5, .L801B272C
     ori $s7, $zero, 0x1400
    lui $s6, 0xB60B
    ori $s6, $s6, 0x60B7
    addu $v1, $zero, $zero
.L801B24C0:
    addu $a0, $zero, $zero
.L801B24C4:
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B24F4
     slti $v0, $v1, 0x78
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x78
    bne $v0, $zero, .L801B24C4
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x78
.L801B24F4:
    beq $v0, $zero, .L801B272C
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(stardust_ray_plain_stars)
    addiu $at, $at, %lo(stardust_ray_plain_stars)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801E3226)
    addiu $at, $at, %lo(D_801E3226)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B2540
     nop
    addiu $v0, $v1, 0xFFF
.L801B2540:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042DA8
     subu $s0, $v1, $v0
    mult $v0, $s6
    addu $a0, $s0, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0x50
    mult $v0, $s1
    lhu $v1, 0x4($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E3228)
    addiu $at, $at, %lo(D_801E3228)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    lhu $v0, 0x6($s4)
    nop
    addu $v0, $v0, $s1
    lui $at, %hi(D_801E322A)
    addiu $at, $at, %lo(D_801E322A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    lhu $v1, 0x8($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801E322C)
    addiu $at, $at, %lo(D_801E322C)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    jal func_80042DA8
     addiu $s3, $s3, 0x1
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0x5A
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E3230)
    addiu $at, $at, %lo(D_801E3230)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s6
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x78
    lui $at, %hi(D_801E3232)
    addiu $at, $at, %lo(D_801E3232)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E3234)
    addiu $at, $at, %lo(D_801E3234)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0xA00
    mult $s7, $s0
    mflo $v0
    sra $v0, $v0, 12
    lui $at, %hi(D_801E323A)
    addiu $at, $at, %lo(D_801E323A)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801B24C0
     addu $v1, $zero, $zero
.L801B272C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B273C:
    lw $ra, 0x38($sp)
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
