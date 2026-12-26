# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_grenade 801B0028 DrawGrenadeBombFireball
# WHAT IT DOES: Draws the fireball.
# HOW: Two models at one size and a third at a size of its own, all growing with the frames and turning. After 10 frames they go to
#      black in 10. The size is kept for the smoke.
# Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
.section .text.DrawGrenadeBombFireball, "ax", @progbits
.globl DrawGrenadeBombFireball
DrawGrenadeBombFireball:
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
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0090
     lui $s1, %hi(D_1F80001C)
    lui $at, %hi(D_801D4E1A)
    sh $zero, %lo(D_801D4E1A)($at)
    lui $at, %hi(D_801D4E0A)
    sh $zero, %lo(D_801D4E0A)($at)
    lui $at, %hi(D_801D4DFA)
    sh $zero, %lo(D_801D4DFA)($at)
    j .L801B00E8
     addiu $a0, $s0, 0xC
.L801B0090:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B00DC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D4E1A)
    sh $v0, %lo(D_801D4E1A)($at)
    lui $at, %hi(D_801D4E0A)
    sh $v0, %lo(D_801D4E0A)($at)
    lui $at, %hi(D_801D4DFA)
    sh $v0, %lo(D_801D4DFA)($at)
    j .L801B00E8
     addiu $a0, $s0, 0xC
.L801B00DC:
    addiu $v0, $zero, -0x1
    j .L801B0248
     sh $v0, 0x0($s0)
.L801B00E8:
    jal RotMatrix
     addu $a1, $s1, $zero
    lh $v0, 0x4($s0)
    nop
    sw $v0, %lo(D_1F800014)($s1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, %lo(D_1F800018)($s1)
    lh $v0, 0x8($s0)
    lui $a0, 0x6666
    sw $v0, %lo(D_1F80001C)($s1)
    lh $v1, 0x2($s0)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 9
    mult $v1, $a0
    addu $a1, $s2, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    sw $v0, 0x0($a1)
    lui $at, %hi(grenade_fireball_size)
    sw $v0, %lo(grenade_fireball_size)($at)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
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
    lui $a0, %hi(grenade_fireball_request_1)
    addiu $a0, $a0, %lo(grenade_fireball_request_1)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(grenade_packet_pointer)
    lw $a3, %lo(grenade_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a0, %hi(grenade_fireball_request_2)
    addiu $a0, $a0, %lo(grenade_fireball_request_2)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addu $a3, $v0, $zero
    lui $at, %hi(grenade_packet_pointer)
    sw $a3, %lo(grenade_packet_pointer)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $a1, %hi(grenade_fireball_third_scale)
    addiu $a1, $a1, %lo(grenade_fireball_third_scale)
    lui $at, %hi(grenade_packet_pointer)
    sw $v0, %lo(grenade_packet_pointer)($at)
    jal ScaleMatrix
     addu $a0, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(grenade_fireball_request_3)
    addiu $a0, $a0, %lo(grenade_fireball_request_3)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(grenade_packet_pointer)
    lw $a3, %lo(grenade_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(grenade_packet_pointer)
    sw $v0, %lo(grenade_packet_pointer)($at)
    bne $v1, $zero, .L801B0248
     nop
    lhu $v0, 0x2($s0)
    lhu $v1, 0xE($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, -0x40
    sh $v0, 0x2($s0)
    sh $v1, 0xE($s0)
.L801B0248:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_grenade 801B0264 DrawGrenadeBombGlow
# WHAT IT DOES: Draws the glow round the fireball.
# HOW: A model that grows with the frames. It is half way to the far colour for 10 frames and goes there in 10 more.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawGrenadeBombGlow, "ax", @progbits
.globl DrawGrenadeBombGlow
DrawGrenadeBombGlow:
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
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B02B4
     lui $s1, 0x1F80
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801D4E3A)
    sh $v0, %lo(D_801D4E3A)($at)
    j .L801B0300
     lui $v0, 0x6666
.L801B02B4:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B02F4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 11
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_801D4E3A)
    sh $v0, %lo(D_801D4E3A)($at)
    j .L801B0300
     lui $v0, 0x6666
.L801B02F4:
    addiu $v0, $zero, -0x1
    j .L801B03D4
     sh $v0, 0x0($s0)
.L801B0300:
    lh $v1, 0x2($s0)
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 10
    mult $v1, $v0
    lui $a1, %hi(grenade_glow_matrix)
    addiu $a1, $a1, %lo(grenade_glow_matrix)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D4E50)
    sh $v0, %lo(D_801D4E50)($at)
    lui $at, %hi(D_801D4E48)
    sh $v0, %lo(D_801D4E48)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0x4($s0)
    nop
    lui $at, %hi(D_801D4E54)
    sw $v0, %lo(D_801D4E54)($at)
    lh $v0, 0x6($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801D4E58)
    sw $v0, %lo(D_801D4E58)($at)
    lh $v0, 0x8($s0)
    nop
    lui $at, %hi(D_801D4E5C)
    sw $v0, %lo(D_801D4E5C)($at)
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(grenade_glow_request)
    addiu $a0, $a0, %lo(grenade_glow_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(grenade_packet_pointer)
    lw $a3, %lo(grenade_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(grenade_packet_pointer)
    sw $v0, %lo(grenade_packet_pointer)($at)
    bne $v1, $zero, .L801B03D4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B03D4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_grenade 801B03EC DrawGrenadeBombSplinter
# WHAT IT DOES: Moves, turns and draws one splinter.
# HOW: A flat picture that turns about all three axes. It loses a sixteenth of its speed in every frame and falls. It is bright for 10 frames
#      and goes in 5.
# Entry: nothing; the running task is a SplinterTask. Exit: the packet pointer moves on.
.section .text.DrawGrenadeBombSplinter, "ax", @progbits
.globl DrawGrenadeBombSplinter
DrawGrenadeBombSplinter:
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
    sw $ra, 0x1C($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0454
     lui $a0, %hi(D_1F800004)
    lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801D4E64)
    sw $v0, %lo(D_801D4E64)($at)
    j .L801B04C0
     nop
.L801B0454:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B04B4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x2E
    sra $v1, $v1, 31
    lui $at, %hi(D_801D4E67)
    sb $v0, %lo(D_801D4E67)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801D4E66)
    sb $v0, %lo(D_801D4E66)($at)
    lui $at, %hi(D_801D4E65)
    sb $v0, %lo(D_801D4E65)($at)
    lui $at, %hi(D_801D4E64)
    sb $v0, %lo(D_801D4E64)($at)
    j .L801B04C0
     nop
.L801B04B4:
    addiu $v0, $zero, -0x1
    j .L801B0648
     sh $v0, 0x0($s0)
.L801B04C0:
    lbu $v0, 0x14($s0)
    nop
    sll $v0, $v0, 4
    sh $v0, %lo(D_1F800000)($a0)
    lbu $v0, 0x15($s0)
    nop
    sll $v0, $v0, 4
    sh $v0, %lo(D_1F800002)($a0)
    lbu $v0, 0x16($s0)
    addu $a1, $s1, $zero
    sll $v0, $v0, 4
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800004)($a0)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x14($s1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x18($s1)
    lh $v0, 0x8($s0)
    addu $a0, $s1, $zero
    sw $v0, 0x1C($s1)
    lh $v0, 0x1C($s0)
    addu $a1, $s2, $zero
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v1, %hi(D_801D4E68)
    addiu $v1, $v1, %lo(D_801D4E68)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x0($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(grenade_packet_pointer)
    lw $a3, %lo(grenade_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(grenade_packet_pointer)
    sw $v0, %lo(grenade_packet_pointer)($at)
    bne $v1, $zero, .L801B0648
     nop
    lhu $v0, 0x2($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x4($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lbu $a1, 0x1A($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0xE($s0)
    lbu $a0, 0x18($s0)
    sra $v0, $v0, 4
    sh $v0, 0xC($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    lh $v1, 0x10($s0)
    addiu $v0, $v0, 0x32
    sh $v0, 0xE($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lbu $v1, 0x14($s0)
    sra $v0, $v0, 4
    sh $v0, 0x10($s0)
    lbu $v0, 0x15($s0)
    addu $v1, $v1, $a0
    lbu $a0, 0x19($s0)
    sb $v1, 0x14($s0)
    lbu $v1, 0x16($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sb $v0, 0x15($s0)
    sb $v1, 0x16($s0)
.L801B0648:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_grenade 801B0664 StartGrenadeBombSplinters
# WHAT IT DOES: Starts the splinters.
# HOW: Seven in each of six frames. Each flies up at 500 to 999, tilted to a chance side by at most 67 degrees, and has its own turning, size and
#      look.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.StartGrenadeBombSplinters, "ax", @progbits
.globl StartGrenadeBombSplinters
StartGrenadeBombSplinters:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B085C
     addu $s3, $v0, $v1
    lui $s1, %hi(D_1F800002)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x8
    addu $s2, $zero, $zero
.L801B06B4:
    lui $a0, %hi(DrawGrenadeBombSplinter)
    addiu $a0, $a0, %lo(DrawGrenadeBombSplinter)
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
    jal func_80042BE0
     sh $zero, %lo(D_1F800000)($s1)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, %lo(D_1F800002)($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addu $a0, $s1, $zero
    addu $a1, $s4, $zero
    sra $v1, $v0, 31
    mfhi $a2
    sra $a2, $a2, 8
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x300
    jal RotMatrixYXZ
     sh $v0, %lo(D_1F800004)($s1)
    jal func_80042BE0
     sh $zero, %lo(D_1F800000)($s1)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s4, $zero
    addu $a1, $s1, $zero
    sra $v1, $v0, 31
    sh $zero, %lo(D_1F800004)($s1)
    mfhi $a2
    sra $a2, $a2, 5
    subu $a2, $a2, $v1
    sll $v1, $a2, 5
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    subu $v0, $zero, $v0
    addiu $a2, $s0, 0xC
    jal ApplyMatrixSV
     sh $v0, %lo(D_1F800002)($s1)
    sb $zero, 0x16($s0)
    sb $zero, 0x15($s0)
    jal func_80042BE0
     sb $zero, 0x14($s0)
    addiu $v0, $v0, -0x80
    jal func_80042BE0
     sb $v0, 0x18($s0)
    addiu $v0, $v0, -0x80
    jal func_80042BE0
     sb $v0, 0x19($s0)
    addiu $v0, $v0, -0x80
    jal func_80042BE0
     sb $v0, 0x1A($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B07E8
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0xFFF
.L801B07E8:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    jal func_80042BE0
     sh $v0, 0x1C($s0)
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    slti $v0, $s2, 0x7
    bne $v0, $zero, .L801B06B4
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B085C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B085C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_grenade 801B0880 DrawGrenadeBombSmoke
# WHAT IT DOES: Draws one cloud of smoke.
# HOW: It lies on the edge of the fireball, so the ball's size takes it outwards. It shows its pictures once.
# Entry: nothing; the running task has the place, the way to the edge in step and the size in target. Exit: the packet pointer moves on.
.section .text.DrawGrenadeBombSmoke, "ax", @progbits
.globl DrawGrenadeBombSmoke
DrawGrenadeBombSmoke:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(grenade_fireball_size)
    lw $a0, %lo(grenade_fireball_size)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0xC($s0)
    nop
    mult $v0, $a0
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800000)
    sh $v1, %lo(D_1F800000)($at)
    lhu $v0, 0x6($s0)
    nop
    lui $at, %hi(D_1F800002)
    sh $v0, %lo(D_1F800002)($at)
    lh $v0, 0x10($s0)
    nop
    mult $v0, $a0
    addu $a2, $zero, $zero
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F800004)
    sh $v1, %lo(D_1F800004)($at)
    lh $a1, 0x1C($s0)
    jal PlaceScaledBillboard
     lui $a0, 0x1F80
    lui $v1, %hi(D_801D4E74)
    addiu $v1, $v1, %lo(D_801D4E74)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(grenade_packet_pointer)
    lw $a3, %lo(grenade_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(grenade_packet_pointer)
    sw $v0, %lo(grenade_packet_pointer)($at)
    bne $v1, $zero, .L801B098C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(grenade_smoke_frames)
    lbu $v1, %lo(grenade_smoke_frames)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B098C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B098C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_grenade 801B09A0 StartGrenadeBombSmoke
# WHAT IT DOES: Starts the clouds of smoke.
# HOW: Four at chance places on the fireball's edge in each of 15 frames, each with a size of its own.
# Entry: nothing; the running task has the place. Exit: nothing.
.section .text.StartGrenadeBombSmoke, "ax", @progbits
.globl StartGrenadeBombSmoke
StartGrenadeBombSmoke:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0ADC
     addu $s3, $v0, $v1
    addu $s2, $zero, $zero
.L801B09E0:
    lui $a0, %hi(DrawGrenadeBombSmoke)
    addiu $a0, $a0, %lo(DrawGrenadeBombSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042BE0
     nop
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    srl $v0, $v0, 8
    sh $v0, 0xC($s1)
    jal rcos
     sh $zero, 0xE($s1)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    srl $v0, $v0, 8
    jal func_80042BE0
     sh $v0, 0x10($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0A94
     addiu $s2, $s2, 0x1
    addiu $v0, $v1, 0x7FF
.L801B0A94:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x1C($s1)
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B09E0
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0ADC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0ADC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_grenade 801B0AFC DrawGrenadeBombWave
# WHAT IT DOES: Draws the wave that goes out over the ground.
# HOW: A model that grows to twice its size in 10 frames and goes to black meanwhile.
# Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
.section .text.DrawGrenadeBombWave, "ax", @progbits
.globl DrawGrenadeBombWave
DrawGrenadeBombWave:
    addiu $sp, $sp, -0x20
    lui $a0, 0x6666
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $s0, %hi(D_801D4E82)
    addiu $s0, $s0, %lo(D_801D4E82)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x0($s0)
    lh $v1, 0x2($s1)
    nop
    sll $v1, $v1, 13
    mult $v1, $a0
    lui $a1, %hi(grenade_wave_matrix)
    addiu $a1, $a1, %lo(grenade_wave_matrix)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D4E98)
    sh $v0, %lo(D_801D4E98)($at)
    lui $at, %hi(D_801D4E90)
    sh $v0, %lo(D_801D4E90)($at)
    sh $v0, 0x0($a1)
    lh $v0, 0x4($s1)
    nop
    lui $at, %hi(D_801D4E9C)
    sw $v0, %lo(D_801D4E9C)($at)
    lh $v0, 0x6($s1)
    nop
    lui $at, %hi(D_801D4EA0)
    sw $v0, %lo(D_801D4EA0)($at)
    lh $v0, 0x8($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801D4EA4)
    sw $v0, %lo(D_801D4EA4)($at)
    jal CompMatrix
     lui $a2, 0x1F80
    jal SetRotMatrix
     lui $a0, 0x1F80
    jal SetTransMatrix
     lui $a0, 0x1F80
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(grenade_packet_pointer)
    lw $a3, %lo(grenade_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(grenade_packet_pointer)
    sw $v0, %lo(grenade_packet_pointer)($at)
    bne $v1, $zero, .L801B0C4C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0C4C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0C4C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_grenade 801B0C64 RunGrenadeBomb
# WHAT IT DOES: Runs Grenade Bomb frame by frame.
# HOW: Waits 40 frames for the attacker, then makes the screen white for one frame with the sound and the wave. Frame 43 brings the fireball, its
#      glow, the splinters and the smoke. Frame 65 tells the battle of the hit on each target, stops its movement and ends the task.
# Entry: nothing; the running task has the middle of the targets. Exit: nothing.
.section .text.RunGrenadeBomb, "ax", @progbits
.globl RunGrenadeBomb
RunGrenadeBomb:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0EE0
     addu $s2, $v0, $s3
    lh $v0, 0x2($s2)
    ori $s0, $zero, 0x28
    bne $v0, $s0, .L801B0CD0
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    jal GetSoundPan
     addiu $a0, $s2, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xFA
.L801B0CD0:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x29
    bne $v1, $v0, .L801B0CE8
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x3
.L801B0CE8:
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B0D30
     nop
    lui $a0, %hi(DrawGrenadeBombWave)
    addiu $a0, $a0, %lo(DrawGrenadeBombWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
.L801B0D30:
    lh $s1, 0x2($s2)
    ori $v0, $zero, 0x2B
    bne $s1, $v0, .L801B0E5C
     nop
    lui $a0, %hi(DrawGrenadeBombFireball)
    addiu $a0, $a0, %lo(DrawGrenadeBombFireball)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    sh $zero, 0xC($a2)
    sh $zero, 0xE($a2)
    sh $zero, 0x10($a2)
    lh $s0, 0x2($s2)
    nop
    bne $s0, $s1, .L801B0E5C
     nop
    lui $a0, %hi(DrawGrenadeBombGlow)
    addiu $a0, $a0, %lo(DrawGrenadeBombGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lh $s1, 0x2($s2)
    nop
    bne $s1, $s0, .L801B0E5C
     nop
    lui $a0, %hi(StartGrenadeBombSplinters)
    addiu $a0, $a0, %lo(StartGrenadeBombSplinters)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s1, .L801B0E5C
     nop
    lui $a0, %hi(StartGrenadeBombSmoke)
    addiu $a0, $a0, %lo(StartGrenadeBombSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
.L801B0E5C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x41
    bne $v1, $v0, .L801B0ED0
     nop
    addu $s0, $zero, $zero
    ori $s3, $zero, 0x3
    addu $s1, $zero, $zero
.L801B0E78:
    lui $v0, %hi(grenade_targets)
    lw $v0, %lo(grenade_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0EAC
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
    lui $at, %hi(D_8015162F)
    addiu $at, $at, %lo(D_8015162F)
    addu $at, $at, $s1
    sb $s3, 0x0($at)
.L801B0EAC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B0E78
     addiu $s1, $s1, 0x74
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x41
    bne $v1, $v0, .L801B0ED0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0ED0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0EE0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_grenade 801B0F60 StartGrenadeBomb
# WHAT IT DOES: Starts Grenade Bomb.
# HOW: Brings its textures to the video memory, starts the task that hands out the packet buffers and the timetable, which gets the middle of the
#      targets.
# Entry: the targets as bits. Exit: nothing.
.section .text.StartGrenadeBomb, "ax", @progbits
.globl StartGrenadeBomb
StartGrenadeBomb:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(grenade_bomb_textures)
    addiu $a0, $a0, %lo(grenade_bomb_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(GrenadeBombPacketBufferTask)
    addiu $a0, $a0, %lo(GrenadeBombPacketBufferTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunGrenadeBomb)
    addiu $a0, $a0, %lo(RunGrenadeBomb)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $a1, %hi(D_80162D78)
    addiu $a1, $a1, %lo(D_80162D78)
    lui $at, %hi(grenade_targets)
    sw $s0, %lo(grenade_targets)($at)
    jal GetTargetsCentre
     addu $a1, $v0, $a1
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
