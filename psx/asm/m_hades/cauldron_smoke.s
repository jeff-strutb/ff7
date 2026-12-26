# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B7A70 RunHadesCauldronSmoke
# WHAT IT DOES: A task that lets smoke rise from the cauldron, and gives the palette there new colours.
# HOW: Draws all clouds in Hades' own space and moves them out and up; they fall back faster and faster for five frames, get smaller and are gone
#      after 15 frames or once they have no size. Each frame starts six to eleven new ones on a circle. The palette goes round 15 prepared ones.
# Entry: nothing; the running task. Exit: the task ends with the summon.
.section .text.RunHadesCauldronSmoke, "ax", @progbits
.globl RunHadesCauldronSmoke
RunHadesCauldronSmoke:
    addiu $sp, $sp, -0x60
    sw $s3, 0x44($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x40($sp)
    lui $s2, %hi(D_801F1188)
    addiu $s2, $s2, %lo(D_801F1188)
    sw $s1, 0x3C($sp)
    lui $s1, %hi(smoke_matrix)
    addiu $s1, $s1, %lo(smoke_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $fp, $v0, $v1
    lui $v1, %hi(particles)
    lw $v1, %lo(particles)($v1)
    ori $v0, $zero, 0x8CA0
    addu $s7, $v1, $v0
    addu $s0, $s7, $zero
.L801B7ADC:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B7C70
     addu $a1, $s1, $zero
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x0($s2)
    lh $v0, 0x14($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(smoke_colours)
    addiu $at, $at, %lo(smoke_colours)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, -0x4($s2)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x10($s1)
    sh $v0, 0x8($s1)
    sh $v0, 0x0($s1)
    lh $v0, 0x4($s0)
    lui $a0, %hi(hades_view)
    addiu $a0, $a0, %lo(hades_view)
    sw $v0, 0x14($s1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x18($s1)
    lh $v0, 0x8($s0)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x1C($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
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
    bne $v1, $zero, .L801B7C70
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0xC($s0)
    lhu $a1, 0xA($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    lhu $a0, 0x10($s0)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lhu $v1, 0x16($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    subu $a0, $a0, $v0
    lhu $v0, 0xE($s0)
    sh $a0, 0x10($s0)
    lhu $a0, 0x12($s0)
    subu $v1, $v1, $a1
    sh $v1, 0x16($s0)
    lh $v1, 0x2($s0)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x5
    beq $v1, $zero, .L801B7C38
     sh $v0, 0xE($s0)
    lhu $v0, 0x12($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x12($s0)
.L801B7C38:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B7C5C
     nop
    lh $v0, 0x16($s0)
    nop
    bgez $v0, .L801B7C60
     nop
.L801B7C5C:
    sh $zero, 0x0($s0)
.L801B7C60:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B7C70:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xC8
    bne $v0, $zero, .L801B7ADC
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7FE0
     lui $v0, 0x8888
    lhu $v1, 0x2($fp)
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    mult $a1, $v0
    lui $a0, %hi(cauldron_palette_place)
    addiu $a0, $a0, %lo(cauldron_palette_place)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    sra $a1, $a1, 11
    lui $v0, %hi(cauldron_palettes)
    addiu $v0, $v0, %lo(cauldron_palettes)
    jal ImageQueueLoad
     addu $a1, $a1, $v0
    lui $v0, %hi(summon_over)
    lw $v0, %lo(summon_over)($v0)
    nop
    bgez $v0, .L801B7D00
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($fp)
.L801B7D00:
    jal func_80042DA8
     addu $s3, $zero, $zero
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $s6, $v0, 0x6
    blez $s6, .L801B7FD0
     addu $v1, $zero, $zero
    lui $s5, 0x4EC4
    ori $s5, $s5, 0xEC4F
    lui $s4, 0x2AAA
    ori $s4, $s4, 0xAAAB
.L801B7D4C:
    addu $a0, $s7, $zero
.L801B7D50:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B7D74
     slti $v0, $v1, 0xC8
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xC8
    bne $v0, $zero, .L801B7D50
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0xC8
.L801B7D74:
    beq $v0, $zero, .L801B7FD0
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s2, $v0, $s7
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s2)
    jal func_80042DA8
     sh $zero, 0x2($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B7DA8
     nop
    addiu $v0, $v1, 0xFFF
.L801B7DA8:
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
    sra $v1, $v1, 6
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0xB4
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x4($s2)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a1
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $a1, $a1, 1
    subu $v0, $v0, $a1
    addiu $v0, $v0, 0x1C
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0x6($s2)
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B7E80
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B7E80:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x8
    jal func_80042DA8
     sh $v0, 0xA($s2)
    mult $v0, $s5
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 3
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0x37
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xC($s2)
    mult $v0, $s4
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 1
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x18
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0xE($s2)
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s2)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x4
    jal func_80042DA8
     sh $v0, 0x12($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B7F6C
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xF
.L801B7F6C:
    sra $v0, $v0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x14($s2)
    mult $v0, $s5
    sra $v1, $v0, 31
    ori $t0, $zero, 0xE38
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0x840
    mult $t0, $s0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s2)
    slt $v0, $s3, $s6
    bne $v0, $zero, .L801B7D4C
     addu $v1, $zero, $zero
.L801B7FD0:
    lhu $v0, 0x2($fp)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($fp)
.L801B7FE0:
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_hades 801B8014 StartHadesCauldronSmoke
# WHAT IT DOES: A task that starts the cauldron's smoke in the frame after Hades appears.
# HOW: Empties the smoke's places. It does not wait while the game is paused.
# Entry: nothing; the running task. Exit: the task ends at once.
.section .text.StartHadesCauldronSmoke, "ax", @progbits
.globl StartHadesCauldronSmoke
StartHadesCauldronSmoke:
    addiu $sp, $sp, -0x18
    addiu $v1, $zero, -0x1
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(RunHadesCauldronSmoke)
    addiu $a0, $a0, %lo(RunHadesCauldronSmoke)
    sw $ra, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v0, %hi(particles)
    lw $v0, %lo(particles)($v0)
    ori $v1, $zero, 0xC7
    addiu $v0, $v0, 0x12A8
.L801B805C:
    lui $at, 0x1
    addu $at, $v0, $at
    sh $zero, -0x7360($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B805C
     addiu $v0, $v0, -0x18
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hades 801B8084 ShowHades
# WHAT IT DOES: A task that makes Hades appear after 26 frames.
# HOW: Tells the battle where the summon's actor stands and which way it looks, makes it a little smaller and has the
#      cauldron's smoke start.
# Entry: nothing; the running task. Exit: the task ends with that.
.section .text.ShowHades, "ax", @progbits
.globl ShowHades
ShowHades:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L801B813C
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x1A
    bne $v1, $v0, .L801B812C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    addu $a1, $v0, $zero
    addiu $v0, $zero, -0x1B8
    sh $zero, 0x4($a1)
    sh $v0, 0x6($a1)
    lui $v0, %hi(D_801F0CA2)
    lh $v0, %lo(D_801F0CA2)($v0)
    lui $v1, %hi(D_801F0C7C)
    lw $v1, %lo(D_801F0C7C)($v1)
    bne $v0, $zero, .L801B80F8
     addiu $v0, $v1, -0x36B
    addiu $v0, $v1, 0x36B
.L801B80F8:
    sh $v0, 0x8($a1)
    lui $v0, %hi(D_801F0CA2)
    lhu $v0, %lo(D_801F0CA2)($v0)
    lui $a0, %hi(StartHadesCauldronSmoke)
    addiu $a0, $a0, %lo(StartHadesCauldronSmoke)
    sh $v0, 0x10($a1)
    ori $v0, $zero, 0xE00
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    jal StartEffectTask
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B812C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B813C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
