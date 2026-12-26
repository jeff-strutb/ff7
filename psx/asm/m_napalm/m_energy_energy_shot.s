# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_napalm 801B0D2C DrawNapalmRing
# WHAT IT DOES: Draws the ring that spreads from the place that was hit.
# HOW: The ring grows from nothing and fades out in 15 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawNapalmRing, "ax", @progbits
.globl DrawNapalmRing
DrawNapalmRing:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(napalm_ring_turn)
    addiu $a0, $a0, %lo(napalm_ring_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    jal RotMatrix
     addu $s1, $v0, $v1
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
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
    lui $v1, %hi(D_801D8872)
    addiu $v1, $v1, %lo(D_801D8872)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(napalm_packet_pointer)
    lw $a3, %lo(napalm_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 8
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(napalm_packet_pointer)
    sw $v0, %lo(napalm_packet_pointer)($at)
    bne $v1, $zero, .L801B0E5C
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0E5C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E5C:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_napalm 801B1884 StartNapalmOnTargets
# WHAT IT DOES: Starts Napalm.
# HOW: Starts the task that changes the packet buffers, loads the textures and lets the attacks on the targets follow each other, 4 frames apart.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartNapalmOnTargets, "ax", @progbits
.globl StartNapalmOnTargets
StartNapalmOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(NapalmPacketBufferTask)
    addiu $a0, $a0, %lo(NapalmPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(napalm_textures)
    addiu $a0, $a0, %lo(napalm_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartNapalmOnTarget)
    addiu $a3, $a3, %lo(StartNapalmOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
