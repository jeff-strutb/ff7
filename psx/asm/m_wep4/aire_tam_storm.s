# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep4 801B2A4C RunAireTam
# WHAT IT DOES: Runs Aire Tam Storm: smoke and sparks, the light, the blast, the thrown targets and the sounds.
# HOW: On the first frame the smoke and the sparks on both sides of the attacker start. On frame 92 three rows of strips of light, white, blue and
#      green, are laid side by side across 6000, 5600 and 5200 units at the attacker, each strip with a random width. On frame 126 the blast starts:
#      one pillar at each target and the rest of six around the attacker. For the targets it takes the places of the first actors of the battle, not
#      of those in the list. From frame 128 to 132 ten rocks a frame fly up, and on frame 128 the targets are thrown into the air. The screen goes
#      white on frame 124 and comes back from frame 125. On frame 160 the mark that an effect has the camera is taken away and the task ends. It
#      halts while the battle is paused.
# Entry: nothing; the running task counts the frames, target is the next list of particles. Exit: the place of the attacker.
.section .text.RunAireTam, "ax", @progbits
.globl RunAireTam
RunAireTam:
    lui $a0, %hi(aire_tam_user)
    lw $a0, %lo(aire_tam_user)($a0)
    addiu $sp, $sp, -0x58
    sw $s2, 0x38($sp)
    lui $s2, %hi(aire_tam_user_place)
    addiu $s2, $s2, %lo(aire_tam_user_place)
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s2, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3900
     nop
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s7, $v0, $s0
    lh $v0, 0x2($s7)
    nop
    bne $v0, $zero, .L801B2B78
     nop
    lui $a0, %hi(RunAireTamSmoke)
    addiu $a0, $a0, %lo(RunAireTamSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x1C($s7)
    addu $s1, $v0, $s0
    sh $v1, 0x1C($s1)
    lhu $v0, 0x1C($s7)
    lui $a0, %hi(RunAireTamPlusSparks)
    addiu $a0, $a0, %lo(RunAireTamPlusSparks)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0x1C($s7)
    sll $v0, $v0, 5
    lhu $v1, 0x1C($s7)
    addu $s1, $v0, $s0
    sh $v1, 0x1C($s1)
    lhu $v0, 0x1C($s7)
    lui $a0, %hi(RunAireTamMinusSparks)
    addiu $a0, $a0, %lo(RunAireTamMinusSparks)
    addiu $v0, $v0, 0x1
    jal StartEffectTask
     sh $v0, 0x1C($s7)
    sll $v0, $v0, 5
    lhu $v1, 0x1C($s7)
    addu $s1, $v0, $s0
    sh $v1, 0x1C($s1)
    lhu $v0, 0x1C($s7)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x1C($s7)
.L801B2B78:
    lh $v1, 0x2($s7)
    ori $v0, $zero, 0x5C
    bne $v1, $v0, .L801B3018
     ori $v0, $zero, 0x7E
    addu $s5, $zero, $zero
    lhu $v0, 0x0($s2)
    lui $v1, %hi(D_801ECF88)
    lhu $v1, %lo(D_801ECF88)($v1)
    addiu $v0, $v0, -0xBB8
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801ECF86)
    lhu $v0, %lo(D_801ECF86)($v0)
    addiu $v1, $v1, 0xC8
    sh $v1, 0x14($sp)
    addiu $v0, $v0, 0xC8
    sh $v0, 0x12($sp)
.L801B2BB8:
    lui $a0, %hi(DrawAireTamWhiteLight)
    addiu $a0, $a0, %lo(DrawAireTamWhiteLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    addiu $v1, $zero, -0x2
    and $s2, $v0, $v1
    addu $v0, $s5, $s2
    slti $v0, $v0, 0x1771
    bne $v0, $zero, .L801B2C30
     ori $v0, $zero, 0x1772
    subu $s2, $v0, $s5
.L801B2C30:
    sh $s2, 0x14($s1)
    lhu $v0, 0x10($sp)
    sra $v1, $s2, 1
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x12($sp)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x10($sp)
    addu $s5, $s5, $s2
    addu $v0, $v0, $s2
    jal func_80042DA8
     sh $v0, 0x10($sp)
    bgez $v0, .L801B2C7C
     addu $a0, $v0, $zero
    addiu $a0, $v0, 0x7
.L801B2C7C:
    sra $a0, $a0, 3
    sll $a0, $a0, 3
    subu $a0, $v0, $a0
    addiu $a0, $a0, 0x14
    sll $a1, $a0, 16
    sra $a1, $a1, 16
    ori $v0, $zero, 0x1E
    lh $v1, 0x14($s1)
    subu $v0, $v0, $a1
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B2CB0
     nop
    break 7
.L801B2CB0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B2CC8
     lui $at, 0x8000
    bne $v1, $at, .L801B2CC8
     nop
    break 6
.L801B2CC8:
    mflo $v1
    sh $a0, 0x18($s1)
    slti $v0, $s5, 0x1770
    bne $v0, $zero, .L801B2BB8
     sh $v1, 0x1A($s1)
    addu $s5, $zero, $zero
    lui $v0, %hi(aire_tam_user_place)
    lhu $v0, %lo(aire_tam_user_place)($v0)
    lui $v1, %hi(D_801ECF88)
    lhu $v1, %lo(D_801ECF88)($v1)
    addiu $v0, $v0, -0xAF0
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801ECF86)
    lhu $v0, %lo(D_801ECF86)($v0)
    addiu $v1, $v1, 0x12C
    sh $v1, 0x14($sp)
    addiu $v0, $v0, 0x12C
    sh $v0, 0x12($sp)
.L801B2D10:
    lui $a0, %hi(DrawAireTamBlueLight)
    addiu $a0, $a0, %lo(DrawAireTamBlueLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a1, $a3, 5
    subu $a1, $a1, $v1
    sll $a0, $a1, 2
    addu $a0, $a0, $a1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    addiu $v1, $zero, -0x2
    and $s2, $v0, $v1
    addu $v0, $s5, $s2
    slti $v0, $v0, 0x15E1
    bne $v0, $zero, .L801B2D88
     ori $v0, $zero, 0x15E2
    subu $s2, $v0, $s5
.L801B2D88:
    sh $s2, 0x14($s1)
    lhu $v0, 0x10($sp)
    sra $v1, $s2, 1
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x12($sp)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x10($sp)
    nop
    addu $v0, $v0, $s2
    jal func_80042DA8
     sh $v0, 0x10($sp)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $a0, $v0, 31
    lh $a1, 0x14($s1)
    mfhi $a3
    subu $a0, $a3, $a0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    ori $v1, $zero, 0x1A
    subu $v1, $v1, $a0
    div $zero, $a1, $v1
    bne $v1, $zero, .L801B2E18
     nop
    break 7
.L801B2E18:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2E30
     lui $at, 0x8000
    bne $a1, $at, .L801B2E30
     nop
    break 6
.L801B2E30:
    mflo $a1
    addu $s5, $s5, $s2
    sh $v0, 0x18($s1)
    slti $v0, $s5, 0x15E0
    bne $v0, $zero, .L801B2D10
     sh $a1, 0x1A($s1)
    addu $s5, $zero, $zero
    lui $v0, %hi(aire_tam_user_place)
    lhu $v0, %lo(aire_tam_user_place)($v0)
    lui $v1, %hi(D_801ECF88)
    lhu $v1, %lo(D_801ECF88)($v1)
    addiu $v0, $v0, -0xA28
    sh $v0, 0x10($sp)
    lui $v0, %hi(D_801ECF86)
    lhu $v0, %lo(D_801ECF86)($v0)
    addiu $v1, $v1, 0x64
    sh $v1, 0x14($sp)
    addiu $v0, $v0, 0x12C
    sh $v0, 0x12($sp)
.L801B2E7C:
    lui $a0, %hi(DrawAireTamGreenLight)
    addiu $a0, $a0, %lo(DrawAireTamGreenLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xB4
    addiu $v1, $zero, -0x2
    and $s2, $v0, $v1
    addu $v0, $s5, $s2
    slti $v0, $v0, 0x1451
    bne $v0, $zero, .L801B2EF4
     ori $v0, $zero, 0x1452
    subu $s2, $v0, $s5
.L801B2EF4:
    sh $s2, 0x14($s1)
    lhu $v0, 0x10($sp)
    sra $v1, $s2, 1
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x12($sp)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x14($sp)
    nop
    sh $v0, 0x8($s1)
    lhu $v0, 0x10($sp)
    nop
    addu $v0, $v0, $s2
    jal func_80042DA8
     sh $v0, 0x10($sp)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $a3
    subu $a0, $a3, $a0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12
    sll $a1, $v0, 16
    sra $a1, $a1, 16
    ori $v1, $zero, 0x1A
    lh $a0, 0x14($s1)
    subu $v1, $v1, $a1
    div $zero, $a0, $v1
    bne $v1, $zero, .L801B2F84
     nop
    break 7
.L801B2F84:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2F9C
     lui $at, 0x8000
    bne $a0, $at, .L801B2F9C
     nop
    break 6
.L801B2F9C:
    mflo $a0
    sh $v0, 0x18($s1)
    jal func_80042DA8
     sh $a0, 0x1A($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $s5, $s5, $s2
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lui $a0, %hi(aire_tam_user_place)
    lh $a0, %lo(aire_tam_user_place)($a0)
    lh $v1, 0x10($sp)
    nop
    slt $v1, $v1, $a0
    beq $v1, $zero, .L801B3000
     addiu $s3, $v0, 0x3C
    j .L801B3008
     sh $s3, 0x16($s1)
.L801B3000:
    subu $v0, $zero, $s3
    sh $v0, 0x16($s1)
.L801B3008:
    slti $v0, $s5, 0x1450
    bne $v0, $zero, .L801B2E7C
     ori $v0, $zero, 0x7E
    lh $v1, 0x2($s7)
.L801B3018:
    nop
    bne $v1, $v0, .L801B3440
     nop
    ori $s5, $zero, 0x2A1A
    lui $v0, %hi(aire_tam_target_count)
    lw $v0, %lo(aire_tam_target_count)($v0)
    nop
    blez $v0, .L801B3230
     addu $s4, $zero, $zero
    lui $fp, 0x2AAA
    ori $fp, $fp, 0xAAAB
    addu $s6, $zero, $zero
.L801B3048:
    lui $a0, %hi(DrawAireTamBlast)
    addiu $a0, $a0, %lo(DrawAireTamBlast)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s4, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s6
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s6
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 1
    jal func_80042DA8
     addu $s2, $v0, $v1
    sll $s0, $s2, 1
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B30B8
     nop
    break 7
.L801B30B8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B30D0
     lui $at, 0x8000
    bne $v0, $at, .L801B30D0
     nop
    break 6
.L801B30D0:
    mfhi $v1
    lhu $v0, 0x4($s1)
    sh $zero, 0x6($s1)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s1)
    div $zero, $v0, $s0
    bne $s0, $zero, .L801B30FC
     nop
    break 7
.L801B30FC:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B3114
     lui $at, 0x8000
    bne $v0, $at, .L801B3114
     nop
    break 6
.L801B3114:
    mfhi $v1
    lhu $v0, 0x8($s1)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3140
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B3140:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lhu $v1, 0xC($s1)
    nop
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B3198
     addiu $s2, $v0, 0xA
    j .L801B31A0
     sh $s2, 0xE($s1)
.L801B3198:
    subu $v0, $zero, $s2
    sh $v0, 0xE($s1)
.L801B31A0:
    jal func_80042DA8
     addiu $s6, $s6, 0xB9C
    mult $v0, $fp
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s2, $v0, 0xC00
    mult $s5, $s2
    sh $zero, 0x18($s1)
    mflo $v0
    sra $s3, $v0, 12
    srl $v0, $v0, 31
    addu $v0, $s3, $v0
    sra $v0, $v0, 1
    sh $s3, 0x14($s1)
    jal func_80042DA8
     sh $v0, 0x1A($s1)
    mult $v0, $fp
    addiu $s4, $s4, 0x1
    sra $v1, $v0, 31
    mfhi $a3
    subu $v1, $a3, $v1
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 1
    lui $v1, %hi(aire_tam_target_count)
    lw $v1, %lo(aire_tam_target_count)($v1)
    subu $v0, $v0, $a0
    slt $v1, $s4, $v1
    bne $v1, $zero, .L801B3048
     sh $v0, 0x1C($s1)
.L801B3230:
    ori $v0, $zero, 0x6
    subu $s6, $v0, $s4
    blez $s6, .L801B3440
     addu $s4, $zero, $zero
    lui $s0, 0x2AAA
    ori $s0, $s0, 0xAAAB
.L801B3248:
    lui $a0, %hi(DrawAireTamBlast)
    addiu $a0, $a0, %lo(DrawAireTamBlast)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    lui $a1, %hi(aire_tam_user_place)
    addiu $a1, $a1, %lo(aire_tam_user_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    jal func_80042DA8
     nop
    lui $v1, 0x5F53
    ori $v1, $v1, 0x3929
    mult $v0, $v1
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    addiu $a1, $a1, -0xABE
    mfhi $a3
    sra $a0, $a3, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $v0, $v1
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x5DC
    mfhi $a3
    sra $a0, $a3, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3358
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B3358:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lhu $v1, 0xC($s1)
    nop
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B33B0
     addiu $s2, $v0, 0xA
    j .L801B33B8
     sh $s2, 0xE($s1)
.L801B33B0:
    subu $v0, $zero, $s2
    sh $v0, 0xE($s1)
.L801B33B8:
    jal func_80042DA8
     addiu $s4, $s4, 0x1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s2, $v0, 0xC00
    mult $s5, $s2
    sh $zero, 0x18($s1)
    mflo $v0
    sra $s3, $v0, 12
    srl $v0, $v0, 31
    addu $v0, $s3, $v0
    sra $v0, $v0, 1
    sh $s3, 0x14($s1)
    jal func_80042DA8
     sh $v0, 0x1A($s1)
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $a3
    subu $a0, $a3, $a0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x1C($s1)
    slt $v0, $s4, $s6
    bne $v0, $zero, .L801B3248
     nop
.L801B3440:
    lhu $v0, 0x2($s7)
    nop
    addiu $v0, $v0, -0x80
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B37A8
     nop
    ori $s5, $zero, 0xBB8
    ori $s2, $zero, 0x1770
    addu $s4, $zero, $zero
.L801B3464:
    jal func_80042DA8
     nop
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    lui $a0, %hi(DrawAireTamRock)
    addiu $a0, $a0, %lo(DrawAireTamRock)
    sra $v1, $v0, 31
    mfhi $a3
    subu $s3, $a3, $v1
    sll $v1, $s3, 1
    addu $v1, $v1, $s3
    jal StartEffectTask
     subu $s3, $v0, $v1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lui $a1, %hi(aire_tam_user_place)
    addiu $a1, $a1, %lo(aire_tam_user_place)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B34EC
     nop
    break 7
.L801B34EC:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B3504
     lui $at, 0x8000
    bne $v0, $at, .L801B3504
     nop
    break 6
.L801B3504:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s5
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x4($s0)
    sra $v1, $s5, 2
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B3530
     nop
    break 7
.L801B3530:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3548
     lui $at, 0x8000
    bne $v0, $at, .L801B3548
     nop
    break 6
.L801B3548:
    mfhi $v1
    nop
    addiu $v1, $v1, 0x1C2
    subu $v1, $zero, $v1
    jal func_80042DA8
     sh $v1, 0x6($s0)
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B3570
     nop
    break 7
.L801B3570:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B3588
     lui $at, 0x8000
    bne $v0, $at, .L801B3588
     nop
    break 6
.L801B3588:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s5
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x5D9F
    ori $v1, $v1, 0x7391
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xBE
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3600
     sra $v0, $v0, 5
    addiu $v0, $v1, 0x1F
    sra $v0, $v0, 5
.L801B3600:
    sll $v0, $v0, 5
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x12
    jal func_80042DA8
     sh $v0, 0x12($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3628
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B3628:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x10($s0)
    sh $v0, 0xC($s0)
    jal func_80042DA8
     sh $v0, 0xA($s0)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $a3
    addu $v1, $a3, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x60
    jal func_80042DA8
     sh $v0, 0x16($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x4E
    sll $v1, $s3, 2
    sh $v0, 0x1A($s0)
    lui $at, %hi(aire_tam_rock_sizes)
    addiu $at, $at, %lo(aire_tam_rock_sizes)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    lui $at, %hi(aire_tam_rock_model_sizes)
    addiu $at, $at, %lo(aire_tam_rock_model_sizes)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    sll $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B36F8
     nop
    break 7
.L801B36F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3710
     lui $at, 0x8000
    bne $v0, $at, .L801B3710
     nop
    break 6
.L801B3710:
    mflo $s6
    jal func_80042DA8
     addiu $s4, $s4, 0x1
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x500
    mult $s6, $v0
    sh $s3, 0x18($s0)
    mflo $a3
    sra $v0, $a3, 12
    jal func_80042DA8
     sh $v0, 0x14($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a3
    sra $a0, $a3, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v1, $v0, 0xC
    addiu $v0, $v0, 0x6
    sh $v0, 0x1E($s0)
    slti $v0, $s4, 0xA
    bne $v0, $zero, .L801B3464
     sh $v1, 0x1C($s0)
.L801B37A8:
    lh $v1, 0x2($s7)
    ori $v0, $zero, 0x80
    bne $v1, $v0, .L801B3818
     ori $v0, $zero, 0x7C
    lui $v0, %hi(aire_tam_target_count)
    lw $v0, %lo(aire_tam_target_count)($v0)
    nop
    blez $v0, .L801B3814
     addu $s4, $zero, $zero
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    lui $s1, %hi(aire_tam_target_list)
    addiu $s1, $s1, %lo(aire_tam_target_list)
.L801B37DC:
    lui $a0, %hi(RunAireTamThrownTarget)
    addiu $a0, $a0, %lo(RunAireTamThrownTarget)
    lw $s5, 0x0($s1)
    jal StartEffectTask
     addiu $s1, $s1, 0x4
    sll $v0, $v0, 5
    addu $s0, $v0, $s2
    lui $v0, %hi(aire_tam_target_count)
    lw $v0, %lo(aire_tam_target_count)($v0)
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $v0
    bne $v0, $zero, .L801B37DC
     sh $s5, 0x1C($s0)
    lh $v1, 0x2($s7)
.L801B3814:
    ori $v0, $zero, 0x7C
.L801B3818:
    bne $v1, $v0, .L801B3828
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
.L801B3828:
    lh $v1, 0x2($s7)
    ori $v0, $zero, 0x7D
    bne $v1, $v0, .L801B3848
     ori $v0, $zero, 0x1
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x4
    lh $v1, 0x2($s7)
    ori $v0, $zero, 0x1
.L801B3848:
    bne $v1, $v0, .L801B3870
     nop
    lui $a0, %hi(aire_tam_user_place)
    addiu $a0, $a0, %lo(aire_tam_user_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x18C
.L801B3870:
    lh $v1, 0x2($s7)
    ori $v0, $zero, 0x5C
    bne $v1, $v0, .L801B38A8
     ori $v0, $zero, 0x7E
    lui $a0, %hi(aire_tam_user_place)
    addiu $a0, $a0, %lo(aire_tam_user_place)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x130
    lh $v1, 0x2($s7)
    ori $v0, $zero, 0x7E
.L801B38A8:
    bne $v1, $v0, .L801B38D0
     nop
    lui $a0, %hi(aire_tam_centre)
    addiu $a0, $a0, %lo(aire_tam_centre)
    jal GetSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x176
.L801B38D0:
    lh $v0, 0x2($s7)
    nop
    slti $v0, $v0, 0xA0
    bne $v0, $zero, .L801B38F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s7)
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
.L801B38F0:
    lhu $v0, 0x2($s7)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s7)
.L801B3900:
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_wep4 801B39A8 StartAireTamTasks
# WHAT IT DOES: Starts the tasks of Aire Tam Storm.
# HOW: Starts the task that changes the buffers for drawing commands and the one that prepares the attack, loads the textures, writes the targets
#      into a list and marks that an effect has the camera.
# Entry: the mask of the targets, the actor that attacks. Exit: targets and attacker are kept.
.section .text.StartAireTamTasks, "ax", @progbits
.globl StartAireTamTasks
StartAireTamTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(AireTamPacketBufferTask)
    addiu $a0, $a0, %lo(AireTamPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(aire_tam_textures)
    addiu $a0, $a0, %lo(aire_tam_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(aire_tam_packet_task)
    sw $v0, %lo(aire_tam_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PrepareAireTam)
    addiu $a0, $a0, %lo(PrepareAireTam)
    jal StartEffectTask
     nop
    addu $a0, $zero, $zero
    lui $a1, %hi(aire_tam_target_list)
    addiu $a1, $a1, %lo(aire_tam_target_list)
    lui $at, %hi(aire_tam_targets)
    sw $s0, %lo(aire_tam_targets)($at)
    lui $at, %hi(aire_tam_target_count)
    sw $zero, %lo(aire_tam_target_count)($at)
    srav $v0, $s0, $a0
.L801B3A2C:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B3A5C
     nop
    lui $v1, %hi(aire_tam_target_count)
    lw $v1, %lo(aire_tam_target_count)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $a1
    addiu $v1, $v1, 0x1
    sw $a0, 0x0($v0)
    lui $at, %hi(aire_tam_target_count)
    sw $v1, %lo(aire_tam_target_count)($at)
.L801B3A5C:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B3A2C
     srav $v0, $s0, $a0
    ori $v0, $zero, 0x1
    lui $at, %hi(aire_tam_user)
    sw $s1, %lo(aire_tam_user)($at)
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
