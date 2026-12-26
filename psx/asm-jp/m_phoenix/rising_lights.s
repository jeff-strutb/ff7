# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B1E40 RunPhoenixRisingLight
# WHAT IT DOES: Draws one rising light for 15 frames.
# HOW: It gets slower all the time, and darker in the last five frames.
# Entry: nothing; the running task has the place, the step and the size. Exit: the packet pointer moves on.
.section .text.RunPhoenixRisingLight, "ax", @progbits
.globl RunPhoenixRisingLight
RunPhoenixRisingLight:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B1E8C
     lui $v0, 0x2E80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801EC700)
    sw $v0, %lo(D_801EC700)($at)
    j .L801B1EEC
     addiu $a0, $s0, 0x4
.L801B1E8C:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B1EE0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801EC702)
    sb $v0, %lo(D_801EC702)($at)
    lui $at, %hi(D_801EC701)
    sb $v0, %lo(D_801EC701)($at)
    lui $at, %hi(D_801EC700)
    sb $v0, %lo(D_801EC700)($at)
    j .L801B1EEC
     addiu $a0, $s0, 0x4
.L801B1EE0:
    addiu $v0, $zero, -0x1
    j .L801B1F6C
     sh $v0, 0x0($s0)
.L801B1EEC:
    lh $a1, 0x14($s0)
    jal SetPhoenixSpriteMatrix
     addu $a2, $zero, $zero
    lui $a0, %hi(phoenix_rising_light_request)
    addiu $a0, $a0, %lo(phoenix_rising_light_request)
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
    bne $v1, $zero, .L801B1F6C
     nop
    lhu $v0, 0x2($s0)
    lhu $a0, 0xE($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lhu $v0, 0x6($s0)
    lh $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0xE($s0)
.L801B1F6C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_phoenix 801B1F80 StartPhoenixRisingLights
# WHAT IT DOES: Starts three rising lights in each of 45 frames.
# HOW: Each gets any size, and any place between 500 and 1500 away from the middle.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartPhoenixRisingLights, "ax", @progbits
.globl StartPhoenixRisingLights
StartPhoenixRisingLights:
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
    bne $a0, $zero, .L801B2110
     addu $s5, $v0, $v1
    addu $s3, $zero, $zero
    lui $s4, 0x1062
    ori $s4, $s4, 0x4DD3
.L801B1FD0:
    lui $a0, %hi(RunPhoenixRisingLight)
    addiu $a0, $a0, %lo(RunPhoenixRisingLight)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $s2, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $s2, $v0
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x200
    jal func_80042BE0
     sh $v0, 0x14($s2)
    addu $s1, $v0, $zero
    mult $s1, $s4
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s1, $s1, $v0
    jal func_80042BE0
     addiu $s1, $s1, 0x1F4
    andi $s0, $v0, 0xFFF
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s1
    addu $a0, $s0, $zero
    addiu $v0, $zero, -0x1F4
    sh $v0, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x4($s2)
    mult $v0, $s1
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x8($s2)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    subu $v0, $zero, $v0
    sh $v0, 0xE($s2)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B1FD0
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B2110
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B2110:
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
