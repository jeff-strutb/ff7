# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_esna 801B0020 DrawEsunaSpark
# WHAT IT DOES: Draws one spark of Esuna and moves it on.
# HOW: It is bright for 13 frames and fades in four more. The way it goes is its turn put on a vector of its speed. The speed falls by an eighth in
#      each frame and the turn about z comes closer to -0x400.
# Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
.section .text.DrawEsunaSpark, "ax", @progbits
.globl DrawEsunaSpark
DrawEsunaSpark:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xD
    beq $v0, $zero, .L801B0070
     lui $s1, %hi(D_1F800004)
    j .L801B0098
     ori $v0, $zero, 0x80
.L801B0070:
    addiu $v1, $v1, -0xD
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B00B8
     sll $v0, $v1, 7
    subu $v0, $zero, $v0
    bgez $v0, .L801B0090
     nop
    addiu $v0, $v0, 0x3
.L801B0090:
    sra $v0, $v0, 2
    addiu $v0, $v0, -0x80
.L801B0098:
    lui $at, %hi(D_801B481E)
    sb $v0, %lo(D_801B481E)($at)
    lui $at, %hi(D_801B481D)
    sb $v0, %lo(D_801B481D)($at)
    lui $at, %hi(D_801B481C)
    sb $v0, %lo(D_801B481C)($at)
    j .L801B00C4
     addiu $a0, $s0, 0x8
.L801B00B8:
    addiu $v0, $zero, -0x1
    j .L801B01C4
     sh $v0, 0x0($s0)
.L801B00C4:
    lh $a1, 0x1A($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(esuna_spark_request)
    addiu $a0, $a0, %lo(esuna_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(esuna_packet_pointer)
    lw $a3, %lo(esuna_packet_pointer)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(esuna_packet_pointer)
    sw $v0, %lo(esuna_packet_pointer)($at)
    bne $v1, $zero, .L801B01C4
     addiu $a0, $s0, 0x10
    addu $a1, $s2, $zero
    lhu $v0, 0x2($s0)
    lhu $v1, 0x18($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sh $v1, %lo(D_1F800000)($s1)
    sh $zero, %lo(D_1F800002)($s1)
    jal RotMatrixYXZ
     sh $zero, %lo(D_1F800004)($s1)
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lhu $v0, %lo(D_1F800000)($s1)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x18($s0)
    lhu $a2, 0x1C($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lhu $v1, %lo(D_1F800002)($s1)
    lhu $v0, 0xA($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 20
    addu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    subu $a0, $a0, $v0
    lhu $a1, %lo(D_1F800004)($s1)
    addiu $v0, $zero, -0x400
    sh $a0, 0x18($s0)
    lh $a0, 0x14($s0)
    lhu $v1, 0x10($s0)
    subu $v0, $v0, $a0
    sra $v0, $v0, 2
    addu $a0, $a0, $v0
    addu $v1, $v1, $a2
    sll $a1, $a1, 16
    lhu $v0, 0xC($s0)
    sra $a1, $a1, 20
    sh $a0, 0x14($s0)
    sh $v1, 0x10($s0)
    addu $v0, $v0, $a1
    sh $v0, 0xC($s0)
.L801B01C4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_esna 801B01E0 RunEsuna
# WHAT IT DOES: Sends out the sparks from one target, then tells the battle of the hit.
# HOW: For ten frames it starts six sparks, or three when there are several targets. They are spread evenly round a circle that starts at a random
#      angle; speed, size and spin are random.
# Entry: nothing; the running task holds the target and its place. Exit: nothing.
.section .text.RunEsuna, "ax", @progbits
.globl RunEsuna
RunEsuna:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B03E0
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B03BC
     nop
    jal func_80042DA8
     addu $s1, $zero, $zero
    lui $a0, %hi(D_801B4826)
    addiu $a0, $a0, %lo(D_801B4826)
    lui $v1, %hi(esuna_sparks_per_frame)
    lw $v1, %lo(esuna_sparks_per_frame)($v1)
    andi $v0, $v0, 0xFFF
    blez $v1, .L801B03D0
     sh $v0, 0x0($a0)
    addiu $s4, $a0, -0x2
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B0264:
    lui $a0, %hi(DrawEsunaSpark)
    addiu $a0, $a0, %lo(DrawEsunaSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0xB($s2)
    lwr $v0, 0x8($s2)
    lwl $v1, 0xF($s2)
    lwr $v1, 0xC($s2)
    swl $v0, 0xB($s0)
    swr $v0, 0x8($s0)
    swl $v1, 0xF($s0)
    swr $v1, 0xC($s0)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B02C0
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B02C0:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    sh $v0, 0x1A($s0)
    lwl $v0, 0x3($s4)
    lwr $v0, 0x0($s4)
    lwl $v1, 0x7($s4)
    lwr $v1, 0x4($s4)
    swl $v0, 0x13($s0)
    swr $v0, 0x10($s0)
    swl $v1, 0x17($s0)
    swr $v1, 0x14($s0)
    jal func_80042DA8
     addiu $s1, $s1, 0x1
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    sll $v0, $v0, 4
    jal func_80042DA8
     sh $v0, 0x18($s0)
    mult $v0, $s3
    mfhi $a0
    lui $a2, %hi(esuna_sparks_per_frame)
    lw $a2, %lo(esuna_sparks_per_frame)($a2)
    ori $a1, $zero, 0x1000
    div $zero, $a1, $a2
    bne $a2, $zero, .L801B0358
     nop
    break 7
.L801B0358:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L801B0370
     lui $at, 0x8000
    bne $a1, $at, .L801B0370
     nop
    break 6
.L801B0370:
    mflo $a1
    sra $a0, $a0, 5
    sra $v1, $v0, 31
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    sh $v0, 0x1C($s0)
    lhu $v0, 0x2($s4)
    slt $a2, $s1, $a2
    addu $v0, $v0, $a1
    bne $a2, $zero, .L801B0264
     sh $v0, 0x2($s4)
    j .L801B03D0
     nop
.L801B03BC:
    lh $a0, 0x4($s2)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B03D0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B03E0:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_esna 801B0404 StartEsunaOnTarget
# WHAT IT DOES: Starts Esuna at one target.
# HOW: The task takes the place of the target's middle part, but on the ground. With more than three targets each one has the sound for itself.
# Entry: the target. Exit: nothing.
.section .text.StartEsunaOnTarget, "ax", @progbits
.globl StartEsunaOnTarget
StartEsunaOnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunEsuna)
    addiu $a0, $a0, %lo(RunEsuna)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addiu $s1, $s0, 0x8
    sh $a0, 0x4($s0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    lui $v0, %hi(esuna_target_count)
    lw $v0, %lo(esuna_target_count)($v0)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B04A4
     sh $zero, 0xA($s0)
    jal GetSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x8B
.L801B04A4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_esna 801B051C StartEsunaOnTargets
# WHAT IT DOES: Starts the spell Esuna.
# HOW: A single target gets twice as many sparks. Up to three targets are done all at once and share one sound, more of them ten frames apart.
# Entry: the targets as bits, the attacker. Exit: the number of targets and of sparks for each frame.
.section .text.StartEsunaOnTargets, "ax", @progbits
.globl StartEsunaOnTargets
StartEsunaOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(esuna_textures)
    addiu $a0, $a0, %lo(esuna_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(EsunaPacketBufferTask)
    addiu $a0, $a0, %lo(EsunaPacketBufferTask)
    jal StartEffectTask
     nop
    jal CountTargets
     addu $a0, $s0, $zero
    addu $a2, $v0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(esuna_target_count)
    sw $a2, %lo(esuna_target_count)($at)
    bne $a2, $v0, .L801B0580
     ori $v1, $zero, 0x3
    ori $v1, $zero, 0x6
.L801B0580:
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $a2, $a2, 0x4
    xori $a2, $a2, 0x1
    subu $a2, $zero, $a2
    lui $a3, %hi(StartEsunaOnTarget)
    addiu $a3, $a3, %lo(StartEsunaOnTarget)
    lui $at, %hi(esuna_sparks_per_frame)
    sw $v1, %lo(esuna_sparks_per_frame)($at)
    jal ForEachTarget
     andi $a2, $a2, 0xA
    lui $v0, %hi(esuna_target_count)
    lw $v0, %lo(esuna_target_count)($v0)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B05DC
     nop
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x8B
.L801B05DC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
