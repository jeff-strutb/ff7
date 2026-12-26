# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_titan 801B4910 LeadTitanSummon
# WHAT IT DOES: Leads the summon: starts each part of the show in its frame.
# HOW: In frame 3 the ground is copied. Then the ground breaks and shakes, Titan appears, takes hold of the ground, which is copied again from
#      another place, and lifts the slab with the enemies on it. When it is down they get their own places back, the ground shakes
#      hard, and the targets are shown as hit. At the end the stage shows as before.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.LeadTitanSummon, "ax", @progbits
.globl LeadTitanSummon
LeadTitanSummon:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B4CA8
     addu $s1, $v0, $s2
    lh $s0, 0x2($s1)
    nop
    slti $v0, $s0, 0x4
    beq $v0, $zero, .L801B4974
     ori $v0, $zero, 0x3
    bne $s0, $v0, .L801B4C98
     nop
    lui $a0, %hi(titan_view_a)
    addiu $a0, $a0, %lo(titan_view_a)
    j .L801B4A94
     nop
.L801B4974:
    addiu $s0, $s0, -0x4
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B49CC
     nop
    bne $s0, $zero, .L801B4AF0
     ori $v0, $zero, 0xA
    lui $a0, %hi(BreakTitanGroundTask)
    addiu $a0, $a0, %lo(BreakTitanGroundTask)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0xA
    jal ShakeTitanCamera
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x14B
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x149
    jal PlayEffectSound
     ori $a3, $zero, 0x14A
    j .L801B4AF0
     ori $v0, $zero, 0xA
.L801B49CC:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0x19
    beq $v0, $zero, .L801B4A3C
     nop
    bne $s0, $zero, .L801B4C98
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x22
    lui $v1, %hi(D_801D3DA0)
    lhu $v1, %lo(D_801D3DA0)($v1)
    ori $a1, $zero, 0x40
    sh $zero, 0x6($v0)
    sh $v1, 0x4($v0)
    lui $v1, %hi(D_801D3DA8)
    lhu $v1, %lo(D_801D3DA8)($v1)
    ori $a2, $zero, 0x14C
    sh $v1, 0x8($v0)
    lui $v1, %hi(D_801D35B6)
    lhu $v1, %lo(D_801D35B6)($v1)
    ori $a3, $zero, 0x14D
    xori $v1, $v1, 0x800
    sh $v1, 0x10($v0)
    ori $v0, $zero, 0x14E
    jal PlayEffectSound
     sw $v0, 0x10($sp)
    j .L801B4C98
     nop
.L801B4A3C:
    addiu $s0, $s0, -0x19
    slti $v0, $s0, 0x14
    bne $v0, $zero, .L801B4C98
     addiu $s0, $s0, -0x14
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B4A68
     ori $v0, $zero, 0xA
    bne $s0, $v0, .L801B4C98
     ori $a0, $zero, 0xA
    j .L801B4AF8
     nop
.L801B4A68:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B4C98
     addiu $s0, $s0, -0xA
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B4AAC
     ori $v0, $zero, 0x9
    bne $s0, $v0, .L801B4C98
     nop
    lui $a0, %hi(titan_view_b)
    addiu $a0, $a0, %lo(titan_view_b)
.L801B4A94:
    lui $a1, %hi(titan_copy_area)
    addiu $a1, $a1, %lo(titan_copy_area)
    jal CopyTitanGroundTextures
     nop
    j .L801B4C98
     nop
.L801B4AAC:
    addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x1E
    beq $v0, $zero, .L801B4B08
     nop
    bne $s0, $zero, .L801B4AF0
     ori $v0, $zero, 0xA
    lui $a0, %hi(LiftTitanSlabTask)
    addiu $a0, $a0, %lo(LiftTitanSlabTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s2
    ori $v1, $zero, 0x1388
    sh $zero, 0x4($v0)
    sh $zero, 0x6($v0)
    sh $v1, 0x8($v0)
    ori $v0, $zero, 0xA
.L801B4AF0:
    bne $s0, $v0, .L801B4C98
     addu $a0, $zero, $zero
.L801B4AF8:
    jal ShakeTitanCamera
     addu $a1, $zero, $zero
    j .L801B4C98
     nop
.L801B4B08:
    addiu $s0, $s0, -0x1E
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801B4C98
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B4B58
     nop
    bne $s0, $zero, .L801B4C98
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    ori $v0, $zero, 0x151
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x14F
    jal PlayEffectSound
     ori $a3, $zero, 0x150
    j .L801B4C98
     nop
.L801B4B58:
    addiu $s0, $s0, -0xF
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B4C98
     addiu $s0, $s0, -0xA
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L801B4C98
     addiu $s0, $s0, -0x5
    slti $v0, $s0, 0xF
    beq $v0, $zero, .L801B4C2C
     nop
    bne $s0, $zero, .L801B4C98
     addu $s0, $zero, $zero
    lui $t0, %hi(D_80151A4C)
    addiu $t0, $t0, %lo(D_80151A4C)
    lui $a3, %hi(titan_actor_places)
    addiu $a3, $a3, %lo(titan_actor_places)
    addu $a2, $zero, $zero
.L801B4B9C:
    lui $v0, %hi(titan_lifted)
    lw $v0, %lo(titan_lifted)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B4BE8
     addiu $s0, $s0, 0x1
    lwl $v0, 0x3($a3)
    lwr $v0, 0x0($a3)
    lwl $v1, 0x7($a3)
    lwr $v1, 0x4($a3)
    swl $v0, 0x3($t0)
    swr $v0, 0x0($t0)
    swl $v1, 0x7($t0)
    swr $v1, 0x4($t0)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
.L801B4BE8:
    addiu $t0, $t0, 0xB9C
    addiu $a3, $a3, 0x8
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B4B9C
     addiu $a2, $a2, 0xB9C
    ori $a0, $zero, 0x64
    jal ShakeTitanCamera
     ori $a1, $zero, 0x6
    ori $v0, $zero, 0x154
    sw $v0, 0x10($sp)
    ori $a0, $zero, 0x22
    ori $a1, $zero, 0x40
    ori $a2, $zero, 0x152
    jal PlayEffectSound
     ori $a3, $zero, 0x153
    j .L801B4C98
     nop
.L801B4C2C:
    addiu $s0, $s0, -0x14
    slti $v0, $s0, 0x14
    beq $v0, $zero, .L801B4C80
     addu $a0, $zero, $zero
    bne $s0, $zero, .L801B4C98
     addu $s0, $zero, $zero
.L801B4C44:
    lui $v0, %hi(titan_targets)
    lw $v0, %lo(titan_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B4C68
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B4C68:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L801B4C98
     nop
    j .L801B4C44
     nop
.L801B4C80:
    jal ShakeTitanCamera
     addu $a1, $zero, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_hide_flags)
    sb $zero, %lo(stage_hide_flags)($at)
    sh $v0, 0x0($s1)
.L801B4C98:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B4CA8:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_titan 801B5190 StageTitanSummon
# WHAT IT DOES: Sets the summon up.
# HOW: The scene stands 3000 from the targets' middle, away from the attacker, and is turned round when the attacker is on the other side. Notes
#      where every enemy stands, and which are lifted: those that are there, and those that share their place with one of them. Gets the pieces
#      ready, starts the timetable and one of the two camera scripts by chance, and hides a part of the stage.
# Entry: the targets as bits, who summons. Exit: nothing.
.section .text.StageTitanSummon, "ax", @progbits
.globl StageTitanSummon
StageTitanSummon:
    addiu $sp, $sp, -0x68
    sw $s0, 0x58($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x5C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(titan_textures)
    addiu $a0, $a0, %lo(titan_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x60($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(titan_black_area)
    addiu $a0, $a0, %lo(titan_black_area)
    lui $a1, %hi(titan_black_pixels)
    addiu $a1, $a1, %lo(titan_black_pixels)
    jal ImageQueueLoad
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(D_801D3DA4)
    sw $zero, %lo(D_801D3DA4)($at)
    lui $at, %hi(D_801D3DA0)
    sw $zero, %lo(D_801D3DA0)($at)
    lui $at, %hi(titan_targets)
    sw $a0, %lo(titan_targets)($at)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lh $v1, 0x14($sp)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B5258
     addiu $v0, $v1, 0xBB8
    lui $at, %hi(D_801D3DA8)
    sw $v0, %lo(D_801D3DA8)($at)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801D35B6)
    sh $v0, %lo(D_801D35B6)($at)
    j .L801B5264
     nop
.L801B5258:
    addiu $v0, $v1, -0xBB8
    lui $at, %hi(D_801D3DA8)
    sw $v0, %lo(D_801D3DA8)($at)
.L801B5264:
    lui $a0, %hi(titan_scene_turn)
    addiu $a0, $a0, %lo(titan_scene_turn)
    lui $a1, %hi(titan_scene_matrix)
    addiu $a1, $a1, %lo(titan_scene_matrix)
    jal RotMatrixYXZ
     nop
    jal PrepareTitanGroundPieces
     nop
    jal PrepareTitanSlabPieces
     nop
    lui $a0, %hi(LeadTitanSummon)
    addiu $a0, $a0, %lo(LeadTitanSummon)
    jal StartEffectTask
     nop
    ori $a3, $zero, 0x4
    ori $t4, $zero, 0x1
    ori $t0, $zero, 0x2E70
    lui $v0, %hi(hitTargetMask)
    lh $v0, %lo(hitTargetMask)($v0)
    lui $t3, %hi(D_801D3DD4)
    addiu $t3, $t3, %lo(D_801D3DD4)
    lui $at, %hi(titan_lifted)
    sw $v0, %lo(titan_lifted)($at)
.L801B52C0:
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $t0
    lwl $v0, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $t0
    lwr $v0, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $t0
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $t0
    lwr $v1, 0x0($at)
    swl $v0, 0x3($t3)
    swr $v0, 0x0($t3)
    swl $v1, 0x7($t3)
    swr $v1, 0x4($t3)
    lui $v1, %hi(hitTargetMask)
    lh $v1, %lo(hitTargetMask)($v1)
    nop
    srav $v0, $v1, $a3
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B53D4
     nop
    ori $a0, $zero, 0x4
    addu $t2, $v1, $zero
    addu $a2, $t0, $zero
    sllv $t1, $t4, $a3
    ori $a1, $zero, 0x2E70
.L801B5340:
    beq $a3, $a0, .L801B53C4
     srav $v0, $t2, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B53C4
     nop
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B53C4
     nop
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B53C4
     nop
    lui $v0, %hi(titan_lifted)
    lw $v0, %lo(titan_lifted)($v0)
    nop
    or $v0, $t1, $v0
    lui $at, %hi(titan_lifted)
    sw $v0, %lo(titan_lifted)($at)
.L801B53C4:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B5340
     addiu $a1, $a1, 0xB9C
.L801B53D4:
    addiu $t0, $t0, 0xB9C
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L801B52C0
     addiu $t3, $t3, 0x8
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x100
    lui $a0, %hi(titan_camera_script_b)
    addiu $a0, $a0, %lo(titan_camera_script_b)
    beq $v0, $zero, .L801B540C
     nop
    lui $a0, %hi(titan_camera_script_a)
    addiu $a0, $a0, %lo(titan_camera_script_a)
.L801B540C:
    lui $a1, %hi(titan_scene_matrix)
    addiu $a1, $a1, %lo(titan_scene_matrix)
    jal StartTitanCameraScript
     addu $a2, $s1, $zero
    lui $a0, %hi(titan_targets)
    lw $a0, %lo(titan_targets)($a0)
    lui $a1, %hi(hitTargetMask)
    lh $a1, %lo(hitTargetMask)($a1)
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    lui $a2, %hi(titan_lifted)
    lw $a2, %lo(titan_lifted)($a2)
    ori $v0, $v0, 0x8
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    jal MagicNothing
     nop
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
