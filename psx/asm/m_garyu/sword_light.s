# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_garyu 801B12FC GetPointOnBone
# WHAT IT DOES: Gives the place in the battle of a point on a weapon.
# HOW: The weapon's matrix is the one the camera sees. The camera's place and turn are taken out of it with the camera's matrix turned round.
# Entry: the weapon's matrix, the point on it, where the place goes. Exit: the place.
.section .text.GetPointOnBone, "ax", @progbits
.globl GetPointOnBone
GetPointOnBone:
    addiu $sp, $sp, -0x70
    sw $s2, 0x60($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x64($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x5C($sp)
    addu $s1, $a2, $zero
    lui $a0, %hi(D_800FA650)
    addiu $a0, $a0, %lo(D_800FA650)
    sw $ra, 0x68($sp)
    sw $s0, 0x58($sp)
    lw $v0, 0x14($s2)
    lw $v1, 0x0($a0)
    addiu $a0, $a0, -0x14
    subu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lw $v0, 0x18($s2)
    lui $v1, %hi(D_800FA654)
    lw $v1, %lo(D_800FA654)($v1)
    addiu $s0, $sp, 0x18
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lw $v0, 0x1C($s2)
    lui $v1, %hi(D_800FA658)
    lw $v1, %lo(D_800FA658)($v1)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal TransposeMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    addiu $s0, $sp, 0x38
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal ApplyMatrixSV
     addu $a2, $s1, $zero
    lhu $v0, 0x0($s1)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lhu $v0, 0x2($s1)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_garyu 801B27B0 UpdateFinishingTouchFlash
# WHAT IT DOES: Draws the flash at the sword's tip.
# HOW: A flat model turned to the camera and an eighth of its size nearer to it. Its size in each of the frames comes from a table. It ends in frame
#      3.
# Entry: nothing; the running task holds the place and, in valueC, the size. Exit: the packet pointer moves on.
.section .text.UpdateFinishingTouchFlash, "ax", @progbits
.globl UpdateFinishingTouchFlash
UpdateFinishingTouchFlash:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x2($s1)
    lh $v1, 0x14($s1)
    sll $v0, $v0, 2
    lui $at, %hi(finishing_touch_flash_sizes)
    addiu $at, $at, %lo(finishing_touch_flash_sizes)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    mult $v1, $v0
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x38
    mflo $t0
    sra $v0, $t0, 12
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    addiu $a0, $s1, 0x4
    lhu $a1, 0x14($s1)
    addu $a2, $s0, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 19
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(finishing_touch_packets)
    lw $a3, %lo(finishing_touch_packets)($a3)
    lui $v0, %hi(finishing_touch_flash_model)
    addiu $v0, $v0, %lo(finishing_touch_flash_model)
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
    lh $v1, 0x2($s1)
    lui $at, %hi(finishing_touch_packets)
    sw $v0, %lo(finishing_touch_packets)($at)
    slti $v1, $v1, 0x3
    bne $v1, $zero, .L801B28DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B28DC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2900
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B2900:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_garyu 801B2918 UpdateFinishingTouchGlint
# WHAT IT DOES: Draws the glint that follows the sword's tip.
# HOW: A flat model that turns before the camera. It grows for five frames, gets smaller from the sixth on and ends in frame 12.
# Entry: nothing; the running task holds the turn in step.vx, its step in step.vy, the size in valueC and what it gains and loses in stepC and stepD.
# Exit: the packet pointer moves on.
.section .text.UpdateFinishingTouchGlint, "ax", @progbits
.globl UpdateFinishingTouchGlint
UpdateFinishingTouchGlint:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sll $v1, $v1, 5
    addu $s2, $v1, $v0
    lhu $v0, 0xC($s2)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x14($s2)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    addiu $a1, $sp, 0x48
    addiu $s1, $s2, 0x4
    addu $a2, $s1, $zero
    addiu $v0, $zero, -0x22B
    lui $v1, %hi(finishing_touch_attacker)
    lw $v1, %lo(finishing_touch_attacker)($v1)
    lui $a0, %hi(actorWeapons)
    addiu $a0, $a0, %lo(actorWeapons)
    sh $zero, 0x48($sp)
    sh $zero, 0x4A($sp)
    sh $v0, 0x4C($sp)
    sll $v1, $v1, 6
    jal GetPointOnBone
     addu $a0, $v1, $a0
    addu $a0, $s1, $zero
    lhu $a1, 0x14($s2)
    addu $a2, $s0, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 19
    jal PlaceBillboard
     subu $a1, $zero, $a1
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(finishing_touch_packets)
    lw $a3, %lo(finishing_touch_packets)($a3)
    lui $v0, %hi(finishing_touch_glint_model)
    addiu $v0, $v0, %lo(finishing_touch_glint_model)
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
    lh $v1, 0x2($s2)
    lui $at, %hi(finishing_touch_packets)
    sw $v0, %lo(finishing_touch_packets)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B2A5C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2A5C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2AD8
     nop
    lhu $v0, 0xC($s2)
    lhu $a0, 0xE($s2)
    lh $v1, 0x2($s2)
    addu $v0, $v0, $a0
    slti $v1, $v1, 0x5
    beq $v1, $zero, .L801B2AA0
     sh $v0, 0xC($s2)
    lhu $v0, 0x14($s2)
    lhu $v1, 0x16($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s2)
.L801B2AA0:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B2AC8
     nop
    lhu $v0, 0x14($s2)
    lhu $v1, 0x1A($s2)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($s2)
.L801B2AC8:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2AD8:
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
