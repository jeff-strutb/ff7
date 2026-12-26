# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_faiga2 801B0BD0 DrawFire3AllBlast
# WHAT IT DOES: Draws the blast.
# HOW: It grows, by an eighth less in each frame. From frame 12 on its colours go to black; frame 24 ends it.
# Entry: nothing; the running task has the place, the size and the growth. Exit: the packet pointer moves on.
.section .text.DrawFire3AllBlast, "ax", @progbits
.globl DrawFire3AllBlast
DrawFire3AllBlast:
    addiu $sp, $sp, -0x58
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x12($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801B0C38
     addu $s1, $zero, $zero
    addiu $v0, $v1, -0xC
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $s1, $v1, $v0
.L801B0C38:
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(fire3_all_blast_model)
    addiu $v0, $v0, %lo(fire3_all_blast_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(fire3_all_packet_pointer)
    lw $v1, %lo(fire3_all_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    jal DrawFire3AllModel
     addu $a1, $s1, $zero
    lh $v1, 0x2($s0)
    lui $at, %hi(fire3_all_packet_pointer)
    sw $v0, %lo(fire3_all_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B0CB0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0CB0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0CF4
     nop
    lhu $a1, 0x2($s0)
    lhu $v0, 0x12($s0)
    lhu $a0, 0x14($s0)
    lhu $v1, 0x14($s0)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x12($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x14($s0)
    sh $a1, 0x2($s0)
.L801B0CF4:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_faiga2 801B0D0C DrawFire3AllGroundLight
# WHAT IT DOES: Draws the light of the blast on the ground.
# HOW: A model laid flat that grows. It comes out of black over 6 frames and goes back to it from frame 12 on; frame 24 ends it.
# Entry: nothing; the running task has the place, the size and the growth. Exit: the packet pointer moves on.
.section .text.DrawFire3AllGroundLight, "ax", @progbits
.globl DrawFire3AllGroundLight
DrawFire3AllGroundLight:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    addiu $v0, $zero, -0x400
    sh $v0, 0x10($sp)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    sw $zero, 0x30($sp)
    sw $v0, 0x2C($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x12($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_1F800000)
    lui $v0, %hi(fire3_all_ground_light_model)
    addiu $v0, $v0, %lo(fire3_all_ground_light_model)
    sw $v0, %lo(D_1F800000)($s0)
    ori $v0, $zero, 0x88
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B0E24
     sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    j .L801B0E64
     addu $a0, $zero, $zero
.L801B0E24:
    slti $v0, $v1, 0xC
    bne $v0, $zero, .L801B0E58
     ori $v0, $zero, 0x200
    addiu $v0, $v1, -0xC
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $a0, $v1, 5
    addu $v1, $v1, $a0
    addu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
    j .L801B0E64
     addu $a0, $zero, $zero
.L801B0E58:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    addu $a0, $zero, $zero
.L801B0E64:
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire3_all_packet_pointer)
    lw $a3, %lo(fire3_all_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(fire3_all_packet_pointer)
    sw $v0, %lo(fire3_all_packet_pointer)($at)
    slti $v1, $v1, 0x18
    bne $v1, $zero, .L801B0EAC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0EAC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0EDC
     nop
    lhu $v0, 0x12($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0x14($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x12($s1)
    sh $v1, 0x2($s1)
.L801B0EDC:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_faiga2 801B0EF4 RunFire3AllBlast
# WHAT IT DOES: Runs the blast, the dark stage and the hit.
# HOW: The blast and its light on the ground start in frame 32, from nothing. The stage fades to a dark red over the first 8 frames and comes back
#      from frame 58 on. The targets are hit in frame 57; frame 66 ends it.
# Entry: nothing; the running task has the place and the size. Exit: the stage's colour and fade are set.
.section .text.RunFire3AllBlast, "ax", @progbits
.globl RunFire3AllBlast
RunFire3AllBlast:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B1108
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $s3
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L801B1000
     slti $v0, $v1, 0x8
    lh $s0, 0x12($s2)
    lui $a0, %hi(DrawFire3AllBlast)
    addiu $a0, $a0, %lo(DrawFire3AllBlast)
    jal StartEffectTask
     sll $s0, $s0, 12
    lui $v1, 0x64D3
    ori $v1, $v1, 0x19FF
    mult $s0, $v1
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(DrawFire3AllGroundLight)
    addiu $a0, $a0, %lo(DrawFire3AllGroundLight)
    sra $s1, $s0, 31
    sh $zero, 0x12($a2)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $s1
    jal StartEffectTask
     sh $v0, 0x14($a2)
    lui $v1, 0x5A64
    ori $v1, $v1, 0xFCD3
    mult $s0, $v1
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    sh $zero, 0x12($a2)
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $s1
    sh $v0, 0x14($a2)
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x8
.L801B1000:
    beq $v0, $zero, .L801B1038
     ori $v0, $zero, 0x20
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lh $v1, 0x2($s2)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    j .L801B1088
     sll $s1, $v0, 6
.L801B1038:
    slti $v0, $v1, 0x3A
    bne $v0, $zero, .L801B1084
     ori $s1, $zero, 0xE00
    addiu $v0, $v1, -0x3A
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0xE00
    subu $v0, $v0, $v1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L801B1084
     nop
    addu $s1, $zero, $zero
.L801B1084:
    lh $v1, 0x2($s2)
.L801B1088:
    ori $v0, $zero, 0x39
    bne $v1, $v0, .L801B10CC
     nop
    addu $s0, $zero, $zero
    ori $s3, $zero, 0x1
.L801B109C:
    lui $v1, %hi(fire3_all_targets)
    lw $v1, %lo(fire3_all_targets)($v1)
    sllv $v0, $s3, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B10BC
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B10BC:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B109C
     nop
.L801B10CC:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x42
    bne $v0, $zero, .L801B10F0
     addiu $v0, $zero, -0x1
    addu $s1, $zero, $zero
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    sh $v0, 0x0($s2)
.L801B10F0:
    lui $at, %hi(stage_fade_level)
    sh $s1, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1108:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_faiga2 801B1128 DrawFire3AllFlash
# WHAT IT DOES: Draws the flash the spell begins with, and makes the screen flash white twice with it.
# HOW: A model that shrinks in each frame and has its first size again in frame 5. The screen goes white in frames 2 and 6 and comes back after each.
# Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
.section .text.DrawFire3AllFlash, "ax", @progbits
.globl DrawFire3AllFlash
DrawFire3AllFlash:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0x12($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire3_all_packet_pointer)
    lw $a3, %lo(fire3_all_packet_pointer)($a3)
    lui $v0, %hi(fire3_all_light_model)
    addiu $v0, $v0, %lo(fire3_all_light_model)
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
    lh $v1, 0x2($s0)
    lui $at, %hi(fire3_all_packet_pointer)
    sw $v0, %lo(fire3_all_packet_pointer)($at)
    slti $v1, $v1, 0xC
    bne $v1, $zero, .L801B11E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B11E0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1278
     nop
    lh $v1, 0x2($s0)
    nop
    sltiu $v0, $v1, 0xC
    beq $v0, $zero, .L801B1268
     sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B1224:
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    j .L801B1254
     nop
.L801B1234:
    j .L801B124C
     ori $a0, $zero, 0x2
.L801B123C:
    lhu $v0, 0x16($s0)
    j .L801B1268
     sh $v0, 0x12($s0)
.L801B1248:
    ori $a0, $zero, 0x4
.L801B124C:
    jal FadeScreenFromWhite
     nop
.L801B1254:
    lhu $v0, 0x12($s0)
    lhu $v1, 0x14($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x12($s0)
.L801B1268:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1278:
    lw $ra, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @table m_faiga2 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B1254
    .word .L801B1254
    .word .L801B1224
    .word .L801B1234
    .word .L801B123C
    .word .L801B1254
    .word .L801B1224
    .word .L801B1248
    .word .L801B1254
    .word .L801B1254
    .word .L801B1254
    .word .L801B1254

# @routine m_faiga2 801B128C DrawFire3AllLight
# WHAT IT DOES: Draws one of the lights around the targets.
# HOW: The model of the flash, smaller in each frame and going to black. It ends after frame 5.
# Entry: nothing; the running task has the place, the size and how much it shrinks. Exit: the packet pointer moves on.
.section .text.DrawFire3AllLight, "ax", @progbits
.globl DrawFire3AllLight
DrawFire3AllLight:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lhu $a2, 0x12($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(fire3_all_light_model)
    addiu $v0, $v0, %lo(fire3_all_light_model)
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
    lh $a3, 0x2($s0)
    nop
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 1
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(fire3_all_packet_pointer)
    lw $a3, %lo(fire3_all_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s0)
    lui $at, %hi(fire3_all_packet_pointer)
    sw $v0, %lo(fire3_all_packet_pointer)($at)
    slti $v1, $v1, 0x5
    bne $v1, $zero, .L801B1380
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1380:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B13B0
     nop
    lhu $v0, 0x12($s0)
    lhu $v1, 0x2($s0)
    lhu $a0, 0x14($s0)
    addiu $v1, $v1, 0x1
    subu $v0, $v0, $a0
    sh $v0, 0x12($s0)
    sh $v1, 0x2($s0)
.L801B13B0:
    lw $ra, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_faiga2 801B13C4 RunFire3AllLights
# WHAT IT DOES: Starts the lights around the targets.
# HOW: Three in each of the frames 3 to 34, at random places up to one and a half times the size away. Each has a random size, larger from frame to
#      frame, and loses a sixth of it in each frame.
# Entry: nothing; the running task has the place and the size. Exit: nothing.
.section .text.RunFire3AllLights, "ax", @progbits
.globl RunFire3AllLights
RunFire3AllLights:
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
    bne $a0, $zero, .L801B1604
     addu $s3, $v0, $v1
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x3
    sltiu $v0, $v0, 0x20
    beq $v0, $zero, .L801B15DC
     lui $a0, 0x1062
    lhu $v0, 0x12($s3)
    ori $a0, $a0, 0x4DD3
    sll $v0, $v0, 16
    sra $s2, $v0, 16
    sll $v1, $s2, 12
    mult $v1, $a0
    addu $s4, $zero, $zero
    sra $v0, $v0, 17
    addu $s2, $s2, $v0
    sll $s1, $s2, 1
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $s5, $v0, $v1
.L801B1458:
    lui $a0, %hi(DrawFire3AllLight)
    addiu $a0, $a0, %lo(DrawFire3AllLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B14B0
     nop
    break 7
.L801B14B0:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B14C8
     lui $at, 0x8000
    bne $v0, $at, .L801B14C8
     nop
    break 6
.L801B14C8:
    mfhi $v1
    lhu $v0, 0x4($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B14F0
     nop
    break 7
.L801B14F0:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1508
     lui $at, 0x8000
    bne $v0, $at, .L801B1508
     nop
    break 6
.L801B1508:
    mfhi $v1
    lhu $v0, 0x6($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s0)
    div $zero, $v0, $s1
    bne $s1, $zero, .L801B1530
     nop
    break 7
.L801B1530:
    addiu $at, $zero, -0x1
    bne $s1, $at, .L801B1548
     lui $at, 0x8000
    bne $v0, $at, .L801B1548
     nop
    break 6
.L801B1548:
    mfhi $v1
    lhu $v0, 0x8($s0)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    lh $a0, 0x14($s3)
    bgez $v1, .L801B1574
     lui $a1, 0x2AAA
    addiu $v0, $v1, 0xFFF
.L801B1574:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x800
    addu $v0, $a0, $v0
    mult $v0, $s5
    ori $a1, $a1, 0xAAAB
    mflo $v1
    sra $v1, $v1, 12
    sll $a0, $v1, 16
    sra $v0, $a0, 16
    mult $v0, $a1
    addiu $s4, $s4, 0x1
    sra $a0, $a0, 31
    sh $v1, 0x12($s0)
    mfhi $v0
    subu $v0, $v0, $a0
    sh $v0, 0x14($s0)
    slti $v0, $s4, 0x3
    bne $v0, $zero, .L801B1458
     nop
    lhu $v0, 0x14($s3)
    lhu $v1, 0x16($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x14($s3)
.L801B15DC:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x2E
    bne $v0, $zero, .L801B15F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B15F4:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1604:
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

# @routine m_faiga2 801B162C PlaceFire3All
# WHAT IT DOES: Starts the flash, the blast and the lights, one frame after the spell itself.
# HOW: The routine of the spell on one target, with the number of targets set to two after they are counted. So the place is always their middle,
#      1792 above the ground, and the size is fixed.
# Entry: nothing; the running task ends. Exit: nothing.
.section .text.PlaceFire3All, "ax", @progbits
.globl PlaceFire3All
PlaceFire3All:
    addiu $sp, $sp, -0x20
    addu $v1, $zero, $zero
    lui $a0, %hi(fire3_all_targets)
    lw $a0, %lo(fire3_all_targets)($a0)
    ori $a1, $zero, 0x1
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    addiu $v1, $v1, 0x1
.L801B1654:
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B1654
     addiu $v1, $v1, 0x1
    lui $a0, %hi(DrawFire3AllFlash)
    addiu $a0, $a0, %lo(DrawFire3AllFlash)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     ori $s1, $zero, 0x600
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $s2
    lui $a0, %hi(fire3_all_targets)
    lw $a0, %lo(fire3_all_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    lui $a0, %hi(RunFire3AllBlast)
    addiu $a0, $a0, %lo(RunFire3AllBlast)
    addiu $v0, $zero, -0x700
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0x2ABD
    sh $v0, 0x12($s0)
    lhu $v1, 0x12($s0)
    ori $v0, $zero, 0x557
    sh $v0, 0x14($s0)
    ori $v0, $zero, 0x300
    sh $v0, 0x10($s0)
    jal StartEffectTask
     sh $v1, 0x16($s0)
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, %hi(RunFire3AllLights)
    addiu $a0, $a0, %lo(RunFire3AllLights)
    jal StartEffectTask
     sh $s1, 0x12($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s2
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    ori $v0, $zero, 0x80
    sh $s1, 0x12($a2)
    sh $zero, 0x14($a2)
    sh $v0, 0x16($a2)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_faiga2 801B1770 StartFire3AllOnTargets
# WHAT IT DOES: Starts the spell Fire 3 on all targets.
# HOW: Starts the task that changes the packet buffers, loads the textures, starts the task that sets everything up, and plays the sound from the
#      targets' side.
# Entry: a bit for each target. Exit: the targets are kept for the hit.
.section .text.StartFire3AllOnTargets, "ax", @progbits
.globl StartFire3AllOnTargets
StartFire3AllOnTargets:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(Fire3AllPacketBufferTask)
    addiu $a0, $a0, %lo(Fire3AllPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(fire3_all_textures)
    addiu $a0, $a0, %lo(fire3_all_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(fire3_all_packet_task)
    sw $v0, %lo(fire3_all_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PlaceFire3All)
    addiu $a0, $a0, %lo(PlaceFire3All)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(fire3_all_targets)
    sw $a0, %lo(fire3_all_targets)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xA9
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
