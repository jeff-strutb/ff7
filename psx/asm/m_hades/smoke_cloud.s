# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B8404 DrawHadesSmokeCloud
# WHAT IT DOES: Draws the smoke and moves it with its currents.
# HOW: For each puff it looks for the nearest current and the one that was nearest before that was found; it moves with
#      all of the first and half of the second, divided by its slowness. A puff only ends at the last of its sixteen
#      pictures; until then its time is made longer. Its colour goes from red to blue and back.
# Entry: the puffs, the working memory with view, sprite and currents. Exit: the packet pointer moves on.
.section .text.DrawHadesSmokeCloud, "ax", @progbits
.globl DrawHadesSmokeCloud
DrawHadesSmokeCloud:
    addiu $sp, $sp, -0x30
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    sw $s0, 0x20($sp)
    addu $s0, $s2, $zero
    sw $ra, 0x2C($sp)
.L801B8424:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B8858
     lui $v0, 0x7FFF
    ori $v0, $v0, 0xFFFF
    addu $t1, $zero, $zero
    lh $t3, 0x4($s0)
    lh $t4, 0x6($s0)
    lh $t5, 0x8($s0)
    addu $a0, $s1, $zero
    sw $v0, 0x4($s1)
    sw $v0, 0x0($s1)
    sw $zero, 0x14($s1)
    sw $zero, 0x10($s1)
.L801B845C:
    lh $v0, 0x8C($a0)
    lw $v1, 0x0($s1)
    subu $t0, $t3, $v0
    lh $v0, 0x8E($a0)
    bgez $t0, .L801B8478
     nop
    subu $t0, $zero, $t0
.L801B8478:
    subu $a3, $t4, $v0
    lh $v0, 0x90($a0)
    bgez $a3, .L801B848C
     nop
    subu $a3, $zero, $a3
.L801B848C:
    subu $t2, $t5, $v0
    bgez $t2, .L801B849C
     nop
    subu $t2, $zero, $t2
.L801B849C:
    addu $v0, $t0, $a3
    addu $t0, $v0, $t2
    slt $v0, $t0, $v1
    beq $v0, $zero, .L801B84D8
     nop
    lw $v0, 0x4($s1)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B84D0
     nop
    lw $v0, 0x10($s1)
    sw $v1, 0x4($s1)
    sw $v0, 0x14($s1)
.L801B84D0:
    sw $t0, 0x0($s1)
    sw $t1, 0x10($s1)
.L801B84D8:
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x14
    bne $v0, $zero, .L801B845C
     addiu $a0, $a0, 0x10
    lhu $v0, 0x0($s0)
    lh $t1, 0x14($s0)
    andi $v0, $v0, 0xF
    sh $v0, 0x88($s1)
    lw $v0, 0xC($s0)
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    sw $v0, 0x84($s1)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    beq $v0, $zero, .L801B8528
     addu $t2, $zero, $zero
    addu $a3, $zero, $zero
    j .L801B8794
     addu $t0, $zero, $zero
.L801B8528:
    lw $a2, 0x10($s1)
    nop
    sll $a2, $a2, 4
    addu $a2, $s1, $a2
    lh $t0, 0x94($a2)
    nop
    div $zero, $t0, $t1
    bne $t1, $zero, .L801B8550
     nop
    break 7
.L801B8550:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B8568
     lui $at, 0x8000
    bne $t0, $at, .L801B8568
     nop
    break 6
.L801B8568:
    mflo $t0
    lw $v0, 0x14($s1)
    nop
    sll $v0, $v0, 4
    addu $v0, $s1, $v0
    lhu $a1, 0x94($v0)
    nop
    sll $a1, $a1, 16
    sra $a1, $a1, 17
    div $zero, $a1, $t1
    bne $t1, $zero, .L801B859C
     nop
    break 7
.L801B859C:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B85B4
     lui $at, 0x8000
    bne $a1, $at, .L801B85B4
     nop
    break 6
.L801B85B4:
    mflo $a1
    lh $a3, 0x96($a2)
    nop
    div $zero, $a3, $t1
    bne $t1, $zero, .L801B85D0
     nop
    break 7
.L801B85D0:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B85E8
     lui $at, 0x8000
    bne $a3, $at, .L801B85E8
     nop
    break 6
.L801B85E8:
    mflo $a3
    lhu $a0, 0x96($v0)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 17
    div $zero, $a0, $t1
    bne $t1, $zero, .L801B860C
     nop
    break 7
.L801B860C:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B8624
     lui $at, 0x8000
    bne $a0, $at, .L801B8624
     nop
    break 6
.L801B8624:
    mflo $a0
    lh $a2, 0x98($a2)
    nop
    div $zero, $a2, $t1
    bne $t1, $zero, .L801B8640
     nop
    break 7
.L801B8640:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B8658
     lui $at, 0x8000
    bne $a2, $at, .L801B8658
     nop
    break 6
.L801B8658:
    mflo $a2
    lhu $v0, 0x98($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    div $zero, $v0, $t1
    bne $t1, $zero, .L801B867C
     nop
    break 7
.L801B867C:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B8694
     lui $at, 0x8000
    bne $v0, $at, .L801B8694
     nop
    break 6
.L801B8694:
    mflo $v0
    lhu $v1, 0x0($s0)
    nop
    addiu $t1, $v1, 0x1
    lh $v1, 0x2($s0)
    sh $t1, 0x0($s0)
    addu $t0, $t0, $a1
    addu $a3, $a3, $a0
    addu $t2, $a2, $v0
    sll $v0, $t1, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B86EC
     addu $a0, $v1, $zero
    andi $v1, $t1, 0xF
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B86E4
     addiu $v0, $a0, 0xF
    j .L801B86EC
     sh $zero, 0x0($s0)
.L801B86E4:
    subu $v0, $v0, $v1
    sh $v0, 0x2($s0)
.L801B86EC:
    lh $v0, 0x14($s0)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B8708
     addiu $v0, $v1, -0x1
    sh $v0, 0x14($s0)
.L801B8708:
    lhu $v0, 0x16($s0)
    lh $a0, 0x12($s0)
    sll $v1, $v0, 16
    sra $v1, $v1, 21
    addu $v0, $v0, $v1
    beq $a0, $zero, .L801B875C
     sh $v0, 0x16($s0)
    lhu $v0, 0xC($s0)
    lhu $v1, 0x10($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    bgez $a0, .L801B8794
     sh $v0, 0xE($s0)
    lhu $v0, 0x12($s0)
    j .L801B878C
     sh $zero, 0xC($s0)
.L801B875C:
    lhu $v1, 0xC($s0)
    lhu $a0, 0x10($s0)
    lhu $v0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v1, $v1, $a0
    subu $v0, $v0, $a1
    sh $v0, 0xE($s0)
    sll $v0, $v0, 16
    bgez $v0, .L801B8794
     sh $v1, 0xC($s0)
    lhu $v0, 0x12($s0)
    sh $zero, 0xE($s0)
.L801B878C:
    xori $v0, $v0, 0x1
    sh $v0, 0x12($s0)
.L801B8794:
    addiu $a0, $s1, 0x20
    addiu $a1, $s1, 0x54
    lhu $v0, 0x16($s0)
    addiu $a2, $s1, 0x74
    sh $v0, 0x50($s1)
    sh $v0, 0x48($s1)
    sh $v0, 0x40($s1)
    addu $v0, $t3, $t0
    sh $v0, 0x4($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x54($s1)
    addu $v0, $t4, $a3
    sh $v0, 0x6($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x58($s1)
    addu $v0, $t5, $t2
    sh $v0, 0x8($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal ApplyMatrixLV
     sw $v0, 0x5C($s1)
    addiu $a0, $s1, 0x40
    lw $v0, 0x74($s1)
    lw $v1, 0x34($s1)
    lw $a1, 0x38($s1)
    lw $a2, 0x3C($s1)
    addu $v0, $v0, $v1
    sw $v0, 0x74($s1)
    lw $v0, 0x78($s1)
    lw $v1, 0x7C($s1)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sw $v0, 0x78($s1)
    jal SetRotMatrix
     sw $v1, 0x7C($s1)
    jal SetTransMatrix
     addiu $a0, $s1, 0x60
    addiu $a0, $s1, 0x80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B8858:
    addiu $s0, $s0, 0x18
    addiu $v0, $s2, 0x2850
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B8424
     nop
    lw $ra, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_hades 801B8888 RunHadesCauldronCloud
# WHAT IT DOES: A task that lets smoke with currents rise from the cauldron. Only a task that nothing starts starts it.
# HOW: The same smoke as that over the enemies, but the puffs begin on a circle at the cauldron. New ones come for 40 frames.
# Entry: nothing; the running task. Exit: the task ends after 68 frames.
.section .text.RunHadesCauldronCloud, "ax", @progbits
.globl RunHadesCauldronCloud
RunHadesCauldronCloud:
    addiu $sp, $sp, -0x40
    lui $a1, %hi(hades_view)
    addiu $a1, $a1, %lo(hades_view)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    sw $v0, 0x0($a0)
    sw $v1, 0x4($a0)
    lw $v0, 0x8($a1)
    lw $v1, 0xC($a1)
    sw $v0, 0x8($a0)
    sw $v1, 0xC($a0)
    lw $v0, 0x10($a1)
    lw $v1, 0x14($a1)
    sw $v0, 0x10($a0)
    sw $v1, 0x14($a0)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x18($a0)
    sw $v1, 0x1C($a0)
    lui $a0, 0x2E68
    ori $a0, $a0, 0x6868
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    lui $a3, %hi(smoke_currents)
    addiu $a3, $a3, %lo(smoke_currents)
    lui $a2, %hi(D_1F800010)
    sw $s6, 0x30($sp)
    lui $s6, %hi(particles)
    lw $s6, %lo(particles)($s6)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(smoke_sprite)
    addiu $v0, $v0, %lo(smoke_sprite)
    lui $at, %hi(D_1F800080)
    sw $v0, %lo(D_1F800080)($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $fp, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(D_1F80004E)
    sh $zero, %lo(D_1F80004E)($at)
    lui $at, %hi(D_1F80004C)
    sh $zero, %lo(D_1F80004C)($at)
    lui $at, %hi(D_1F80004A)
    sh $zero, %lo(D_1F80004A)($at)
    lui $at, %hi(D_1F800046)
    sh $zero, %lo(D_1F800046)($at)
    lui $at, %hi(D_1F800044)
    sh $zero, %lo(D_1F800044)($at)
    lui $at, %hi(D_1F800042)
    sh $zero, %lo(D_1F800042)($at)
    lui $at, %hi(D_1F800084)
    sw $a0, %lo(D_1F800084)($at)
    sll $v1, $v1, 5
    addu $s4, $v1, $v0
.L801B8984:
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    lwl $a0, 0xB($a3)
    lwr $a0, 0x8($a3)
    lwl $a1, 0xF($a3)
    lwr $a1, 0xC($a3)
    swl $v0, %lo(D_1F80008F)($a2)
    swr $v0, %lo(D_1F80008C)($a2)
    swl $v1, %lo(D_1F800093)($a2)
    swr $v1, %lo(D_1F800090)($a2)
    swl $a0, %lo(D_1F800097)($a2)
    swr $a0, %lo(D_1F800094)($a2)
    swl $a1, %lo(D_1F80009B)($a2)
    swr $a1, %lo(D_1F800098)($a2)
    addiu $a3, $a3, 0x10
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x14
    bne $v0, $zero, .L801B8984
     addiu $a2, $a2, %lo(D_1F800010)
    addu $a0, $s6, $zero
    jal DrawHadesSmokeCloud
     lui $a1, 0x1F80
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x44
    bne $v0, $zero, .L801B89FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B89FC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B8D14
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x28
    beq $v0, $zero, .L801B8D04
     nop
    jal func_80042DA8
     ori $fp, $zero, 0x1810
    lh $a0, 0x2($s4)
    ori $v1, $zero, 0x3C
    subu $v1, $v1, $a0
    bgez $v1, .L801B8A44
     addu $a1, $v0, $zero
    addiu $v1, $v1, 0x7
.L801B8A44:
    lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $a1, $v0
    sra $a0, $v1, 3
    sra $v0, $a1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $a1, $v0
    addu $s7, $a0, $v0
    blez $s7, .L801B8D04
     addu $s3, $zero, $zero
    lui $s5, 0x2AAA
    ori $s5, $s5, 0xAAAB
    addu $s0, $zero, $zero
.L801B8A88:
    addu $v1, $s6, $zero
.L801B8A8C:
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L801B8AB0
     slti $v0, $s0, 0x1AE
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x1AE
    bne $v0, $zero, .L801B8A8C
     addiu $v1, $v1, 0x18
    slti $v0, $s0, 0x1AE
.L801B8AB0:
    beq $v0, $zero, .L801B8D04
     nop
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    addu $a0, $v0, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    bgez $v1, .L801B8AE0
     addu $s2, $v0, $s6
    addiu $a0, $v1, 0x7
.L801B8AE0:
    sra $v0, $a0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x0($s2)
    mult $v0, $s5
    lhu $a1, 0x0($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, 0x18
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x2($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B8B3C
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFFF
.L801B8B3C:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042DA8
     subu $s0, $v1, $v0
    lui $v1, 0x473C
    ori $v1, $v1, 0x1AB7
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addiu $s1, $v0, 0x3C
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x4($s2)
    lui $v1, 0x7728
    ori $v1, $v1, 0x773
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1E
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0x6($s2)
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x8($s2)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0x6
    ori $v1, $zero, 0x80
    div $zero, $v1, $s1
    bne $s1, $zero, .L801B8C48
     nop
    break 7
.L801B8C48:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B8C60
     lui $at, 0x8000
    bne $v1, $at, .L801B8C60
     nop
    break 6
.L801B8C60:
    mflo $v1
    sh $zero, 0xE($s2)
    sh $zero, 0x12($s2)
    ori $v0, $zero, 0x80
    sh $v0, 0xC($s2)
    jal func_80042DA8
     sh $v1, 0x10($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x16
    jal func_80042DA8
     sh $v0, 0x14($s2)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 11
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 9
    subu $v0, $v0, $a0
    addiu $s0, $v0, 0x800
    mult $fp, $s0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s2)
    slt $v0, $s3, $s7
    bne $v0, $zero, .L801B8A88
     addu $s0, $zero, $zero
.L801B8D04:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B8D14:
    lw $ra, 0x3C($sp)
    lw $fp, 0x38($sp)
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

# @routine m_hades 801B9378 RunHadesSmokeCloud
# WHAT IT DOES: A task that covers the enemies with smoke.
# HOW: Copies the currents and the view of Hades' space to the fast RAM and draws the smoke with them. For 40 frames new puffs begin
#      anywhere in a wide box before him, fewer and fewer in a frame.
# Entry: nothing; the running task. Exit: the task ends after 68 frames.
.section .text.RunHadesSmokeCloud, "ax", @progbits
.globl RunHadesSmokeCloud
RunHadesSmokeCloud:
    addiu $sp, $sp, -0x38
    lui $a1, %hi(hades_view)
    addiu $a1, $a1, %lo(hades_view)
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    sw $v0, 0x0($a0)
    sw $v1, 0x4($a0)
    lw $v0, 0x8($a1)
    lw $v1, 0xC($a1)
    sw $v0, 0x8($a0)
    sw $v1, 0xC($a0)
    lw $v0, 0x10($a1)
    lw $v1, 0x14($a1)
    sw $v0, 0x10($a0)
    sw $v1, 0x14($a0)
    lw $v0, 0x18($a1)
    lw $v1, 0x1C($a1)
    sw $v0, 0x18($a0)
    sw $v1, 0x1C($a0)
    lui $a0, 0x2E68
    ori $a0, $a0, 0x6868
    sw $s1, 0x1C($sp)
    addu $s1, $zero, $zero
    lui $a3, %hi(smoke_currents)
    addiu $a3, $a3, %lo(smoke_currents)
    lui $a2, %hi(D_1F800010)
    sw $s4, 0x28($sp)
    lui $s4, %hi(particles)
    lw $s4, %lo(particles)($s4)
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(smoke_sprite)
    addiu $v0, $v0, %lo(smoke_sprite)
    lui $at, %hi(D_1F800080)
    sw $v0, %lo(D_1F800080)($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(D_1F80004E)
    sh $zero, %lo(D_1F80004E)($at)
    lui $at, %hi(D_1F80004C)
    sh $zero, %lo(D_1F80004C)($at)
    lui $at, %hi(D_1F80004A)
    sh $zero, %lo(D_1F80004A)($at)
    lui $at, %hi(D_1F800046)
    sh $zero, %lo(D_1F800046)($at)
    lui $at, %hi(D_1F800044)
    sh $zero, %lo(D_1F800044)($at)
    lui $at, %hi(D_1F800042)
    sh $zero, %lo(D_1F800042)($at)
    lui $at, %hi(D_1F800084)
    sw $a0, %lo(D_1F800084)($at)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
.L801B946C:
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    lwl $a0, 0xB($a3)
    lwr $a0, 0x8($a3)
    lwl $a1, 0xF($a3)
    lwr $a1, 0xC($a3)
    swl $v0, %lo(D_1F80008F)($a2)
    swr $v0, %lo(D_1F80008C)($a2)
    swl $v1, %lo(D_1F800093)($a2)
    swr $v1, %lo(D_1F800090)($a2)
    swl $a0, %lo(D_1F800097)($a2)
    swr $a0, %lo(D_1F800094)($a2)
    swl $a1, %lo(D_1F80009B)($a2)
    swr $a1, %lo(D_1F800098)($a2)
    addiu $a3, $a3, 0x10
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x14
    bne $v0, $zero, .L801B946C
     addiu $a2, $a2, %lo(D_1F800010)
    addu $a0, $s4, $zero
    jal DrawHadesSmokeCloud
     lui $a1, 0x1F80
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x44
    bne $v0, $zero, .L801B94E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B94E4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B97F4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x28
    beq $v0, $zero, .L801B97E4
     nop
    jal func_80042DA8
     addu $s1, $zero, $zero
    lui $a2, 0x2AAA
    ori $a2, $a2, 0xAAAB
    lh $a0, 0x2($s2)
    ori $v1, $zero, 0x50
    subu $v1, $v1, $a0
    mult $v1, $a2
    mfhi $a1
    mult $v0, $a2
    sra $v1, $v1, 31
    subu $a1, $a1, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addu $s5, $a1, $v0
    blez $s5, .L801B97E4
     ori $s6, $zero, 0x1810
    lui $s3, 0x9249
    ori $s3, $s3, 0x2493
    addu $s0, $zero, $zero
.L801B9570:
    addu $v1, $s4, $zero
.L801B9574:
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L801B9598
     slti $v0, $s0, 0x1AE
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x1AE
    bne $v0, $zero, .L801B9574
     addiu $v1, $v1, 0x18
    slti $v0, $s0, 0x1AE
.L801B9598:
    beq $v0, $zero, .L801B97E4
     nop
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    addu $a0, $v0, $zero
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    bgez $v1, .L801B95C8
     addu $s0, $v0, $s4
    addiu $a0, $v1, 0x7
.L801B95C8:
    sra $v0, $a0, 3
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x0($s0)
    mult $v0, $s3
    lhu $a1, 0x0($s0)
    sra $a0, $v0, 31
    addiu $a1, $a1, 0x10
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x2($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xFA0
    jal func_80042DA8
     sh $v0, 0x4($s0)
    lui $v1, 0x7CD4
    ori $v1, $v1, 0x9A17
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x3AC
    jal func_80042DA8
     sh $v0, 0x6($s0)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $v0, $v1
    sra $v1, $v0, 31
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
    addiu $v0, $v0, 0x190
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x8($s0)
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
    addiu $v0, $v0, 0x6
    ori $v1, $zero, 0x80
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B972C
     nop
    break 7
.L801B972C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B9744
     lui $at, 0x8000
    bne $v1, $at, .L801B9744
     nop
    break 6
.L801B9744:
    mflo $v1
    sh $zero, 0xE($s0)
    sh $zero, 0x12($s0)
    ori $v0, $zero, 0x80
    sh $v0, 0xC($s0)
    jal func_80042DA8
     sh $v1, 0x10($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x16
    jal func_80042DA8
     sh $v0, 0x14($s0)
    mult $v0, $s3
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 11
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 9
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x800
    mult $s6, $v0
    addiu $s1, $s1, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s0)
    slt $v0, $s1, $s5
    bne $v0, $zero, .L801B9570
     addu $s0, $zero, $zero
.L801B97E4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B97F4:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_hades 801B9820 StartHadesCauldronCloud
# WHAT IT DOES: A task that starts the cauldron's smoke with currents after two frames. Nothing is known to start it.
# HOW: Empties the places of all puffs.
# Entry: nothing; the running task. Exit: the task ends with that start.
.section .text.StartHadesCauldronCloud, "ax", @progbits
.globl StartHadesCauldronCloud
StartHadesCauldronCloud:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L801B98A8
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B9898
     nop
    lui $a0, %hi(RunHadesCauldronCloud)
    addiu $a0, $a0, %lo(RunHadesCauldronCloud)
    jal StartEffectTask
     nop
    lui $v0, %hi(particles)
    lw $v0, %lo(particles)($v0)
    ori $v1, $zero, 0x1AD
    addiu $v0, $v0, 0x2838
.L801B9880:
    sh $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B9880
     addiu $v0, $v0, -0x18
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B9898:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B98A8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_hades 801B9960 StartHadesSmokeCloud
# WHAT IT DOES: A task that starts the smoke over the enemies after two frames.
# HOW: It empties the places of the cauldron's spray, not those of the puffs, which keep what the dust before them left there.
# Entry: nothing; the running task. Exit: the task ends with that start.
.section .text.StartHadesSmokeCloud, "ax", @progbits
.globl StartHadesSmokeCloud
StartHadesSmokeCloud:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L801B99F0
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B99E0
     nop
    lui $a0, %hi(RunHadesSmokeCloud)
    addiu $a0, $a0, %lo(RunHadesSmokeCloud)
    jal StartEffectTask
     nop
    lui $v0, %hi(particles)
    lw $v0, %lo(particles)($v0)
    ori $v1, $zero, 0x12B
    addiu $v0, $v0, 0x2560
.L801B99C0:
    lui $at, 0x1
    addu $at, $v0, $at
    sh $zero, -0x60A0($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B99C0
     addiu $v0, $v0, -0x20
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B99E0:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B99F0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
