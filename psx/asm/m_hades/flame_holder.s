# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B64FC RunHadesHolderFlame
# WHAT IT DOES: A task that burns one flame of the holder with its glow.
# HOW: The flame goes where the holder sizes. The rest is as for the flames on the ground, but it does not go away
#      before the end.
# Entry: nothing; the running task holds the two mirrorings (valueC, stepC), the first picture (valueD), the glow's angle
#        (stepD) and which flame it is (valueE). Exit: the task ends with the summon.
.section .text.RunHadesHolderFlame, "ax", @progbits
.globl RunHadesHolderFlame
RunHadesHolderFlame:
    addiu $sp, $sp, -0xA0
    lui $a0, %hi(holder_view)
    addiu $a0, $a0, %lo(holder_view)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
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
    addiu $a1, $sp, 0x18
    sll $a2, $s6, 2
    lui $at, %hi(holder_flame_x)
    addiu $at, $at, %lo(holder_flame_x)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0xA
    sh $v0, 0x1A($sp)
    sh $v1, 0x18($sp)
    lui $at, %hi(holder_flame_z)
    addiu $at, $at, %lo(holder_flame_z)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addiu $a2, $sp, 0x34
    jal ApplyMatrix
     sh $v0, 0x1C($sp)
    lw $v0, 0x34($sp)
    lui $v1, %hi(D_801F792C)
    lw $v1, %lo(D_801F792C)($v1)
    lui $a0, %hi(D_801F7930)
    lw $a0, %lo(D_801F7930)($a0)
    lui $a1, %hi(D_801F7934)
    lw $a1, %lo(D_801F7934)($a1)
    addu $v0, $v0, $v1
    sw $v0, 0x34($sp)
    lw $v0, 0x38($sp)
    lw $v1, 0x3C($sp)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sw $v0, 0x38($sp)
    sw $v1, 0x3C($sp)
    lh $v1, 0x2($s2)
    lh $v0, 0x18($s2)
    nop
    addu $v1, $v1, $v0
    bgez $v1, .L801B65DC
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x7
.L801B65DC:
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    lui $at, %hi(D_801F1144)
    sh $v0, %lo(D_801F1144)($at)
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B6610
     ori $s3, $zero, 0x50
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $s3, $v0, 1
.L801B6610:
    ori $a2, $zero, 0x1900
    addiu $a0, $sp, 0x10
    lui $s0, %hi(D_801F1140)
    addiu $s0, $s0, %lo(D_801F1140)
    addiu $s1, $sp, 0x20
    lui $at, %hi(D_801F1142)
    sb $s3, %lo(D_801F1142)($at)
    lui $at, %hi(D_801F1141)
    sb $s3, %lo(D_801F1141)($at)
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
    addiu $a2, $zero, -0x320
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
    lui $a0, %hi(D_801F1144)
    lhu $a0, %lo(D_801F1144)($a0)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $a0, 0x4
    bgez $v1, .L801B6734
     addu $v0, $v1, $zero
    addiu $v0, $a0, 0xB
.L801B6734:
    addiu $a0, $sp, 0x10
    sra $v0, $v0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    lui $at, %hi(D_801F1144)
    sh $v0, %lo(D_801F1144)($at)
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
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(glow_model)
    addiu $v0, $v0, %lo(glow_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 6
    ori $s0, $zero, 0x1000
    subu $v0, $s0, $v0
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    bgez $v0, .L801B67F8
     nop
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
.L801B67F8:
    lh $a0, 0x1A($s2)
    jal rsin
     nop
    addu $a2, $v0, $zero
    bgez $a2, .L801B6814
     nop
    subu $a2, $zero, $a2
.L801B6814:
    addiu $a2, $a2, 0x300
    slti $v0, $a2, 0x1001
    bne $v0, $zero, .L801B6828
     nop
    ori $a2, $zero, 0x1000
.L801B6828:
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
    bgez $v0, .L801B6864
     nop
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
.L801B6864:
    lui $a0, %hi(holder_glow_scale)
    addiu $a0, $a0, %lo(holder_glow_scale)
    ori $v0, $zero, 0x1CCC
    lui $at, %hi(D_801F1158)
    sh $v0, %lo(D_801F1158)($at)
    lui $at, %hi(D_801F1150)
    sh $v0, %lo(D_801F1150)($at)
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
    bgez $v1, .L801B68F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B68F0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6998
     nop
    lui $v0, %hi(D_801F1144)
    lhu $v0, %lo(D_801F1144)($v0)
    nop
    bne $v0, $zero, .L801B6938
     nop
    jal func_80042DA8
     nop
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s2)
.L801B6938:
    lui $v1, %hi(D_801F1144)
    lhu $v1, %lo(D_801F1144)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B6970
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
.L801B6970:
    lhu $v0, 0x1A($s2)
    lhu $v1, 0x2($s2)
    lui $at, %hi(holder_glow_speeds)
    addiu $at, $at, %lo(holder_glow_speeds)
    addu $at, $at, $a0
    lhu $a0, 0x0($at)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x1A($s2)
    sh $v1, 0x2($s2)
.L801B6998:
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

# @routine m_hades 801B69C4 RunHadesFlameHolder
# WHAT IT DOES: A task that draws the holder of the flames, sizeing like a pendulum.
# HOW: The size turns an arm of 2100, at whose end the holder hangs level. The holder comes up out of black in twelve
#      frames. Its second part is drawn with it. The view it leaves places its flames.
# Entry: nothing; the running task holds the size (stepX) and its angle (valueB). Exit: the task ends with the summon.
.section .text.RunHadesFlameHolder, "ax", @progbits
.globl RunHadesFlameHolder
RunHadesFlameHolder:
    addiu $sp, $sp, -0x80
    addiu $a0, $sp, 0x10
    sw $s1, 0x74($sp)
    addiu $s1, $sp, 0x20
    addu $a1, $s1, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    ori $v0, $zero, 0x264
    sh $v0, 0x12($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s0, 0x70($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s2, $v1, $v0
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x834
    sh $zero, 0x18($sp)
    sh $v0, 0x1A($sp)
    sh $zero, 0x1C($sp)
    lhu $v1, 0xC($s2)
    ori $v0, $zero, 0x12C
    sh $v0, 0x12($sp)
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $v1, 0x10($sp)
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s1, $zero
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x18
    jal ApplyMatrix
     addiu $a2, $sp, 0x34
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x60
    lw $v1, 0x38($sp)
    ori $v0, $zero, 0x1656
    sw $v0, 0x68($sp)
    sw $v0, 0x64($sp)
    sw $v0, 0x60($sp)
    addiu $v1, $v1, -0x19C8
    jal ScaleMatrix
     sw $v1, 0x38($sp)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addu $a1, $s1, $zero
    lui $s0, %hi(holder_view)
    addiu $s0, $s0, %lo(holder_view)
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_1F800000)
    lui $v0, %hi(holder_model)
    addiu $v0, $v0, %lo(holder_model)
    sw $v0, %lo(D_1F800000)($s0)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $zero, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B6B44
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $a0, 0x2($s2)
    nop
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
.L801B6B44:
    addu $a0, $zero, $zero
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
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(holder_part_model)
    addiu $v0, $v0, %lo(holder_part_model)
    sw $v0, %lo(D_1F800000)($s0)
    ori $v0, $zero, 0xA0
    lui $at, %hi(battle_packet_pointer)
    sw $a3, %lo(battle_packet_pointer)($at)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(summon_over)
    lw $v1, %lo(summon_over)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bgez $v1, .L801B6BC8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B6BC8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6C18
     nop
    lh $a0, 0x12($s2)
    jal rcos
     nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0xC($s2)
    lhu $v1, 0x2($s2)
    lhu $v0, 0x12($s2)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x40
    sh $v0, 0x12($s2)
    sh $v1, 0x2($s2)
.L801B6C18:
    lw $ra, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_hades 801B6C34 StartHadesFlameHolder
# WHAT IT DOES: A task that starts the holder and its four flames after two frames.
# HOW: The flames get their pictures, mirrorings and glow by chance.
# Entry: nothing; the running task. Exit: the task ends with that start.
.section .text.StartHadesFlameHolder, "ax", @progbits
.globl StartHadesFlameHolder
StartHadesFlameHolder:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B6D58
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B6D48
     nop
    lui $a0, %hi(RunHadesFlameHolder)
    addiu $a0, $a0, %lo(RunHadesFlameHolder)
    jal StartEffectTask
     addu $s1, $zero, $zero
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    ori $v0, $zero, 0xC8
    sh $v0, 0xC($s0)
    ori $v0, $zero, 0x40
    sh $v0, 0x12($s0)
.L801B6CA4:
    lui $a0, %hi(RunHadesHolderFlame)
    addiu $a0, $a0, %lo(RunHadesHolderFlame)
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
    bgez $v1, .L801B6D00
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B6D00:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x18($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B6D20
     sh $s1, 0x1C($s0)
    addiu $v0, $v1, 0x3
.L801B6D20:
    addiu $s1, $s1, 0x1
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 10
    sh $v0, 0x1A($s0)
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801B6CA4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B6D48:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B6D58:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
