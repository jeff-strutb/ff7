# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_faira 801B0020 DrawFire2Flames
# WHAT IT DOES: Draws the flames of Fire 2 on one target.
# HOW: One model whose texture moves by a table of four steps and changes its page every eight frames. It gets brighter over 8 frames, stays so for 8
#      and fades in 8 more.
# Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
.section .text.DrawFire2Flames, "ax", @progbits
.globl DrawFire2Flames
DrawFire2Flames:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(fire2_flames_turn)
    addiu $a0, $a0, %lo(fire2_flames_turn)
    sw $s0, 0x50($sp)
    lui $s0, %hi(fire2_flames_matrix)
    addiu $s0, $s0, %lo(fire2_flames_matrix)
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lh $v0, 0xC($s1)
    addiu $a1, $sp, 0x40
    sw $v0, 0x48($sp)
    sw $v0, 0x44($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $at, %hi(D_801BD7DC)
    sw $v0, %lo(D_801BD7DC)($at)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    lui $at, %hi(D_801BD7E0)
    sw $v0, %lo(D_801BD7E0)($at)
    lh $v0, 0x8($s1)
    nop
    lui $at, %hi(D_801BD7E4)
    sw $v0, %lo(D_801BD7E4)($at)
    jal CompMatrix
     addiu $a2, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $s0, %hi(D_1F800000)
    lui $v0, %hi(fire2_flames_model)
    addiu $v0, $v0, %lo(fire2_flames_model)
    sw $v0, %lo(D_1F800000)($s0)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lhu $v0, 0x2($s1)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 1
    lui $at, %hi(fire2_texture_scrolls)
    addiu $at, $at, %lo(fire2_texture_scrolls)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_1F800008)
    sh $v0, %lo(D_1F800008)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0144
     slti $v0, $v1, 0x10
    addiu $v1, $v1, 0x1
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    j .L801B0198
     addu $a0, $s0, $zero
.L801B0144:
    beq $v0, $zero, .L801B015C
     ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    j .L801B0198
     addu $a0, $s0, $zero
.L801B015C:
    slti $v0, $v1, 0x18
    beq $v0, $zero, .L801B018C
     addiu $v0, $v1, -0xF
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    j .L801B0198
     addu $a0, $s0, $zero
.L801B018C:
    addiu $v0, $zero, -0x1
    j .L801B01F4
     sh $v0, 0x0($s1)
.L801B0198:
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire2_packet_pointer)
    lw $a3, %lo(fire2_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sh $zero, 0xE($a0)
    addiu $a1, $a1, 0x70
    srl $v0, $v0, 3
    andi $v0, $v0, 0x1
    ori $v0, $v0, 0x20
    jal DrawEffectModel
     sh $v0, 0xC($a0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(fire2_packet_pointer)
    sw $v0, %lo(fire2_packet_pointer)($at)
    bne $v1, $zero, .L801B01F4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B01F4:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_faira 801B020C StartFire2OnTarget
# WHAT IT DOES: Starts the flames of Fire 2 on one target and tells the battle of the hit.
# HOW: They stand on the ground below the target's middle part, as large as its body.
# Entry: the target. Exit: nothing.
.section .text.StartFire2OnTarget, "ax", @progbits
.globl StartFire2OnTarget
StartFire2OnTarget:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(DrawFire2Flames)
    addiu $a0, $a0, %lo(DrawFire2Flames)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s1, 0x14($sp)
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    addu $a0, $s0, $zero
    jal GetActorScaledRadius
     sh $zero, 0x6($s1)
    addu $v1, $v0, $zero
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0298
     nop
    ori $v1, $zero, 0x7FFF
.L801B0298:
    sh $v1, 0xC($s1)
    jal ShowTargetHit
     addu $a0, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_faira 801B031C StartFire2OnTargets
# WHAT IT DOES: Starts the spell Fire 2 on all its targets at once.
# HOW: Loads the textures, starts the task that changes the packet buffers, then the flames, and plays the sound from the targets' side.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartFire2OnTargets, "ax", @progbits
.globl StartFire2OnTargets
StartFire2OnTargets:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a0, %hi(fire2_textures)
    addiu $a0, $a0, %lo(fire2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(Fire2PacketBufferTask)
    addiu $a0, $a0, %lo(Fire2PacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartFire2OnTarget)
    addiu $a3, $a3, %lo(StartFire2OnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
