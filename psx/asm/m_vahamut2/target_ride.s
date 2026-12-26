# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B6C18 RunNeoBahamutTargetRide
# WHAT IT DOES: Moves one target through the summon: up with the piece of ground and down again.
# HOW: For 45 frames it rises 5000, for 100 it climbs 20000. While the piece of ground hangs in the sky and is blown up, the target is on it at
#      height zero. Then it falls along the slant for up to 40 frames, faster and faster, and is put back at the place it had.
# Entry: nothing; the running task holds the target's number (state). Exit: the target's place.
.section .text.RunNeoBahamutTargetRide, "ax", @progbits
.globl RunNeoBahamutTargetRide
RunNeoBahamutTargetRide:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x0($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    nop
    bne $a0, $zero, .L801B6E94
     addu $s0, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B6CB4
     nop
    lhu $v0, 0x168($s0)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x16A($s0)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x16C($s0)
    nop
    sh $v0, 0x8($s1)
.L801B6CB4:
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2D
    beq $v0, $zero, .L801B6D08
     lui $v0, 0xB60B
    ori $v0, $v0, 0x60B7
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    j .L801B6D50
     sll $v0, $v0, 3
.L801B6D08:
    addiu $v1, $v1, -0x2D
    slti $v0, $v1, 0x64
    beq $v0, $zero, .L801B6D60
     lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 5
    subu $v1, $v0, $v1
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
.L801B6D50:
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    j .L801B6E84
     sh $v0, 0x16A($s0)
.L801B6D60:
    addiu $v1, $v1, -0x64
    slti $v0, $v1, 0x140
    beq $v0, $zero, .L801B6D80
     nop
    bne $v1, $zero, .L801B6E84
     nop
.L801B6D78:
    j .L801B6E84
     sh $zero, 0x16A($s0)
.L801B6D80:
    addiu $v1, $v1, -0x140
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B6E84
     addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x28
    beq $v0, $zero, .L801B6E58
     nop
    bne $v1, $zero, .L801B6DB8
     nop
    sh $zero, 0xE($s1)
    lhu $v0, 0x16A($s0)
    nop
    addiu $v0, $v0, -0x4E20
    sh $v0, 0x16A($s0)
.L801B6DB8:
    lh $v0, 0x16A($s0)
    nop
    bgez $v0, .L801B6D78
     addu $v1, $v0, $zero
    lhu $v0, 0xE($s1)
    nop
    addu $v0, $v1, $v0
    sh $v0, 0x16A($s0)
    lh $v1, 0xE($s1)
    nop
    sll $v0, $v1, 6
    subu $v0, $v0, $v1
    sra $v0, $v0, 6
    addiu $v0, $v0, 0x3C
    sh $v0, 0xE($s1)
    lh $a0, 0x16A($s0)
    jal SlantNeoBahamutFall
     nop
    lui $a1, %hi(target_ride_place)
    lw $a1, %lo(target_ride_place)($a1)
    lui $a0, %hi(neo_bahamut_space)
    addiu $a0, $a0, %lo(neo_bahamut_space)
    addu $a2, $a1, $zero
    sh $v0, 0x0($a1)
    sh $zero, 0x2($a1)
    jal ApplyMatrixSV
     sh $zero, 0x4($a1)
    lui $a0, %hi(target_ride_place)
    lw $a0, %lo(target_ride_place)($a0)
    lhu $v0, 0x4($s1)
    lhu $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x168($s0)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    j .L801B6E84
     sh $v0, 0x16C($s0)
.L801B6E58:
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x16B($s0)
    swr $v0, 0x168($s0)
    swl $v1, 0x16F($s0)
    swr $v1, 0x16C($s0)
    addiu $v0, $zero, -0x1
    j .L801B6E94
     sh $v0, 0x0($s1)
.L801B6E84:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B6E94:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut2 801B6EF4 RunNeoBahamutYellowRay
# WHAT IT DOES: Draws one yellow ray from the sky.
# HOW: The place it begins at is projected first, then the ray is laid flat on the screen from that point. It gets longer for five frames and shorter
#      for five. It is gone at the latest when the last one has been sent out.
# Entry: nothing; the running task holds the place, the turn (step), the length (valueD) and the frame it began in (state).
# Exit: the packet pointer moves on.
.section .text.RunNeoBahamutYellowRay, "ax", @progbits
.globl RunNeoBahamutYellowRay
RunNeoBahamutYellowRay:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B6F58
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    lh $a0, 0x18($s1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $a1, $v0, $v1
    j .L801B6FAC
     mult $a0, $a1
.L801B6F58:
    addiu $v1, $v1, -0x5
    bgez $v1, .L801B6F78
     slti $v0, $v1, 0x5
    lui $v1, %hi(yellow_ray_work)
    lw $v1, %lo(yellow_ray_work)($v1)
    lh $v0, 0x18($s1)
    j .L801B6FC0
     sw $v0, 0x0($v1)
.L801B6F78:
    beq $v0, $zero, .L801B710C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $a1, $v0, $v1
    ori $v0, $zero, 0x1000
    lh $v1, 0x18($s1)
    subu $v0, $v0, $a1
    mult $v1, $v0
.L801B6FAC:
    lui $v1, %hi(yellow_ray_work)
    lw $v1, %lo(yellow_ray_work)($v1)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x0($v1)
.L801B6FC0:
    lui $s0, %hi(neo_bahamut_view)
    addiu $s0, $s0, %lo(neo_bahamut_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a3, %hi(yellow_ray_work)
    lw $a3, %lo(yellow_ray_work)($a3)
    addiu $a0, $s1, 0x4
    addiu $a1, $a3, 0x30
    addiu $a2, $a3, 0x38
    jal RotTransPers
     addiu $a3, $a3, 0x3C
    lui $v1, %hi(yellow_ray_work)
    lw $v1, %lo(yellow_ray_work)($v1)
    addiu $a0, $s1, 0xC
    addiu $a1, $v1, 0x10
    jal RotMatrixYXZ
     sw $v0, 0x34($v1)
    lui $a1, %hi(yellow_ray_work)
    lw $a1, %lo(yellow_ray_work)($a1)
    nop
    addiu $a0, $a1, 0x40
    jal ReadGeomOffset
     addiu $a1, $a1, 0x44
    lui $v0, %hi(yellow_ray_work)
    lw $v0, %lo(yellow_ray_work)($v0)
    nop
    lh $v1, 0x30($v0)
    lw $a1, 0x40($v0)
    lh $a0, 0x32($v0)
    lw $a2, 0x44($v0)
    subu $v1, $v1, $a1
    subu $a0, $a0, $a2
    sw $v1, 0x24($v0)
    jal ReadGeomScreen
     sw $a0, 0x28($v0)
    lui $a1, %hi(yellow_ray_work)
    lw $a1, %lo(yellow_ray_work)($a1)
    nop
    addiu $a0, $a1, 0x10
    sw $v0, 0x2C($a1)
    ori $v0, $zero, 0x1000
    sw $v0, 0x8($a1)
    jal ScaleMatrix
     sw $v0, 0x4($a1)
    lui $a0, %hi(yellow_ray_work)
    lw $a0, %lo(yellow_ray_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(yellow_ray_work)
    lw $a0, %lo(yellow_ray_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    jal ProjectNeoBahamutRay
     nop
    lui $a0, 0x3280
    ori $a0, $a0, 0x8080
    lui $v1, 0x3220
    ori $v1, $v1, 0x8080
    sw $a0, 0x4($v0)
    sw $v1, 0x14($v0)
    sw $v1, 0xC($v0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $v0, $zero
    jal AddPrim
     addiu $a0, $a0, 0x4064
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B7114
     nop
    lhu $v0, 0x2($s1)
    lh $v1, 0x0($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $v1
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B7114
     nop
.L801B710C:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B7114:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_vahamut2 801B712C StartNeoBahamutYellowRays
# WHAT IT DOES: Sends yellow rays down from the sky for 40 frames.
# HOW: One in each frame, from the place where everything falls from, each with a random slant and length.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartNeoBahamutYellowRays, "ax", @progbits
.globl StartNeoBahamutYellowRays
StartNeoBahamutYellowRays:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B7238
     addu $s2, $v0, $v1
    ori $s1, $zero, 0x100
    beq $s1, $zero, .L801B7210
     nop
.L801B7170:
    lui $a0, %hi(RunNeoBahamutYellowRay)
    addiu $a0, $a0, %lo(RunNeoBahamutYellowRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lhu $v1, 0x2($s2)
    addiu $v0, $zero, -0x1388
    sh $v0, 0x4($s0)
    addiu $v0, $zero, -0x4E20
    sh $v0, 0x6($s0)
    sh $zero, 0x8($s0)
    sh $zero, 0xE($s0)
    sh $zero, 0xC($s0)
    jal func_80042DA8
     sh $v1, 0x0($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B71CC
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B71CC:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x200
    jal func_80042DA8
     sh $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B71F0
     addiu $s1, $s1, -0x100
    addiu $v0, $v1, 0xFFF
.L801B71F0:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    sh $v0, 0x18($s0)
    slti $v0, $s1, 0x100
    beq $v0, $zero, .L801B7170
     nop
.L801B7210:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B7238
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B7238:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_vahamut2 801B7254 ToggleNeoBahamutTargetShadows
# WHAT IT DOES: Takes the targets' shadows away; when it is called again, gives them back.
# HOW: Keeps the display flags of every target while the shadows are gone.
# Entry: nothing. Exit: target_shadows_hidden tells which of the two comes next.
.section .text.ToggleNeoBahamutTargetShadows, "ax", @progbits
.globl ToggleNeoBahamutTargetShadows
ToggleNeoBahamutTargetShadows:
    lui $v0, %hi(target_shadows_hidden)
    lw $v0, %lo(target_shadows_hidden)($v0)
    nop
    bne $v0, $zero, .L801B72CC
     addu $v1, $zero, $zero
    lui $a0, %hi(D_80151909)
    addiu $a0, $a0, %lo(D_80151909)
.L801B7270:
    lui $v0, %hi(neo_bahamut_targets)
    lw $v0, %lo(neo_bahamut_targets)($v0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B72B4
     nop
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(kept_display_flags)
    addiu $at, $at, %lo(kept_display_flags)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v0, 0x0($a0)
    nop
    ori $v0, $v0, 0x10
    sb $v0, 0x0($a0)
.L801B72B4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B7270
     addiu $a0, $a0, 0xB9C
    j .L801B7320
     nop
.L801B72CC:
    addu $a0, $zero, $zero
.L801B72D0:
    lui $v0, %hi(neo_bahamut_targets)
    lw $v0, %lo(neo_bahamut_targets)($v0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B7310
     nop
    lui $at, %hi(kept_display_flags)
    addiu $at, $at, %lo(kept_display_flags)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L801B7310:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B72D0
     addiu $a0, $a0, 0xB9C
.L801B7320:
    lui $v0, %hi(target_shadows_hidden)
    lw $v0, %lo(target_shadows_hidden)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(target_shadows_hidden)
    sw $v0, %lo(target_shadows_hidden)($at)
    jr $ra
     nop
