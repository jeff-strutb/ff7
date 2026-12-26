# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bushin2 801B103C DrawOmnislashDust
# WHAT IT DOES: Draws one puff of dust and moves it on.
# HOW: Plays the sprite frame by frame, facing the camera. The speed falls to three quarters each frame; the task ends after the last frame of the
#      sprite.
# Entry: nothing; the running task has the place, the step and the size. Exit: the battle's packet pointer.
.section .text.DrawOmnislashDust, "ax", @progbits
.globl DrawOmnislashDust
DrawOmnislashDust:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x18($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801DB154)
    addiu $v1, $v1, %lo(D_801DB154)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1178
     nop
    lh $v1, 0xC($s0)
    lhu $a0, 0xC($s0)
    lhu $a1, 0x10($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a2, $v0, 6
    lhu $v1, 0x4($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a0
    lhu $a0, 0xE($s0)
    sh $v1, 0x4($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    bgez $a2, .L801B1100
     sh $v1, 0x8($s0)
    addiu $a2, $a2, 0xFF
.L801B1100:
    lh $v1, 0xE($s0)
    sra $v0, $a2, 8
    sh $v0, 0xC($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    bgez $v0, .L801B1124
     nop
    addiu $v0, $v0, 0xFF
.L801B1124:
    lh $v1, 0x10($s0)
    sra $v0, $v0, 8
    sh $v0, 0xE($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 6
    bgez $v1, .L801B1148
     nop
    addiu $v1, $v1, 0xFF
.L801B1148:
    lhu $v0, 0x2($s0)
    sra $v1, $v1, 8
    sh $v1, 0x10($s0)
    lui $v1, %hi(omnislash_dust_frame_count)
    lw $v1, %lo(omnislash_dust_frame_count)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1178
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1178:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_bushin2 801B118C StartOmnislashDust
# WHAT IT DOES: Starts some puffs of dust that spread from a point.
# HOW: Each puff flies in a random direction along the ground and gets a random size of 0x1000 to 0x27FF.
# Entry: the point, the speed outwards, the speed along y (negative is up), the number of puffs. Exit: nothing.
.section .text.StartOmnislashDust, "ax", @progbits
.globl StartOmnislashDust
StartOmnislashDust:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s6, 0x28($sp)
    addu $s6, $a2, $zero
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    sw $ra, 0x2C($sp)
    sw $s5, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    blez $a3, .L801B12B8
     sw $s0, 0x10($sp)
    sll $v0, $a1, 16
    sra $s3, $v0, 16
    addu $s5, $a3, $zero
.L801B11D4:
    lui $a0, %hi(DrawOmnislashDust)
    addiu $a0, $a0, %lo(DrawOmnislashDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x0($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0x2($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x4($s2)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B1220
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B1220:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    mult $v0, $s3
    addu $a0, $s0, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0xC($s1)
    mult $v0, $s3
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    addiu $a1, $s4, 0x1
    addu $s4, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slt $a1, $a1, $s5
    sh $s6, 0xE($s1)
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 11
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1000
    bne $a1, $zero, .L801B11D4
     sh $v0, 0x18($s1)
.L801B12B8:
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

# @routine m_bushin2 801B1580 DrawOmnislashAuraWall
# WHAT IT DOES: Draws the wall of light of the aura, a tube round the actor.
# HOW: It has 32 textured pieces, each a flat quad with one colour, half clear. The texture runs round it once. The matrix has to be set before.
# Entry: the brightness. Exit: the packet pointer.
.section .text.DrawOmnislashAuraWall, "ax", @progbits
.globl DrawOmnislashAuraWall
DrawOmnislashAuraWall:
    addiu $sp, $sp, -0x80
    sw $s0, 0x58($sp)
    addu $s0, $a0, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x340
    addu $a3, $zero, $zero
    sw $ra, 0x7C($sp)
    sw $fp, 0x78($sp)
    sw $s7, 0x74($sp)
    sw $s6, 0x70($sp)
    sw $s5, 0x6C($sp)
    sw $s4, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    jal GetTPage
     sw $s1, 0x5C($sp)
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x1E5
    jal GetClut
     sh $v0, 0x50($sp)
    addu $fp, $v0, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v0, $s0, 8
    or $v0, $s0, $v0
    sll $s0, $s0, 16
    or $s7, $v0, $s0
    addu $s5, $zero, $zero
    lui $s4, 0xFF
    ori $s4, $s4, 0xFFFF
    lui $s2, %hi(omnislash_packet_pointer)
    lw $s2, %lo(omnislash_packet_pointer)($s2)
    lui $s6, 0xFF00
    addiu $s1, $s2, 0xE
.L801B160C:
    sll $v0, $s5, 16
    sra $s3, $v0, 16
    sll $s0, $s3, 7
    jal rsin
     addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    addu $a0, $s0, $zero
    sh $v1, 0x38($sp)
    jal rcos
     sh $v1, 0x28($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    addiu $s0, $s3, 0x1
    sll $s0, $s0, 7
    addu $a0, $s0, $zero
    sh $v1, 0x3C($sp)
    jal rsin
     sh $v1, 0x2C($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    addu $a0, $s0, $zero
    sh $v1, 0x40($sp)
    jal rcos
     sh $v1, 0x30($sp)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    addiu $a0, $sp, 0x28
    addiu $a1, $sp, 0x30
    addiu $a2, $sp, 0x38
    addiu $a3, $sp, 0x40
    addiu $v0, $zero, -0x190
    sh $v0, 0x32($sp)
    sh $v0, 0x2A($sp)
    addiu $v0, $s2, 0x8
    sh $v1, 0x44($sp)
    sh $v1, 0x34($sp)
    sh $zero, 0x42($sp)
    sh $zero, 0x3A($sp)
    sw $v0, 0x10($sp)
    addiu $v0, $s2, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s2, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s2, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    jal RotTransPers4
     sw $v0, 0x24($sp)
    addu $a2, $v0, $zero
    blez $a2, .L801B17C4
     addiu $v0, $s5, 0x1
    sll $v1, $s3, 3
    addiu $a0, $v1, 0x8
    addu $a1, $a0, $zero
    lui $v0, 0x900
    sw $v0, 0x0($s2)
    lui $v0, 0x2E00
    or $v0, $s7, $v0
    sw $v0, -0xA($s1)
    sb $a0, 0x6($s1)
    lbu $v0, 0x6($s1)
    sb $v1, 0xE($s1)
    bne $v0, $zero, .L801B174C
     sb $v1, -0x2($s1)
    ori $a1, $zero, 0xFF
.L801B174C:
    ori $v0, $zero, 0x80
    sb $v0, 0x7($s1)
    sb $v0, -0x1($s1)
    ori $v0, $zero, 0xFF
    sra $a0, $a2, 2
    sb $a1, 0x16($s1)
    sb $a1, 0x6($s1)
    sb $v0, 0x17($s1)
    sb $v0, 0xF($s1)
    lhu $t0, 0x50($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sll $a0, $a0, 2
    sh $fp, 0x0($s1)
    sh $t0, 0x8($s1)
    addiu $s1, $s1, 0x28
    addu $a0, $a0, $v0
    lw $v1, 0x0($s2)
    lw $v0, 0x70($a0)
    and $v1, $v1, $s6
    and $v0, $v0, $s4
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    and $v1, $s2, $s4
    lw $v0, 0x70($a0)
    addiu $s2, $s2, 0x28
    and $v0, $v0, $s6
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
    addiu $v0, $s5, 0x1
.L801B17C4:
    addu $s5, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B160C
     nop
    lui $at, %hi(omnislash_packet_pointer)
    sw $s2, %lo(omnislash_packet_pointer)($at)
    lw $ra, 0x7C($sp)
    lw $fp, 0x78($sp)
    lw $s7, 0x74($sp)
    lw $s6, 0x70($sp)
    lw $s5, 0x6C($sp)
    lw $s4, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_bushin2 801B1818 DrawOmnislashAura
# WHAT IT DOES: Draws the aura that rises round Cloud at the start of Omnislash.
# HOW: The wall of light is drawn twice, at two widths and turning at two speeds. It gets higher for 20 frames, dust spreads from it for 48, and
#      from frame 52 on it gets darker. The task ends after 60.
# Entry: nothing; the running task has the place. Exit: the packet pointer.
.section .text.DrawOmnislashAura, "ax", @progbits
.globl DrawOmnislashAura
DrawOmnislashAura:
    addiu $sp, $sp, -0x70
    sw $s2, 0x58($sp)
    lui $s2, %hi(D_801DB176)
    addiu $s2, $s2, %lo(D_801DB176)
    sw $s5, 0x64($sp)
    addiu $s5, $s2, -0x2
    addu $a0, $s5, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x6C($sp)
    sw $s6, 0x68($sp)
    sw $s4, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s6, $v0, $v1
    lh $v0, 0x2($s6)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 7
    jal RotMatrix
     sh $v0, 0x0($s2)
    addiu $a0, $sp, 0x10
    lui $s1, %hi(omnislash_aura_scale)
    addiu $s1, $s1, %lo(omnislash_aura_scale)
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x6000
    lui $at, %hi(D_801DB184)
    sw $v0, %lo(D_801DB184)($at)
    jal ScaleMatrix
     sw $v0, 0x0($s1)
    lui $s4, %hi(battle_camera_matrix)
    addiu $s4, $s4, %lo(battle_camera_matrix)
    addu $a0, $s4, $zero
    lh $v0, 0x4($s6)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s6)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s6)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s3, %hi(omnislash_aura_light)
    addiu $s3, $s3, %lo(omnislash_aura_light)
    lh $a0, 0x0($s3)
    jal DrawOmnislashAuraWall
     nop
    addu $a0, $s5, $zero
    lh $v1, 0x2($s6)
    addiu $a1, $sp, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal RotMatrix
     sh $v0, 0x0($s2)
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    ori $v0, $zero, 0x7000
    lui $at, %hi(D_801DB184)
    sw $v0, %lo(D_801DB184)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lh $v0, 0x4($s6)
    addu $a0, $s4, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s6)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s6)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $a0, 0x0($s3)
    jal DrawOmnislashAuraWall
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1A44
     nop
    lh $v1, 0x2($s6)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B19D0
     ori $v0, $zero, 0x14
    subu $v0, $v0, $v1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    lui $v0, %hi(D_801DB180)
    lw $v0, %lo(D_801DB180)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $at, %hi(D_801DB180)
    sw $v1, %lo(D_801DB180)($at)
.L801B19D0:
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0x30
    beq $v0, $zero, .L801B19F4
     addiu $a0, $s6, 0x4
    ori $a1, $zero, 0x258
    addiu $a2, $zero, -0x64
    jal StartOmnislashDust
     ori $a3, $zero, 0x4
.L801B19F4:
    lh $v0, 0x2($s6)
    nop
    slti $v0, $v0, 0x34
    bne $v0, $zero, .L801B1A20
     ori $v1, $zero, 0x3C
    lui $v0, %hi(omnislash_aura_light)
    lw $v0, %lo(omnislash_aura_light)($v0)
    nop
    addiu $v0, $v0, -0x10
    lui $at, %hi(omnislash_aura_light)
    sw $v0, %lo(omnislash_aura_light)($at)
.L801B1A20:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1A44
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B1A44:
    lw $ra, 0x6C($sp)
    lw $s6, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_bushin2 801B1A70 DrawOmnislashLeapRing
# WHAT IT DOES: Draws the ring at Cloud's feet as he leaps, with some dust.
# HOW: It turns by 128 a frame and widens with a quarter of a sine wave over its 16 frames. How far it is faded follows half a sine wave and stays
#      small. Each frame starts one puff.
# Entry: nothing; the running task has the place. Exit: the packet pointer.
.section .text.DrawOmnislashLeapRing, "ax", @progbits
.globl DrawOmnislashLeapRing
DrawOmnislashLeapRing:
    addiu $sp, $sp, -0x60
    lui $a2, %hi(D_801DB1A2)
    addiu $a2, $a2, %lo(D_801DB1A2)
    addiu $a0, $a2, -0x2
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 7
    jal RotMatrix
     sh $v0, 0x0($a2)
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 6
    addiu $a0, $sp, 0x10
    lui $a1, %hi(omnislash_leap_ring_scale)
    addiu $a1, $a1, %lo(omnislash_leap_ring_scale)
    sll $v1, $v0, 7
    subu $v1, $v1, $v0
    sll $v1, $v1, 8
    sra $v1, $v1, 12
    lui $at, %hi(D_801DB1B0)
    sw $v1, %lo(D_801DB1B0)($at)
    jal ScaleMatrix
     sw $v1, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $a0, 0x2($s1)
    jal rsin
     sll $a0, $a0, 7
    lui $v1, %hi(D_801DB19A)
    addiu $v1, $v1, %lo(D_801DB19A)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a3, %hi(omnislash_packet_pointer)
    lw $a3, %lo(omnislash_packet_pointer)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    srl $v0, $v0, 5
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(omnislash_packet_pointer)
    sw $v0, %lo(omnislash_packet_pointer)($at)
    bne $v1, $zero, .L801B1BB8
     addiu $a0, $s1, 0x4
    ori $a1, $zero, 0x258
    addiu $a2, $zero, -0x64
    jal StartOmnislashDust
     ori $a3, $zero, 0x1
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x10
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1BB8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1BB8:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
