# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_refrec 801B0020 DrawReflectShield
# WHAT IT DOES: Draws one shield and makes it larger.
# HOW: It goes to black in the second half of its 16 frames, by no less than the effect's least fade.
# Entry: nothing; the running task holds the place, the turn (step), the size in valueC and its growth in stepC. Exit: the packet pointer moves on.
.section .text.DrawReflectShield, "ax", @progbits
.globl DrawReflectShield
DrawReflectShield:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x14($s1)
    lui $v0, %hi(reflect_size)
    lw $v0, %lo(reflect_size)($v0)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    sw $v0, 0x10($sp)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0090
     addiu $v0, $v1, -0x8
    j .L801B0094
     addu $s2, $zero, $zero
.L801B0090:
    sll $s2, $v0, 9
.L801B0094:
    ori $v0, $zero, 0x1000
    lui $v1, %hi(reflect_fade_floor)
    lw $v1, %lo(reflect_fade_floor)($v1)
    subu $v0, $v0, $s2
    mult $v0, $v1
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrixYXZ
     addu $s2, $s2, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addiu $a1, $sp, 0x10
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801B0C0A)
    addiu $v0, $v0, %lo(D_801B0C0A)
    addiu $a0, $v0, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(reflect_packets)
    lw $a3, %lo(reflect_packets)($a3)
    ori $a2, $zero, 0xC
    sh $s2, 0x0($v0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(reflect_packets)
    sw $v0, %lo(reflect_packets)($at)
    bne $v1, $zero, .L801B01A4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B0190
     addiu $v0, $zero, -0x1
    j .L801B01A4
     sh $v0, 0x0($s1)
.L801B0190:
    lhu $v0, 0x14($s1)
    lhu $v1, 0x16($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s1)
.L801B01A4:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_refrec 801B01C0 RunReflect
# WHAT IT DOES: Runs Reflect at one target.
# HOW: A shield starts in frames 0, 8 and 16; each grows faster than the one before. The target is treated as hit in frame 24, and the task ends.
# Entry: nothing; the running task holds the place, the turn (step) and the target in valueD. Exit: nothing.
.section .text.RunReflect, "ax", @progbits
.globl RunReflect
RunReflect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0390
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B026C
     nop
    lui $a0, %hi(DrawReflectShield)
    addiu $a0, $a0, %lo(DrawReflectShield)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
    ori $v0, $zero, 0x200
    sh $v0, 0x14($a2)
    ori $v0, $zero, 0x160
    sh $v0, 0x16($a2)
.L801B026C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B02EC
     ori $v0, $zero, 0x10
    lui $a0, %hi(DrawReflectShield)
    addiu $a0, $a0, %lo(DrawReflectShield)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
    ori $v0, $zero, 0x200
    sh $v0, 0x14($a2)
    ori $v0, $zero, 0x180
    sh $v0, 0x16($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x10
.L801B02EC:
    bne $v1, $v0, .L801B035C
     nop
    lui $a0, %hi(DrawReflectShield)
    addiu $a0, $a0, %lo(DrawReflectShield)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
    ori $v0, $zero, 0x200
    sh $v0, 0x14($a2)
    ori $v0, $zero, 0x1A0
    sh $v0, 0x16($a2)
.L801B035C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L801B0380
     nop
    lh $a0, 0x18($s0)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0380:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0390:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_refrec 801B03A8 StartReflectOnTarget
# WHAT IT DOES: Starts Reflect at one target.
# HOW: Starts the task that runs it, at the edge of the target's body on the side it faces, with the target's own turn.
# Entry: target. Exit: nothing.
.section .text.StartReflectOnTarget, "ax", @progbits
.globl StartReflectOnTarget
StartReflectOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunReflect)
    addiu $a0, $a0, %lo(RunReflect)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $v0, %hi(battleModels)
    addiu $v0, $v0, %lo(battleModels)
    addu $s0, $s0, $v0
    lbu $a1, 0x2B($s0)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lh $a0, 0x162($s0)
    jal rsin
     nop
    lh $v1, 0x12($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lh $a0, 0x162($s0)
    jal rcos
     nop
    lh $v1, 0x12($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lwl $v0, 0x163($s0)
    lwr $v0, 0x160($s0)
    lwl $v1, 0x167($s0)
    lwr $v1, 0x164($s0)
    swl $v0, 0xF($s1)
    swr $v0, 0xC($s1)
    swl $v1, 0x13($s1)
    swr $v1, 0x10($s1)
    sh $s2, 0x18($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_refrec 801B050C StartReflectTasks
# WHAT IT DOES: Starts Reflect at all targets.
# HOW: Sets size and fade, starts the task that changes the packet buffer, starts the shields at every target without a pause and plays the sound.
# Entry: targets, caster. Exit: the shields' size and least fade.
.section .text.StartReflectTasks, "ax", @progbits
.globl StartReflectTasks
StartReflectTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(ReflectPacketBufferTask)
    addiu $a0, $a0, %lo(ReflectPacketBufferTask)
    ori $v0, $zero, 0x2000
    sw $ra, 0x18($sp)
    lui $at, %hi(reflect_size)
    sw $v0, %lo(reflect_size)($at)
    lui $at, %hi(reflect_fade_floor)
    sw $zero, %lo(reflect_fade_floor)($at)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartReflectOnTarget)
    addiu $a3, $a3, %lo(StartReflectOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x48
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
