# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B4798 RunHadesFlame
# WHAT IT DOES: A task that burns one flame with its glow.
# HOW: The flame stands 2600 from the middle at an angle of its own. It is the same sprite twice, half a turn of its
#      pictures apart, each mirrored by chance whenever it begins again. Both are brought nearer to the camera. The glow is a
#      model whose light goes up and down along a sine. All of them come up and go away within eight frames.
# Entry: nothing; the running task holds the two mirrorings (valueC, stepC), the first picture (valueD), the glow's angle
#        (stepD) and which flame it is (valueE). Exit: the task ends with the summon.
.section .text.RunHadesFlame, "ax", @progbits
.globl RunHadesFlame
RunHadesFlame:
    addiu $sp, $sp, -0xA0
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x9C($sp)
    sw $s6, 0x98($sp)
    sw $s5, 0x94($sp)
    sw $s4, 0x90($sp)
    sw $s3, 0x8C($sp)
    sw $s2, 0x88($sp)
    sw $s1, 0x84($sp)
    sw $s0, 0x80($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $s6, 0x1C($s2)
    addiu $s1, $sp, 0x20
    sh $zero, 0x10($sp)
    sll $s3, $s6, 2
    lui $at, %hi(flame_angles)
    addiu $at, $at, %lo(flame_angles)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    addu $a1, $s1, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x18
    addiu $a2, $sp, 0x34
    addiu $v0, $zero, -0xC8
    sh $v0, 0x1A($sp)
    addiu $v0, $zero, -0xA28
    sh $zero, 0x18($sp)
    jal ApplyMatrix
     sh $v0, 0x1C($sp)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    lui $a1, %hi(ground_matrix)
    addiu $a1, $a1, %lo(ground_matrix)
    addiu $s0, $sp, 0x40
    jal CompMatrix
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $a1, $zero
    lh $v1, 0x2($s2)
    lh $v0, 0x18($s2)
    nop
    addu $v1, $v1, $v0
    bgez $v1, .L801B4874
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B4874:
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    lui $at, %hi(D_801F0FE0)
    sh $v0, %lo(D_801F0FE0)($at)
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B48A8
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    j .L801B48E8
     sll $s3, $v0, 1
.L801B48A8:
    lui $at, %hi(flame_lengths)
    addiu $at, $at, %lo(flame_lengths)
    addu $at, $at, $s3
    lw $a0, 0x0($at)
    nop
    addiu $v0, $a0, -0x8
    slt $v0, $v1, $v0
    bne $v0, $zero, .L801B48E8
     ori $s3, $zero, 0x50
    addiu $v0, $v1, 0x8
    subu $v0, $v0, $a0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x50
    subu $s3, $v0, $v1
.L801B48E8:
    ori $a2, $zero, 0x1C20
    addiu $a0, $sp, 0x10
    lui $s0, %hi(D_801F0FDC)
    addiu $s0, $s0, %lo(D_801F0FDC)
    addiu $s1, $sp, 0x20
    lui $at, %hi(D_801F0FDE)
    sb $s3, %lo(D_801F0FDE)($at)
    lui $at, %hi(D_801F0FDD)
    sb $s3, %lo(D_801F0FDD)($at)
    sb $s3, 0x0($s0)
    sw $a2, 0x68($sp)
    sw $a2, 0x64($sp)
    sw $a2, 0x60($sp)
    sh $zero, 0x10($sp)
    lh $v0, 0x14($s2)
    addu $a1, $s1, $zero
    sh $zero, 0x14($sp)
    sll $v0, $v0, 11
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s1, $zero
    addiu $s4, $sp, 0x60
    jal ScaleMatrix
     addu $a1, $s4, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addiu $a0, $sp, 0x34
    jal func_8003A08C
     addiu $a1, $sp, 0x70
    lw $v0, 0x70($sp)
    addiu $a2, $zero, -0x384
    mult $v0, $a2
    mflo $v1
    lw $v0, 0x74($sp)
    nop
    mult $v0, $a2
    mflo $a1
    lw $v0, 0x78($sp)
    nop
    mult $v0, $a2
    addiu $s5, $sp, 0x40
    addu $a0, $s5, $zero
    lw $v0, 0x34($sp)
    sra $v1, $v1, 12
    addu $v1, $v1, $v0
    lw $v0, 0x38($sp)
    sra $a1, $a1, 12
    sw $v1, 0x54($sp)
    lw $v1, 0x3C($sp)
    addu $a1, $a1, $v0
    sw $a1, 0x58($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v0, $v0, $v1
    jal SetTransMatrix
     sw $v0, 0x5C($sp)
    addiu $s0, $s0, -0x4
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $a0, %hi(D_801F0FE0)
    lhu $a0, %lo(D_801F0FE0)($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $a0, 0x4
    bgez $v1, .L801B4A0C
     addu $v0, $v1, $zero
    addiu $v0, $a0, 0xB
.L801B4A0C:
    addiu $a0, $sp, 0x10
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    lui $at, %hi(D_801F0FE0)
    sh $v0, %lo(D_801F0FE0)($at)
    lh $v0, 0x16($s2)
    addu $a1, $s1, $zero
    sll $v0, $v0, 11
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s1, $zero
    jal ScaleMatrix
     addu $a1, $s4, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(glow_model)
    addiu $v1, $v1, %lo(glow_model)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    ori $v1, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v1, %lo(D_1F800004)($at)
    andi $v1, $s3, 0xFF
    sll $v1, $v1, 5
    ori $s0, $zero, 0x1000
    subu $v1, $s0, $v1
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $a0, 0x1A($s2)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal rsin
     nop
    addu $a2, $v0, $zero
    bgez $a2, .L801B4ADC
     nop
    subu $a2, $zero, $a2
.L801B4ADC:
    addiu $a2, $a2, 0x300
    slti $v0, $a2, 0x1001
    bne $v0, $zero, .L801B4AF0
     nop
    ori $a2, $zero, 0x1000
.L801B4AF0:
    lui $v0, %hi(D_1F80000A)
    lh $v0, %lo(D_1F80000A)($v0)
    nop
    subu $v0, $s0, $v0
    mult $a2, $v0
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $s0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    sll $v0, $v0, 16
    bgez $v0, .L801B4B2C
     nop
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
.L801B4B2C:
    lui $v0, %hi(D_1F80000A)
    lh $v0, %lo(D_1F80000A)($v0)
    nop
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L801B4B4C
     ori $v0, $zero, 0x1000
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B4B4C:
    lui $a0, %hi(flame_glow_scale)
    addiu $a0, $a0, %lo(flame_glow_scale)
    ori $v0, $zero, 0x2000
    lui $at, %hi(D_801F0FF4)
    sh $v0, %lo(D_801F0FF4)($at)
    lui $at, %hi(D_801F0FEC)
    sh $v0, %lo(D_801F0FEC)($at)
    jal SetRotMatrix
     sh $v0, 0x0($a0)
    addu $a0, $s5, $zero
    lw $v0, 0x58($sp)
    lw $v1, 0x54($sp)
    addiu $v0, $v0, -0x32
    sw $v1, 0x54($sp)
    jal SetTransMatrix
     sw $v0, 0x58($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(summon_over)
    lw $v1, %lo(summon_over)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bgez $v1, .L801B4BD8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B4BD8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B4C80
     nop
    lui $v0, %hi(D_801F0FE0)
    lhu $v0, %lo(D_801F0FE0)($v0)
    nop
    bne $v0, $zero, .L801B4C20
     nop
    jal func_80042DA8
     nop
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s2)
.L801B4C20:
    lui $v1, %hi(D_801F0FE0)
    lhu $v1, %lo(D_801F0FE0)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B4C58
     sll $a0, $s6, 2
    jal func_80042DA8
     nop
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x14($s2)
    sll $a0, $s6, 2
.L801B4C58:
    lhu $v0, 0x1A($s2)
    lhu $v1, 0x2($s2)
    lui $at, %hi(flame_glow_speeds)
    addiu $at, $at, %lo(flame_glow_speeds)
    addu $at, $at, $a0
    lhu $a0, 0x0($at)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x1A($s2)
    sh $v1, 0x2($s2)
.L801B4C80:
    lw $ra, 0x9C($sp)
    lw $s6, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_hades 801B4CAC StartHadesFlames
# WHAT IT DOES: A task that lights the four flames, each at its own time.
# HOW: A flame gets its first picture, its mirrorings and the start of its glow by chance.
# Entry: nothing; the running task. Exit: the task ends with the start of the last flame.
.section .text.StartHadesFlames, "ax", @progbits
.globl StartHadesFlames
StartHadesFlames:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B4DDC
     sw $s0, 0x10($sp)
    addu $s1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s2, %hi(flame_starts)
    addiu $s2, $s2, %lo(flame_starts)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
.L801B4CF4:
    lh $v1, 0x2($s3)
    lw $v0, 0x0($s2)
    nop
    bne $v1, $v0, .L801B4D9C
     nop
    lui $a0, %hi(RunHadesFlame)
    addiu $a0, $a0, %lo(RunHadesFlame)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    xori $v0, $v0, 0x1
    jal func_80042DA8
     sh $v0, 0x16($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B4D64
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B4D64:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x18($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B4D88
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B4D88:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 10
    sh $v0, 0x1A($s0)
    sh $s1, 0x1C($s0)
.L801B4D9C:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B4CF4
     addiu $s2, $s2, 0x4
    lh $v0, 0x2($s3)
    lui $v1, %hi(D_801F1010)
    lw $v1, %lo(D_801F1010)($v1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B4DCC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B4DCC:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B4DDC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
