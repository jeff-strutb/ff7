# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kujata 801B6034 RunKjataGroundGlow
# WHAT IT DOES: Shows the glow on the ground in the middle: it comes in ten frames, stays for twenty and fades in ten.
# HOW: It turns all the time. The size has a last phase that lasts no frames, with a division by its length of 0; it is
#      never reached.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataGroundGlow, "ax", @progbits
.globl RunKjataGroundGlow
RunKjataGroundGlow:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B60A4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F024E)
    sh $v0, %lo(D_801F024E)($at)
    j .L801B6108
     nop
.L801B60A4:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B60C4
     addiu $v1, $v1, -0x14
    lui $at, %hi(D_801F024E)
    sh $zero, %lo(D_801F024E)($at)
    j .L801B6108
     nop
.L801B60C4:
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B60FC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    lui $at, %hi(D_801F024E)
    sh $v1, %lo(D_801F024E)($at)
    j .L801B6108
     nop
.L801B60FC:
    addiu $v0, $zero, -0x1
    j .L801B62A8
     sh $v0, 0x0($s0)
.L801B6108:
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B614C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v1, $v0, $v1
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    j .L801B61B8
     sra $s1, $v0, 12
.L801B614C:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B6164
     addiu $v1, $v1, -0x1E
    j .L801B61B8
     ori $s1, $zero, 0x1200
.L801B6164:
    bgez $v1, .L801B61B8
     sll $v1, $v1, 12
    addu $v0, $zero, $zero
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B6180
     nop
    break 7
.L801B6180:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B6198
     lui $at, 0x8000
    bne $v1, $at, .L801B6198
     nop
    break 6
.L801B6198:
    mflo $v1
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 9
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $s1, $v0, 0x1200
.L801B61B8:
    lui $a1, %hi(ground_glow_work)
    lw $a1, %lo(ground_glow_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(ground_glow_work)
    lw $a1, %lo(ground_glow_work)($a1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    sw $s1, 0x8($a1)
    sw $s1, 0x4($a1)
    sw $s1, 0x0($a1)
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(ground_glow_work)
    lw $a1, %lo(ground_glow_work)($a1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(ground_glow_work)
    lw $a0, %lo(ground_glow_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(ground_glow_work)
    lw $a0, %lo(ground_glow_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(ground_glow_request)
    addiu $a0, $a0, %lo(ground_glow_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B62A8
     nop
    lhu $v1, 0x2($s0)
    lhu $v0, 0xE($s0)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x50
    sh $v0, 0xE($s0)
    sh $v1, 0x2($s0)
.L801B62A8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kujata 801B62C0 RunKjataGroundBurst
# WHAT IT DOES: Shows one burst of light on the ground: it comes, stays and fades in five frames each and grows all the time.
# HOW: It is wider than high. The arms for phases of no frames are never reached.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataGroundBurst, "ax", @progbits
.globl RunKjataGroundBurst
RunKjataGroundBurst:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B6334
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F0262)
    sh $v0, %lo(D_801F0262)($at)
    j .L801B6390
     nop
.L801B6334:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B6354
     addiu $v1, $v1, -0x5
    lui $at, %hi(D_801F0262)
    sh $zero, %lo(D_801F0262)($at)
    j .L801B6390
     nop
.L801B6354:
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B636C
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B64E4
     sh $v0, 0x0($s0)
.L801B636C:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    lui $at, %hi(D_801F0262)
    sh $v1, %lo(D_801F0262)($at)
.L801B6390:
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xF
    beq $v0, $zero, .L801B63E0
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v1, $v0, $v1
    sll $v0, $v1, 13
    sra $s1, $v0, 12
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 11
    j .L801B63F4
     sra $s2, $v0, 12
.L801B63E0:
    addiu $v1, $v1, -0xF
    bgez $v1, .L801B63F4
     nop
    ori $s1, $zero, 0x2000
    ori $s2, $zero, 0x1800
.L801B63F4:
    lui $a1, %hi(ground_burst_work)
    lw $a1, %lo(ground_burst_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lui $a1, %hi(ground_burst_work)
    lw $a1, %lo(ground_burst_work)($a1)
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    sw $s1, 0x8($a1)
    sw $s1, 0x0($a1)
    sw $s2, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x2C($a1)
    lui $a1, %hi(ground_burst_work)
    lw $a1, %lo(ground_burst_work)($a1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addiu $a1, $a1, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(ground_burst_work)
    lw $a0, %lo(ground_burst_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(ground_burst_work)
    lw $a0, %lo(ground_burst_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(ground_burst_request)
    addiu $a0, $a0, %lo(ground_burst_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B64E4
     nop
    lhu $v1, 0x2($s0)
    lhu $v0, 0xE($s0)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x50
    sh $v0, 0xE($s0)
    sh $v1, 0x2($s0)
.L801B64E4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kujata 801B6500 StartKjataGroundBursts
# WHAT IT DOES: Starts the bursts on the ground, one in every second of thirty frames, at places round the middle by chance.
# HOW: Fifteen bursts in all, each on the ground at any angle and 1000 to 1499 away from the middle. Nothing happens
#      while the battle is paused.
# Entry: nothing. Exit: the task ends itself.
.section .text.StartKjataGroundBursts, "ax", @progbits
.globl StartKjataGroundBursts
StartKjataGroundBursts:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B6624
     addu $s3, $v0, $s0
    lhu $v0, 0x2($s3)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B65F0
     nop
    lui $a0, %hi(RunKjataGroundBurst)
    addiu $a0, $a0, %lo(RunKjataGroundBurst)
    jal StartEffectTask
     nop
    sll $s1, $v0, 5
    jal func_80042DA8
     addu $s1, $s1, $s0
    jal func_80042DA8
     andi $s2, $v0, 0xFFF
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    addu $s0, $v0, $zero
    mult $s0, $v1
    addu $a0, $s2, $zero
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x3E8
    mult $s0, $v0
    addu $a0, $s2, $zero
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x4($s1)
    mult $s0, $v0
    sh $zero, 0x10($s1)
    sh $zero, 0xE($s1)
    sh $zero, 0xC($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x8($s1)
.L801B65F0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B6624
     addiu $v1, $zero, -0x1
    lhu $v0, 0xE($s3)
    sh $v1, 0x0($s3)
    addiu $v0, $v0, 0x40
    sh $v0, 0xE($s3)
.L801B6624:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kujata 801B6644 ClearKjataTrailLights
# WHAT IT DOES: Empties the trail of lights.
# HOW: Marks all 160 places of the list as free.
# Entry: nothing. Exit: nothing.
.section .text.ClearKjataTrailLights, "ax", @progbits
.globl ClearKjataTrailLights
ClearKjataTrailLights:
    ori $v0, $zero, 0x774
.L801B6648:
    lui $at, %hi(trail_lights)
    addiu $at, $at, %lo(trail_lights)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0xC
    bgez $v0, .L801B6648
     nop
    jr $ra
     nop

# @routine m_kujata 801B666C AddKjataTrailLight
# WHAT IT DOES: Leaves a light at a place.
# HOW: The lights go round in a table, so the oldest one is written over.
# Entry: the place. Exit: the light's record.
.section .text.AddKjataTrailLight, "ax", @progbits
.globl AddKjataTrailLight
AddKjataTrailLight:
    lui $v0, 0x6666
    lui $v1, %hi(next_trail_light)
    lw $v1, %lo(next_trail_light)($v1)
    ori $v0, $v0, 0x6667
    addiu $a2, $v1, 0x1
    mult $a2, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(trail_lights)
    addiu $v1, $v1, %lo(trail_lights)
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x1
    sh $v1, 0x0($v0)
    sra $v1, $a2, 31
    sh $zero, 0x2($v0)
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    subu $a2, $a2, $v1
    lui $at, %hi(next_trail_light)
    sw $a2, %lo(next_trail_light)($at)
    lwl $v1, 0x3($a0)
    lwr $v1, 0x0($a0)
    lwl $a1, 0x7($a0)
    lwr $a1, 0x4($a0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a1, 0xB($v0)
    swr $a1, 0x8($v0)
    jr $ra
     nop

# @routine m_kujata 801B66F8 RunKjataTrailLights
# WHAT IT DOES: Draws the trail of lights, which rise and go out after sixteen frames.
# HOW: Goes through the 160 places of the list. Each light that is there is drawn facing the camera at two and a half
#      times its size, with the picture a table gives for its age, and goes up by 50 a frame. They stay as they are
#      while the battle is paused.
# Entry: nothing. Exit: the packet pointer moves on; the task ends once no light is left.
.section .text.RunKjataTrailLights, "ax", @progbits
.globl RunKjataTrailLights
RunKjataTrailLights:
    addiu $sp, $sp, -0x30
    lui $a0, 0x2E80
    ori $a0, $a0, 0x8080
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(trail_lights)
    addiu $s1, $s1, %lo(trail_lights)
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x20($sp)
    lui $s4, %hi(summon_view)
    addiu $s4, $s4, %lo(summon_view)
    sw $s0, 0x10($sp)
    addiu $s0, $s1, 0x6
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lui $v0, %hi(trail_light_work)
    lw $v0, %lo(trail_light_work)($v0)
    ori $v1, $zero, 0x2800
    sh $v1, 0x10($v0)
    sh $v1, 0x8($v0)
    sh $v1, 0x0($v0)
    sh $zero, 0xE($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xA($v0)
    sh $zero, 0x6($v0)
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    sw $a0, 0x28($v0)
    sh $zero, 0x2C($v0)
.L801B678C:
    lh $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L801B687C
     nop
    jal SetRotMatrix
     addu $a0, $s4, $zero
    jal SetTransMatrix
     addu $a0, $s4, $zero
    lui $a2, %hi(trail_light_work)
    lw $a2, %lo(trail_light_work)($a2)
    addiu $a0, $s1, 0x4
    addiu $a1, $a2, 0x14
    jal RotTrans
     addiu $a2, $a2, 0x20
    lui $a0, %hi(trail_light_work)
    lw $a0, %lo(trail_light_work)($a0)
    jal SetRotMatrix
     nop
    lui $a0, %hi(trail_light_work)
    lw $a0, %lo(trail_light_work)($a0)
    jal SetTransMatrix
     nop
    ori $a2, $zero, 0xC
    lui $v1, %hi(trail_light_work)
    lw $v1, %lo(trail_light_work)($v1)
    lh $v0, -0x4($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a0, $v1, 0x24
    sll $v0, $v0, 2
    lui $at, %hi(trail_light_pictures)
    addiu $at, $at, %lo(trail_light_pictures)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, 0x24($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6878
     nop
    lhu $v0, -0x4($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, -0x4($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B6868
     nop
    sh $zero, 0x0($s1)
.L801B6868:
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, -0x32
    sh $v0, 0x0($s0)
.L801B6878:
    addiu $s3, $s3, 0x1
.L801B687C:
    addiu $s0, $s0, 0xC
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0xA0
    bne $v0, $zero, .L801B678C
     addiu $s1, $s1, 0xC
    bne $s3, $zero, .L801B689C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B689C:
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

# @routine m_kujata 801B68C4 RunKjataJumpingLight
# WHAT IT DOES: Moves one light in three jumps from the middle to the summon's place.
# HOW: A jump takes ten frames, then the light lies on the ground for two. At the start of each one the direction turns
#      towards the summon: by none of the way for the first, half of it for the second and all of it for the last. The
#      light leaves a trail.
# Entry: nothing. Exit: the packet pointer moves on; the task ends after the third jump.
.section .text.RunKjataJumpingLight, "ax", @progbits
.globl RunKjataJumpingLight
RunKjataJumpingLight:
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
    bne $a0, $zero, .L801B6BA0
     addu $s0, $v0, $v1
    lui $v1, 0x2AAA
    lhu $v0, 0x2($s0)
    ori $v1, $v1, 0xAAAB
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    sra $s2, $a0, 16
    bne $s2, $zero, .L801B6AF8
     slti $v0, $s2, 0xA
    lh $v1, 0x0($s0)
    nop
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801B6964
     sll $s1, $v1, 11
    addiu $v0, $zero, -0x1
    j .L801B6BFC
     sh $v0, 0x0($s0)
.L801B6964:
    lui $a1, %hi(jumping_light_work)
    lw $a1, %lo(jumping_light_work)($a1)
    lh $v0, 0x4($s0)
    addiu $a0, $a1, 0x8
    subu $v0, $zero, $v0
    sw $v0, 0x8($a1)
    sw $zero, 0xC($a1)
    lh $v1, 0x8($s0)
    addiu $v0, $zero, -0x1388
    subu $v0, $v0, $v1
    jal VectorNormalS
     sw $v0, 0x10($a1)
    jal SquareRoot0
     addu $a0, $v0, $zero
    ori $v1, $zero, 0x2000
    subu $v1, $v1, $s1
    mult $v0, $v1
    ori $t0, $zero, 0x1000
    mflo $a3
    lh $v0, 0xC($s0)
    subu $a1, $t0, $s1
    mult $v0, $a1
    lui $a2, %hi(jumping_light_work)
    lw $a2, %lo(jumping_light_work)($a2)
    mflo $v1
    lh $v0, 0x0($a2)
    nop
    mult $v0, $s1
    mflo $a0
    lh $v0, 0xE($s0)
    nop
    mult $v0, $a1
    addu $v1, $v1, $a0
    sra $v1, $v1, 12
    sh $v1, 0xC($s0)
    mflo $v1
    lh $v0, 0x2($a2)
    nop
    mult $v0, $s1
    mflo $a0
    lh $v0, 0x10($s0)
    nop
    mult $v0, $a1
    addu $v1, $v1, $a0
    sra $v1, $v1, 12
    sh $v1, 0xE($s0)
    mflo $a0
    lh $v0, 0x4($a2)
    nop
    mult $v0, $s1
    lh $v1, 0x0($s0)
    mflo $a1
    ori $v0, $zero, 0x3
    subu $v0, $v0, $v1
    div $zero, $t0, $v0
    bne $v0, $zero, .L801B6A4C
     nop
    break 7
.L801B6A4C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B6A64
     lui $at, 0x8000
    bne $t0, $at, .L801B6A64
     nop
    break 6
.L801B6A64:
    mflo $s1
    sra $a3, $a3, 12
    mult $a3, $s1
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    addu $a0, $a0, $a1
    sra $a0, $a0, 12
    sh $a0, 0x10($s0)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x16($s0)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    lhu $v1, 0x0($s0)
    nop
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($s0)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x7D0
    sh $v0, 0x14($s0)
    slti $v0, $s2, 0xA
.L801B6AF8:
    beq $v0, $zero, .L801B6B94
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $a0, $s2, 12
    mult $a0, $v0
    lh $a1, 0xC($s0)
    mfhi $v1
    lh $v0, 0x16($s0)
    nop
    mult $a1, $v0
    sra $a0, $a0, 31
    sra $v1, $v1, 2
    subu $s1, $v1, $a0
    srl $a0, $s1, 31
    addu $a0, $s1, $a0
    sra $a0, $a0, 1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x4($s0)
    lh $v1, 0x14($s0)
    nop
    subu $v1, $zero, $v1
    mult $v1, $v0
    lh $a0, 0x10($s0)
    mflo $v0
    lh $v1, 0x16($s0)
    nop
    mult $a0, $v1
    lhu $v1, 0x8($s0)
    sra $v0, $v0, 12
    sh $v0, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    j .L801B6B98
     sh $v1, 0x8($s0)
.L801B6B94:
    sh $zero, 0x6($s0)
.L801B6B98:
    jal AddKjataTrailLight
     addiu $a0, $s0, 0x4
.L801B6BA0:
    addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x2800
    jal PlaceKjataBillboard
     addu $a2, $zero, $zero
    lui $a0, %hi(jumping_light_sprite)
    addiu $a0, $a0, %lo(jumping_light_sprite)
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
    bne $v1, $zero, .L801B6BFC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B6BFC:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kujata 801B6C18 StartKjataJumpingLights
# WHAT IT DOES: Starts the jumping lights, one in each of ten frames, in directions by chance.
# HOW: Each light starts in the middle and gets its direction as the sine and cosine of an angle by chance. Nothing
#      happens while the battle is paused.
# Entry: nothing. Exit: the task ends itself.
.section .text.StartKjataJumpingLights, "ax", @progbits
.globl StartKjataJumpingLights
StartKjataJumpingLights:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B6CC4
     addu $s2, $v0, $s1
    lui $a0, %hi(RunKjataJumpingLight)
    addiu $a0, $a0, %lo(RunKjataJumpingLight)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    addu $s0, $s0, $s1
    sh $zero, 0x0($s0)
    sh $zero, 0x8($s0)
    sh $zero, 0x6($s0)
    jal func_80042DA8
     sh $zero, 0x4($s0)
    andi $s1, $v0, 0xFFF
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sh $v0, 0xC($s0)
    jal rcos
     sh $zero, 0xE($s0)
    sh $v0, 0x10($s0)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B6CC4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B6CC4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kujata 801B6CE0 RunKjataCircle
# WHAT IT DOES: Shows the circles on the ground at the summon's place.
# HOW: Two rings of one model turn against each other, one of them half faded, and a third model lies still. They grow for
#      thirty frames, and fade in the last ten of these. The arms for phases of no frames are never reached.
# Entry: nothing. Exit: circle_size, the circles' size, which the rays use; the packet pointer moves on; the task ends itself.
.section .text.RunKjataCircle, "ax", @progbits
.globl RunKjataCircle
RunKjataCircle:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $a0, 0x2($s4)
    nop
    bgez $a0, .L801B6D64
     sll $v1, $a0, 12
    addu $v0, $zero, $zero
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B6D40
     nop
    break 7
.L801B6D40:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B6D58
     lui $at, 0x8000
    bne $v1, $at, .L801B6D58
     nop
    break 6
.L801B6D58:
    mflo $v1
    j .L801B6DA4
     ori $v0, $zero, 0x1000
.L801B6D64:
    slti $v0, $a0, 0x14
    bne $v0, $zero, .L801B6DA8
     addu $s3, $zero, $zero
    addiu $a0, $a0, -0x14
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B6D8C
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B6FFC
     sh $v0, 0x0($s4)
.L801B6D8C:
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
.L801B6DA4:
    subu $s3, $v0, $v1
.L801B6DA8:
    lh $a0, 0x2($s4)
    nop
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B6DF8
     lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a1, $zero, 0x2FF
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 4
    sra $v0, $v0, 31
    jal EaseKjataValue
     subu $a0, $a0, $v0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 10
    j .L801B6E08
     sra $s0, $v1, 12
.L801B6DF8:
    addiu $a0, $a0, -0x1E
    bgez $a0, .L801B6E08
     nop
    ori $s0, $zero, 0x1400
.L801B6E08:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $s1, %hi(summon_view)
    addiu $s1, $s1, %lo(summon_view)
    addu $a0, $s1, $zero
    lui $s6, %hi(circle_ring_place)
    addiu $s6, $s6, %lo(circle_ring_place)
    lui $v0, %hi(circle_work)
    lw $v0, %lo(circle_work)($v0)
    addu $a1, $s6, $zero
    lui $at, %hi(circle_size)
    sw $s0, %lo(circle_size)($at)
    addiu $a2, $v0, 0x10
    sw $s0, 0x8($v0)
    sw $s0, 0x4($v0)
    jal CompMatrix
     sw $s0, 0x0($v0)
    lui $a1, %hi(circle_work)
    lw $a1, %lo(circle_work)($a1)
    jal ScaleMatrix
     addiu $a0, $a1, 0x10
    lui $a0, %hi(circle_work)
    lw $a0, %lo(circle_work)($a0)
    lui $s0, %hi(D_801F0292)
    addiu $s0, $s0, %lo(D_801F0292)
    sh $s3, 0x0($s0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(circle_work)
    lw $a0, %lo(circle_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addiu $s2, $s0, -0xA
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    lui $s5, %hi(circle_other_ring_place)
    addiu $s5, $s5, %lo(circle_other_ring_place)
    lui $a2, %hi(circle_work)
    lw $a2, %lo(circle_work)($a2)
    addu $a1, $s5, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal CompMatrix
     addiu $a2, $a2, 0x10
    lui $a1, %hi(circle_work)
    lw $a1, %lo(circle_work)($a1)
    jal ScaleMatrix
     addiu $a0, $a1, 0x10
    srl $v0, $s3, 31
    addu $v0, $s3, $v0
    sra $v0, $v0, 1
    lui $a0, %hi(circle_work)
    lw $a0, %lo(circle_work)($a0)
    addiu $v0, $v0, 0x800
    sh $v0, 0x0($s0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(circle_work)
    lw $a0, %lo(circle_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $s2, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    lui $a2, %hi(circle_work)
    lw $a2, %lo(circle_work)($a2)
    lui $a1, %hi(circle_still_place)
    addiu $a1, $a1, %lo(circle_still_place)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal CompMatrix
     addiu $a2, $a2, 0x10
    lui $a1, %hi(circle_work)
    lw $a1, %lo(circle_work)($a1)
    jal ScaleMatrix
     addiu $a0, $a1, 0x10
    lui $a0, %hi(circle_work)
    lw $a0, %lo(circle_work)($a0)
    lui $s0, %hi(D_801F02A2)
    addiu $s0, $s0, %lo(D_801F02A2)
    sh $s3, 0x0($s0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(circle_work)
    lw $a0, %lo(circle_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addiu $a0, $s0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B6FFC
     ori $a0, $zero, 0x40
    jal RotMatrixY
     addu $a1, $s6, $zero
    addiu $a0, $zero, -0x40
    jal RotMatrixY
     addu $a1, $s5, $zero
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B6FFC:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_kujata 801B7028 RunKjataCircleRay
# WHAT IT DOES: Shows one ray that shoots up from the edge of the circles.
# HOW: Grows in length for three frames, then fades in five. Its place goes out with the circles' size.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataCircleRay, "ax", @progbits
.globl RunKjataCircleRay
RunKjataCircleRay:
    addiu $sp, $sp, -0x18
    ori $a2, $zero, 0x2000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(circle_ray_work)
    lw $a1, %lo(circle_ray_work)($a1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    sw $a2, 0x8($a1)
    sw $a2, 0x4($a1)
    lh $a0, 0x2($s0)
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L801B70A8
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    subu $v0, $v1, $v0
    sll $v0, $v0, 13
    sra $v0, $v0, 12
    sw $v0, 0x0($a1)
    lui $at, %hi(D_801F0316)
    sh $zero, %lo(D_801F0316)($at)
    j .L801B70F4
     nop
.L801B70A8:
    addiu $a0, $a0, -0x3
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B70E8
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    sw $a2, 0x0($a1)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F0316)
    sh $v0, %lo(D_801F0316)($at)
    j .L801B70F4
     nop
.L801B70E8:
    addiu $v0, $zero, -0x1
    j .L801B71F4
     sh $v0, 0x0($s0)
.L801B70F4:
    lui $a1, %hi(circle_ray_work)
    lw $a1, %lo(circle_ray_work)($a1)
    addiu $a0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x10
    lh $v0, 0x4($s0)
    lui $a0, %hi(circle_size)
    lw $a0, %lo(circle_size)($a0)
    nop
    mult $v0, $a0
    lui $v1, %hi(circle_ray_work)
    lw $v1, %lo(circle_ray_work)($v1)
    nop
    sw $zero, 0x28($v1)
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x24($v1)
    lh $v0, 0x8($s0)
    nop
    mult $v0, $a0
    addiu $a1, $v1, 0x10
    addu $a2, $a1, $zero
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    mflo $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, -0x1388
    jal CompMatrix
     sw $v0, 0x2C($v1)
    lui $a1, %hi(circle_ray_work)
    lw $a1, %lo(circle_ray_work)($a1)
    jal ScaleMatrix
     addiu $a0, $a1, 0x10
    lui $a0, %hi(circle_ray_work)
    lw $a0, %lo(circle_ray_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(circle_ray_work)
    lw $a0, %lo(circle_ray_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(circle_ray_request)
    addiu $a0, $a0, %lo(circle_ray_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B71F4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B71F4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_kujata 801B7208 StartKjataCircleRays
# WHAT IT DOES: Starts the rays of the circles, one in each of twenty frames, at places on their edge by chance.
# HOW: The place is a point at any angle on a circle of radius 0x111C, and the ray is turned by the same angle and
#      leans by 0x100. Nothing happens while the battle is paused.
# Entry: nothing. Exit: the task ends itself.
.section .text.StartKjataCircleRays, "ax", @progbits
.globl StartKjataCircleRays
StartKjataCircleRays:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B72FC
     addu $s3, $v0, $v1
    addu $s2, $zero, $zero
.L801B7248:
    lui $a0, %hi(RunKjataCircleRay)
    addiu $a0, $a0, %lo(RunKjataCircleRay)
    jal StartEffectTask
     addiu $s2, $s2, 0x1
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    andi $s1, $v0, 0xFFF
    jal rsin
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0x4($s0)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    addiu $v0, $zero, -0x100
    sh $v1, 0x8($s0)
    sh $v0, 0xC($s0)
    sh $s1, 0xE($s0)
    blez $s2, .L801B7248
     sh $zero, 0x10($s0)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B72FC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B72FC:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_kujata 801B731C RunKjataGlint
# WHAT IT DOES: Shows one glint: it grows for two frames, then fades in four.
# HOW: It faces the camera. Its size goes from nothing to the one the task was given, by half of it a frame, and then
#      stays while the fade goes up by a quarter a frame.
# Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
.section .text.RunKjataGlint, "ax", @progbits
.globl RunKjataGlint
RunKjataGlint:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B7374
     nop
    lh $v0, 0x14($s0)
    sll $v1, $v1, 11
    mult $v0, $v1
    lui $at, %hi(D_801F032A)
    sh $zero, %lo(D_801F032A)($at)
    mflo $v0
    j .L801B73B4
     sra $a1, $v0, 12
.L801B7374:
    addiu $v1, $v1, -0x2
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L801B73A8
     sll $v0, $v1, 12
    bgez $v0, .L801B7390
     addiu $a0, $s0, 0x4
    addiu $v0, $v0, 0x3
.L801B7390:
    lh $a1, 0x14($s0)
    sra $v1, $v0, 2
    lui $at, %hi(D_801F032A)
    sh $v1, %lo(D_801F032A)($at)
    j .L801B73BC
     sll $a1, $a1, 16
.L801B73A8:
    addiu $v0, $zero, -0x1
    j .L801B7424
     sh $v0, 0x0($s0)
.L801B73B4:
    addiu $a0, $s0, 0x4
    sll $a1, $a1, 16
.L801B73BC:
    sra $a1, $a1, 16
    jal PlaceKjataBillboard
     addu $a2, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(glint_request)
    addiu $a0, $a0, %lo(glint_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B7424
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B7424:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_kujata 801B7438 StartKjataGlints
# WHAT IT DOES: Starts the glints, one in every second of thirty frames, over the ground round the middle by chance.
# HOW: Fifteen glints in all, at any angle, 500 to 1499 away from the middle and up to 1000 above the ground. Each
#      gets a size by chance from 0x200 to 0xFFF. Nothing happens while the battle is paused.
# Entry: nothing. Exit: the task ends itself.
.section .text.StartKjataGlints, "ax", @progbits
.globl StartKjataGlints
StartKjataGlints:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B75B4
     addu $s4, $v0, $s0
    lhu $v0, 0x2($s4)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B758C
     nop
    lui $a0, %hi(RunKjataGlint)
    addiu $a0, $a0, %lo(RunKjataGlint)
    jal StartEffectTask
     lui $s2, 0x1062
    sll $s1, $v0, 5
    jal func_80042DA8
     addu $s1, $s1, $s0
    jal func_80042DA8
     andi $s3, $v0, 0xFFF
    ori $s2, $s2, 0x4DD3
    addu $s0, $v0, $zero
    mult $s0, $s2
    addu $a0, $s3, $zero
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x1F4
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x4($s1)
    mult $v0, $s2
    addu $a0, $s3, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 6
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x3E8
    jal rcos
     sh $v0, 0x6($s1)
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x8($s1)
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
    addiu $v0, $v0, 0x200
    sh $v0, 0x14($s1)
.L801B758C:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B75B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B75B4:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
