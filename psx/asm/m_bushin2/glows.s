# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bushin2 801B060C DrawOmnislashGlowRay
# WHAT IT DOES: Draws one ray of the first glow.
# HOW: The ray lies flat to the screen at a random turn. Its length grows and shrinks again with half a sine wave over 8 frames.
# Entry: nothing; the running task has the place and the turn. Exit: the packet pointer.
.section .text.DrawOmnislashGlowRay, "ax", @progbits
.globl DrawOmnislashGlowRay
DrawOmnislashGlowRay:
    addiu $sp, $sp, -0x68
    sw $s0, 0x58($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s1, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $v1, %hi(D_801DB0CC)
    addiu $v1, $v1, %lo(D_801DB0CC)
    addiu $a0, $v1, -0x4
    lhu $v0, 0x14($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 8
    addiu $a0, $sp, 0x10
    lui $a1, %hi(omnislash_glow_ray_scale)
    addiu $a1, $a1, %lo(omnislash_glow_ray_scale)
    sll $v1, $v0, 7
    subu $v1, $v1, $v0
    sll $v1, $v1, 8
    sra $v1, $v1, 12
    jal ScaleMatrix
     sw $v1, 0x0($a1)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(omnislash_glow_ray_request)
    addiu $a0, $a0, %lo(omnislash_glow_ray_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B0728
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0728
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0728:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_bushin2 801B0740 DrawOmnislashLeapRay
# WHAT IT DOES: Draws one ray of the second glow.
# HOW: As a ray of the first one, but with a width of its own; it turns by 96 a frame and is brightest in the middle of its 8 frames.
# Entry: nothing; the running task has the place, the turn and the width. Exit: the packet pointer.
.section .text.DrawOmnislashLeapRay, "ax", @progbits
.globl DrawOmnislashLeapRay
DrawOmnislashLeapRay:
    addiu $sp, $sp, -0x68
    sw $s0, 0x58($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sll $v0, $v0, 5
    jal SetRotMatrix
     addu $s1, $v0, $v1
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $v1, %hi(D_801DB0F4)
    addiu $v1, $v1, %lo(D_801DB0F4)
    addiu $a0, $v1, -0x4
    lhu $v0, 0x14($s1)
    addiu $a1, $sp, 0x10
    jal RotMatrixYXZ
     sh $v0, 0x0($v1)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 8
    lui $a1, %hi(omnislash_leap_ray_scale)
    addiu $a1, $a1, %lo(omnislash_leap_ray_scale)
    sll $v1, $v0, 7
    subu $v1, $v1, $v0
    sll $v1, $v1, 8
    sra $v1, $v1, 12
    sw $v1, 0x0($a1)
    lh $v0, 0x18($s1)
    nop
    lui $at, %hi(D_801DB0E4)
    sw $v0, %lo(D_801DB0E4)($at)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 8
    lui $a1, %hi(D_801DB0DA)
    addiu $a1, $a1, %lo(D_801DB0DA)
    addiu $a0, $a1, -0xA
    ori $a2, $zero, 0xC
    sll $v0, $v0, 12
    sra $v0, $v0, 12
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $v0
    sh $v1, 0x0($a1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B089C
     nop
    lhu $v0, 0x14($s1)
    lhu $v1, 0x2($s1)
    addiu $v0, $v0, 0x60
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s1)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x14($s1)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L801B089C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B089C:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_bushin2 801B0D34 DrawOmnislashGlow
# WHAT IT DOES: Draws the first glow above Cloud when he gathers his strength.
# HOW: The glow stands 700 units above a part of his body and faces the camera, drawn 200 units off. It shrinks to three quarters in each of the
#      first 10 frames; the next 18 frames each start a ray at it. From frame 32 on it shrinks by an eighth per frame, and the task ends after 40.
# Entry: nothing; the running task has the size. Exit: the packet pointer.
.section .text.DrawOmnislashGlow, "ax", @progbits
.globl DrawOmnislashGlow
DrawOmnislashGlow:
    addiu $sp, $sp, -0x68
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x50
    lui $a0, %hi(omnislash_actor)
    lh $a0, %lo(omnislash_actor)($a0)
    addu $a2, $s0, $zero
    sw $s2, 0x60($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s1, 0x5C($sp)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $at, %hi(D_80151915)
    addiu $at, $at, %lo(D_80151915)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    sll $v1, $v1, 5
    jal GetActorBonePosition
     addu $s1, $v1, $s2
    lhu $v0, 0x52($sp)
    addu $a0, $s0, $zero
    addiu $v0, $v0, -0x2BC
    sh $v0, 0x52($sp)
    lh $a1, 0x18($s1)
    jal PlaceScaledBillboard
     ori $a2, $zero, 0xC8
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(omnislash_glow_request)
    addiu $a0, $a0, %lo(omnislash_glow_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B0F20
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0E60
     slti $v0, $v1, 0x1C
    lh $v1, 0x18($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 6
    bgez $v1, .L801B0E3C
     nop
    addiu $v1, $v1, 0xFF
.L801B0E3C:
    lui $v0, %hi(omnislash_glow_count)
    lw $v0, %lo(omnislash_glow_count)($v0)
    sra $v1, $v1, 8
    sh $v1, 0x18($s1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(omnislash_glow_count)
    sw $v0, %lo(omnislash_glow_count)($at)
    j .L801B0EC0
     nop
.L801B0E60:
    beq $v0, $zero, .L801B0EC0
     nop
    lui $a0, %hi(DrawOmnislashGlowRay)
    addiu $a0, $a0, %lo(DrawOmnislashGlowRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x50($sp)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x52($sp)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x54($sp)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0EB4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0EB4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x14($s0)
.L801B0EC0:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B0EFC
     nop
    lh $v1, 0x18($s1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    bgez $v0, .L801B0EF4
     nop
    addiu $v0, $v0, 0xFF
.L801B0EF4:
    sra $v0, $v0, 8
    sh $v0, 0x18($s1)
.L801B0EFC:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0F20
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F20:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_bushin2 801B1D2C DrawOmnislashLeapGlow
# WHAT IT DOES: Draws the second glow, in front of Cloud before the leap.
# HOW: The glow stands 500 units to one side of a part of his body, by the way he faces, and 700 below it. It grows for 10 frames, less in each; the
#      first 28 frames each start a ray at it. From frame 32 on it grows fast and fades to black, and the task ends after 40.
# Entry: nothing; the running task has the size. Exit: the packet pointer.
.section .text.DrawOmnislashLeapGlow, "ax", @progbits
.globl DrawOmnislashLeapGlow
DrawOmnislashLeapGlow:
    addiu $sp, $sp, -0x78
    lui $a0, %hi(omnislash_actor)
    lh $a0, %lo(omnislash_actor)($a0)
    addiu $a2, $sp, 0x50
    sw $ra, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $at, %hi(D_80151915)
    addiu $at, $at, %lo(D_80151915)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sll $v1, $v1, 5
    jal GetActorBonePosition
     addu $s1, $v1, $v0
    lui $a0, %hi(omnislash_actor)
    lh $a0, %lo(omnislash_actor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lh $v1, 0x54($sp)
    bne $v0, $zero, .L801B1DDC
     nop
    j .L801B1DE0
     addiu $v1, $v1, 0x1F4
.L801B1DDC:
    addiu $v1, $v1, -0x1F4
.L801B1DE0:
    lhu $v0, 0x52($sp)
    addiu $a0, $sp, 0x50
    sh $v1, 0x54($sp)
    addiu $v0, $v0, 0x2BC
    sh $v0, 0x52($sp)
    lh $a1, 0x18($s1)
    jal PlaceScaledBillboard
     ori $a2, $zero, 0xC8
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801DB1EA)
    addiu $v1, $v1, %lo(D_801DB1EA)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $v0, %hi(omnislash_leap_glow_fade)
    lhu $v0, %lo(omnislash_leap_glow_fade)($v0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B1FB0
     nop
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B1E98
     ori $v0, $zero, 0xA
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x18($s1)
    sll $v1, $v1, 2
    addu $v0, $v0, $v1
    sh $v0, 0x18($s1)
.L801B1E98:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1C
    beq $v0, $zero, .L801B1F34
     nop
    lui $a0, %hi(DrawOmnislashLeapRay)
    addiu $a0, $a0, %lo(DrawOmnislashLeapRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x50($sp)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x52($sp)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x54($sp)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F00
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1F00:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0x14($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1F24
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1F24:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x2000
    sh $v0, 0x18($s0)
.L801B1F34:
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B1F8C
     ori $v0, $zero, 0x28
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lhu $v0, 0x18($s1)
    lui $a0, %hi(omnislash_leap_glow_fade)
    lhu $a0, %lo(omnislash_leap_glow_fade)($a0)
    addu $v0, $v0, $v1
    addiu $a0, $a0, 0x200
    sh $v0, 0x18($s1)
    lui $at, %hi(omnislash_leap_glow_fade)
    sh $a0, %lo(omnislash_leap_glow_fade)($at)
.L801B1F8C:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1FB0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1FB0:
    lw $ra, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop
