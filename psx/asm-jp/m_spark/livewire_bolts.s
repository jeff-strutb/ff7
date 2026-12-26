# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_spark 801B0490 DrawLivewireFlashTask
# WHAT IT DOES: Draws one flash where a bolt strikes.
# HOW: The model faces the camera, and a table gives its size in each of its five frames.
# Entry: nothing; the running task is the flash. Exit: the packet pointer moves on.
.section .text.DrawLivewireFlashTask, "ax", @progbits
.globl DrawLivewireFlashTask
DrawLivewireFlashTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x1C($s0)
    lh $v1, 0x18($s0)
    sll $v0, $v0, 2
    lui $at, %hi(livewire_flash_sizes)
    addiu $at, $at, %lo(livewire_flash_sizes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    mult $v1, $v0
    addiu $a0, $s0, 0x4
    mflo $a2
    sll $a1, $a2, 4
    sra $a1, $a1, 16
    sra $a2, $a2, 16
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(livewire_packet_pointer)
    lw $a3, %lo(livewire_packet_pointer)($a3)
    lui $v0, %hi(livewire_flash_model)
    addiu $v0, $v0, %lo(livewire_flash_model)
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
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(livewire_packet_pointer)
    sw $v0, %lo(livewire_packet_pointer)($at)
    slti $v1, $v1, 0x4
    bne $v1, $zero, .L801B056C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B056C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0598
     nop
    lhu $v0, 0x1C($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x1
    sh $v0, 0x1C($s0)
    sh $v1, 0x2($s0)
.L801B0598:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_spark 801B05AC DrawLivewireWaveTask
# WHAT IT DOES: Draws one wave of light that spreads from the attacker.
# HOW: It grows, less by a third in every frame. From its fourth frame on it goes to black, and it ends after the eighth.
# Entry: nothing; the running task is the wave. Exit: the packet pointer moves on.
.section .text.DrawLivewireWaveTask, "ax", @progbits
.globl DrawLivewireWaveTask
DrawLivewireWaveTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0x18($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $v0, %hi(livewire_wave_model)
    addiu $v0, $v0, %lo(livewire_wave_model)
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
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L801B064C
     addu $a0, $zero, $zero
    addiu $v0, $v1, -0x4
    sll $v0, $v0, 10
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B064C:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(livewire_packet_pointer)
    lw $a3, %lo(livewire_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(livewire_packet_pointer)
    sw $v0, %lo(livewire_packet_pointer)($at)
    slti $v1, $v1, 0x8
    bne $v1, $zero, .L801B0694
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0694:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B06EC
     lui $v1, 0x5555
    lhu $a2, 0x1A($s0)
    ori $v1, $v1, 0x5556
    sll $a1, $a2, 16
    sra $v0, $a1, 16
    mult $v0, $v1
    lhu $a0, 0x1A($s0)
    sra $a1, $a1, 31
    lhu $v1, 0x2($s0)
    lhu $v0, 0x18($s0)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x18($s0)
    sh $v1, 0x2($s0)
    mfhi $v0
    subu $v0, $v0, $a1
    subu $a2, $a2, $v0
    sh $a2, 0x1A($s0)
.L801B06EC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_spark 801B0700 DrawLivewireStreakTask
# WHAT IT DOES: Draws one streak of light at a bolt's end and moves it.
# HOW: A half clear triangle from the attacker to both ends of the streak, bright at the attacker and nearly black at the ends. The streak gets
#      longer in the first half of its life and shorter in the second. It flies along its direction, and that turns by 24 to 73 in each frame round
#      the line to the attacker. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task is the streak. Exit: the packet pointer moves on.
.section .text.DrawLivewireStreakTask, "ax", @progbits
.globl DrawLivewireStreakTask
DrawLivewireStreakTask:
    addiu $sp, $sp, -0x70
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x23($sp)
    swr $v0, 0x20($sp)
    swl $v1, 0x27($sp)
    swr $v1, 0x24($sp)
    lh $a1, 0x18($s2)
    lh $v0, 0xC($s2)
    nop
    mult $a1, $v0
    lhu $v1, 0x20($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x20($sp)
    lh $v0, 0xE($s2)
    nop
    mult $a1, $v0
    lhu $v1, 0x22($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x22($sp)
    lh $v0, 0x10($s2)
    nop
    mult $a1, $v0
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lhu $v1, 0x24($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal SetRotMatrix
     sh $v1, 0x24($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(livewire_source)
    addiu $a0, $a0, %lo(livewire_source)
    addiu $a1, $sp, 0x20
    addiu $a2, $s2, 0x4
    lui $s0, %hi(livewire_packet_pointer)
    lw $s0, %lo(livewire_packet_pointer)($s0)
    addiu $v0, $sp, 0x58
    sw $v0, 0x18($sp)
    addiu $v0, $sp, 0x5C
    sw $v0, 0x1C($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x18
    addiu $a3, $s0, 0x8
    jal RotAverage3
     sw $v0, 0x14($sp)
    addu $a0, $v0, $zero
    blez $a0, .L801B088C
     lui $v1, 0xA0
    ori $v1, $v1, 0xA0A0
    lui $v0, 0x4
    ori $v0, $v0, 0x404
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    sw $v0, 0xC($s0)
    sw $v0, 0x14($s0)
    ori $v0, $zero, 0x6
    sb $v0, 0x3($s0)
    ori $v0, $zero, 0x32
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    lui $a2, 0xFF00
    sw $v1, 0x4($s0)
    sb $v0, 0x7($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s0)
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $s0, $a1
    sw $v1, 0x0($s0)
    lw $v0, 0x70($a0)
    addiu $s0, $s0, 0x1C
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
.L801B088C:
    lh $v0, 0x2($s2)
    lh $v1, 0x1C($s2)
    lui $at, %hi(livewire_packet_pointer)
    sw $s0, %lo(livewire_packet_pointer)($at)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B08AC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B08AC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A1C
     nop
    lhu $v0, 0x1C($s2)
    lh $v1, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    slt $v1, $v1, $v0
    beq $v1, $zero, .L801B08EC
     nop
    lhu $v0, 0x18($s2)
    lhu $v1, 0x1A($s2)
    j .L801B08FC
     addu $v0, $v0, $v1
.L801B08EC:
    lhu $v0, 0x18($s2)
    lhu $v1, 0x1A($s2)
    nop
    subu $v0, $v0, $v1
.L801B08FC:
    sh $v0, 0x18($s2)
    lh $v0, 0x4($s2)
    lui $v1, %hi(livewire_source)
    lh $v1, %lo(livewire_source)($v1)
    addiu $s1, $sp, 0x28
    subu $v0, $v0, $v1
    sw $v0, 0x28($sp)
    lh $v0, 0x6($s2)
    lui $v1, %hi(D_801E39C6)
    lh $v1, %lo(D_801E39C6)($v1)
    addu $a0, $s1, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x2C($sp)
    lh $v0, 0x8($s2)
    lui $v1, %hi(D_801E39C8)
    lh $v1, %lo(D_801E39C8)($v1)
    addu $a1, $s1, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x30($sp)
    lh $a1, 0xA($s2)
    lh $v0, 0xC($s2)
    nop
    mult $a1, $v0
    mflo $v1
    lh $v0, 0xE($s2)
    nop
    mult $a1, $v0
    mflo $a0
    lh $v0, 0x10($s2)
    nop
    mult $a1, $v0
    sra $v1, $v1, 12
    lhu $v0, 0x4($s2)
    sra $a0, $a0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x8($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $s0, $sp, 0x38
    addu $a1, $s0, $zero
    addu $a2, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal BuildAxisAngleMatrix
     addiu $a0, $v0, 0x18
    addu $a0, $s0, $zero
    addiu $a1, $s2, 0xC
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0A1C:
    lw $ra, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_spark 801B0A38 DrawLivewireBoltTask
# WHAT IT DOES: Draws one bolt of lightning from the attacker to a place near the targets.
# HOW: The picture of a bolt is flat and has to be laid along the line. The line on the ground gives a first turn, its slope a second one. Then the
#      camera's nearest place on the line is found, and the bolt is turned round the line until its flat side looks to the camera from there. Its
#      length follows from the distance. It has two parts of four pictures each.
# Entry: nothing; the running task has the bolt's end and its width. Exit: the packet pointer moves on.
.section .text.DrawLivewireBoltTask, "ax", @progbits
.globl DrawLivewireBoltTask
DrawLivewireBoltTask:
    addiu $sp, $sp, -0xE0
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s6, 0xD0($sp)
    lui $s6, %hi(livewire_source)
    addiu $s6, $s6, %lo(livewire_source)
    sw $s0, 0xB8($sp)
    addiu $s0, $sp, 0x70
    sw $ra, 0xDC($sp)
    sw $fp, 0xD8($sp)
    sw $s7, 0xD4($sp)
    sw $s5, 0xCC($sp)
    sw $s4, 0xC8($sp)
    sw $s3, 0xC4($sp)
    sw $s2, 0xC0($sp)
    sw $s1, 0xBC($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $v0, 0x4($s5)
    lh $v1, 0x0($s6)
    addu $a0, $s0, $zero
    sw $zero, 0x74($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x70($sp)
    lh $v0, 0x8($s5)
    lh $v1, 0x4($s6)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x78($sp)
    lui $a0, %hi(livewire_bolt_axis)
    addiu $a0, $a0, %lo(livewire_bolt_axis)
    addu $a1, $s0, $zero
    addiu $s2, $sp, 0x80
    addu $a2, $s2, $zero
    jal AngleBetweenVectors
     addu $fp, $v0, $zero
    addu $a0, $v0, $zero
    addiu $s7, $sp, 0x40
    addu $a1, $s7, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s2, $zero
    lh $v0, 0x4($s5)
    lh $v1, 0x0($s6)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x80($sp)
    lh $v0, 0x6($s5)
    lh $v1, 0x2($s6)
    addu $a0, $s2, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x84($sp)
    lh $v0, 0x8($s5)
    lh $v1, 0x4($s6)
    addu $a1, $s2, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x88($sp)
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    addiu $s1, $sp, 0x90
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s4, $sp, 0x20
    addu $a1, $s4, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s4, $zero
    jal MulMatrix2
     addu $a1, $s7, $zero
    lui $t1, %hi(camera_eye)
    addiu $t1, $t1, %lo(camera_eye)
    lh $v0, 0x4($s5)
    lh $v1, 0x0($s6)
    lh $a2, 0x0($t1)
    subu $v0, $v0, $v1
    subu $a2, $a2, $v1
    mult $v0, $a2
    lui $a1, %hi(D_801590FE)
    lh $a1, %lo(D_801590FE)($a1)
    sw $v0, 0xA0($sp)
    lh $v0, 0x6($s5)
    lh $v1, 0x2($s6)
    mflo $a3
    subu $v0, $v0, $v1
    subu $a1, $a1, $v1
    mult $v0, $a1
    sw $v0, 0xA4($sp)
    lh $v1, 0x8($s5)
    lh $a0, 0x4($s6)
    lui $v0, %hi(D_80159100)
    lh $v0, %lo(D_80159100)($v0)
    mflo $t0
    subu $v1, $v1, $a0
    subu $v0, $v0, $a0
    mult $v1, $v0
    sw $a2, 0x90($sp)
    sw $a1, 0x94($sp)
    sw $v1, 0xA8($sp)
    sw $v0, 0x98($sp)
    lwl $v0, 0x3($s6)
    lwr $v0, 0x0($s6)
    lwl $v1, 0x7($s6)
    lwr $v1, 0x4($s6)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    addu $a3, $a3, $t0
    mflo $v0
    addu $a3, $a3, $v0
    lw $v0, 0x80($sp)
    sra $s3, $a3, 12
    mult $s3, $v0
    mflo $v1
    lw $v0, 0x84($sp)
    nop
    mult $s3, $v0
    addu $a0, $s1, $zero
    lw $a2, 0x88($sp)
    lhu $v0, 0x18($sp)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x18($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lh $v1, 0x0($t1)
    mflo $a3
    subu $v1, $v1, $v0
    lhu $v0, 0x1A($sp)
    mult $s3, $a2
    sw $v1, 0x90($sp)
    lui $v1, %hi(D_801590FE)
    lh $v1, %lo(D_801590FE)($v1)
    sra $a3, $a3, 12
    addu $v0, $v0, $a3
    sh $v0, 0x1A($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    subu $v1, $v1, $v0
    lhu $v0, 0x1C($sp)
    addu $a1, $s1, $zero
    sw $v1, 0x94($sp)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x1C($sp)
    sll $v0, $v0, 16
    lui $v1, %hi(D_80159100)
    lh $v1, %lo(D_80159100)($v1)
    sra $v0, $v0, 16
    subu $v1, $v1, $v0
    jal func_80039EC4
     sw $v1, 0x98($sp)
    lui $a0, %hi(livewire_view_axis)
    addiu $a0, $a0, %lo(livewire_view_axis)
    addu $a1, $s1, $zero
    addiu $s0, $sp, 0xA0
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $s3, $v0, $zero
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    jal OuterProduct12
     addu $a2, $s0, $zero
    lw $v0, 0xA4($sp)
    nop
    blez $v0, .L801B0CEC
     addiu $a0, $sp, 0x10
    subu $s3, $zero, $s3
.L801B0CEC:
    addu $a1, $s4, $zero
    ori $v0, $zero, 0x400
    sh $v0, 0x10($sp)
    sh $zero, 0x12($sp)
    jal RotMatrixZYX
     sh $s3, 0x14($sp)
    addu $a0, $s7, $zero
    lh $v0, 0x0($s6)
    lh $v1, 0x2($s6)
    lh $a2, 0x4($s6)
    addu $a1, $s4, $zero
    sw $v0, 0x34($sp)
    sw $v1, 0x38($sp)
    jal MulMatrix2
     sw $a2, 0x3C($sp)
    jal SquareRoot0
     addu $a0, $fp, $zero
    sll $s3, $v0, 1
    lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $s3, $v0
    addu $a0, $s4, $zero
    sra $v1, $s3, 31
    mfhi $v0
    subu $v0, $v0, $v1
    addu $v0, $s3, $v0
    sw $v0, 0x64($sp)
    lh $v0, 0x18($s5)
    addiu $a1, $sp, 0x60
    sw $v0, 0x68($sp)
    jal ScaleMatrix
     sw $v0, 0x60($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s4, $zero
    jal CompMatrix
     addu $a2, $s4, $zero
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    lh $v0, 0x2($s5)
    nop
    addu $t0, $v0, $zero
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B0DCC
     ori $a2, $zero, 0xC
    lui $v0, %hi(D_801CB98C)
    addiu $v0, $v0, %lo(D_801CB98C)
    addiu $a0, $v0, -0x8
    lui $a3, %hi(livewire_packet_pointer)
    lw $a3, %lo(livewire_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    j .L801B0DF0
     sh $t0, 0x0($v0)
.L801B0DCC:
    lui $v1, %hi(D_801CB998)
    addiu $v1, $v1, %lo(D_801CB998)
    addiu $a0, $v1, -0x8
    lui $a3, %hi(livewire_packet_pointer)
    lw $a3, %lo(livewire_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    addiu $v0, $t0, -0x4
    sh $v0, 0x0($v1)
.L801B0DF0:
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(livewire_packet_pointer)
    sw $v0, %lo(livewire_packet_pointer)($at)
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B0E18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B0E18:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0E3C
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B0E3C:
    lw $ra, 0xDC($sp)
    lw $fp, 0xD8($sp)
    lw $s7, 0xD4($sp)
    lw $s6, 0xD0($sp)
    lw $s5, 0xCC($sp)
    lw $s4, 0xC8($sp)
    lw $s3, 0xC4($sp)
    lw $s2, 0xC0($sp)
    lw $s1, 0xBC($sp)
    lw $s0, 0xB8($sp)
    addiu $sp, $sp, 0xE0
    jr $ra
     nop

# @routine m_spark 801B0E70 DrawLivewireSparkTask
# WHAT IT DOES: Draws one spark at the attacker's body.
# HOW: Four pictures. Half of the sparks are turned by half a turn, so that they are seen from behind. Drawn a little nearer than its place.
# Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
.section .text.DrawLivewireSparkTask, "ax", @progbits
.globl DrawLivewireSparkTask
DrawLivewireSparkTask:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s1, 0x4C($sp)
    lui $s1, %hi(D_801CB9A4)
    addiu $s1, $s1, %lo(D_801CB9A4)
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    addiu $a0, $sp, 0x10
    sh $v0, 0x0($s1)
    lbu $v0, 0x1A($s2)
    addiu $s0, $sp, 0x18
    sh $zero, 0x10($sp)
    lui $at, %hi(D_801CB9A2)
    sb $v0, %lo(D_801CB9A2)($at)
    lui $at, %hi(D_801CB9A1)
    sb $v0, %lo(D_801CB9A1)($at)
    lui $at, %hi(D_801CB9A0)
    sb $v0, %lo(D_801CB9A0)($at)
    lhu $v0, 0xC($s2)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x18($s2)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    addiu $a0, $s2, 0x4
    lhu $a1, 0x18($s2)
    addu $a2, $s0, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 17
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(livewire_packet_pointer)
    lw $a3, %lo(livewire_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s2)
    lui $at, %hi(livewire_packet_pointer)
    sw $v0, %lo(livewire_packet_pointer)($at)
    slti $v1, $v1, 0x3
    bne $v1, $zero, .L801B0F6C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0F6C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0F90
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0F90:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_spark 801B0FAC DrawLivewireGlowTask
# WHAT IT DOES: Draws one glow around the attacker's body.
# HOW: Eight pictures that face the camera, drawn nearer than its place by a quarter of its size.
# Entry: nothing; the running task is the glow. Exit: the packet pointer moves on.
.section .text.DrawLivewireGlowTask, "ax", @progbits
.globl DrawLivewireGlowTask
DrawLivewireGlowTask:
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
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801CB9B0)
    addiu $s0, $s0, %lo(D_801CB9B0)
    sh $v0, 0x0($s0)
    lbu $v0, 0x1A($s1)
    nop
    lui $at, %hi(D_801CB9AE)
    sb $v0, %lo(D_801CB9AE)($at)
    lui $at, %hi(D_801CB9AD)
    sb $v0, %lo(D_801CB9AD)($at)
    lui $at, %hi(D_801CB9AC)
    sb $v0, %lo(D_801CB9AC)($at)
    lhu $a2, 0x18($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 18
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(livewire_packet_pointer)
    lw $a3, %lo(livewire_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(livewire_packet_pointer)
    sw $v0, %lo(livewire_packet_pointer)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B105C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B105C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1080
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B1080:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
