# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hmoon 801B0494 DrawHowlingMoonDustTask
# WHAT IT DOES: Moves and draws one puff of the dust.
# HOW: The puff plays its sprite for 16 frames, gets darker from frame 9 on, and loses an eighth of its speed each frame.
# Entry: nothing; the running task has the place, the step and the size in valueC. Exit: nothing.
.section .text.DrawHowlingMoonDustTask, "ax", @progbits
.globl DrawHowlingMoonDustTask
DrawHowlingMoonDustTask:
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
    lhu $v0, 0x2($s1)
    nop
    lui $at, %hi(D_801CB71C)
    sh $v0, %lo(D_801CB71C)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x9
    bne $v0, $zero, .L801B04F0
     addiu $v0, $v1, -0x9
    sll $v0, $v0, 4
    ori $v1, $zero, 0x60
    j .L801B04F4
     subu $v1, $v1, $v0
.L801B04F0:
    ori $v1, $zero, 0x60
.L801B04F4:
    lui $s0, %hi(D_801CB718)
    addiu $s0, $s0, %lo(D_801CB718)
    lui $at, %hi(D_801CB71A)
    sb $v1, %lo(D_801CB71A)($at)
    lui $at, %hi(D_801CB719)
    sb $v1, %lo(D_801CB719)($at)
    sb $v1, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(howling_moon_packet_pointer)
    lw $a3, %lo(howling_moon_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(howling_moon_packet_pointer)
    sw $v0, %lo(howling_moon_packet_pointer)($at)
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B0568
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0568:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B05D0
     nop
    lhu $v0, 0x4($s1)
    lhu $a1, 0x2($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xC($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    addiu $a1, $a1, 0x1
    sh $a1, 0x2($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    lhu $v1, 0x10($s1)
    subu $a0, $a0, $v0
    sh $a0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x10($s1)
.L801B05D0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_hmoon 801B05E8 DrawHowlingMoonStrips
# WHAT IT DOES: Draws the moon as 255 strips.
# HOW: Each strip is a quad of two lines of the texture. While the moon wavers, a sine moves the strips sideways, and the lower edge of one
#      strip is the upper edge of the next.
# Entry: work: the record in the fast RAM, with the bend, the angles, the brightness and the kind of the packets. The geometry
#        processor's matrix is set. Exit: nothing.
.section .text.DrawHowlingMoonStrips, "ax", @progbits
.globl DrawHowlingMoonStrips
DrawHowlingMoonStrips:
    addiu $sp, $sp, -0x60
    sw $s0, 0x38($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x40($sp)
    lui $s2, %hi(howling_moon_packet_pointer)
    lw $s2, %lo(howling_moon_packet_pointer)($s2)
    addiu $v0, $zero, -0x400
    sw $ra, 0x5C($sp)
    sw $fp, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s3, 0x44($sp)
    sw $s1, 0x3C($sp)
    lw $s4, 0x38($s0)
    lw $a0, 0x3C($s0)
    ori $v1, $zero, 0x400
    sh $v0, 0x10($s0)
    sh $v0, 0x12($s0)
    sh $v0, 0x1A($s0)
    sh $v0, 0x20($s0)
    addiu $v0, $zero, -0x3F8
    sh $zero, 0x14($s0)
    sh $v1, 0x18($s0)
    sh $zero, 0x1C($s0)
    sh $v0, 0x22($s0)
    sh $zero, 0x24($s0)
    sh $v1, 0x28($s0)
    sh $v0, 0x2A($s0)
    sh $zero, 0x2C($s0)
    sll $v0, $a0, 16
    sll $v1, $a0, 8
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x30($sp)
    lh $t0, 0x10($s0)
    nop
    sw $t0, 0x28($sp)
    lw $v0, 0x30($s0)
    lh $fp, 0x18($s0)
    beq $v0, $zero, .L801B06BC
     addu $a1, $zero, $zero
    jal rsin
     addu $a0, $s4, $zero
    lw $v1, 0x30($s0)
    nop
    mult $v0, $v1
    lw $v0, 0x34($s0)
    nop
    addu $s4, $s4, $v0
    mflo $v0
    sra $a1, $v0, 12
.L801B06BC:
    lui $s7, 0x2C
    ori $s7, $s7, 0xFF
    addu $s3, $zero, $zero
    lui $s5, 0xFF
    ori $s5, $s5, 0xFFFF
    lui $s6, 0xFF00
    addiu $s1, $s2, 0x7
    lhu $v0, 0x10($s0)
    lhu $v1, 0x18($s0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a1
    sh $v0, 0x10($s0)
    sh $v1, 0x18($s0)
.L801B06F0:
    lw $v0, 0x30($s0)
    nop
    beq $v0, $zero, .L801B0728
     addu $a1, $zero, $zero
    jal rsin
     addu $a0, $s4, $zero
    lw $v1, 0x30($s0)
    nop
    mult $v0, $v1
    lw $v0, 0x34($s0)
    nop
    addu $s4, $s4, $v0
    mflo $v0
    sra $a1, $v0, 12
.L801B0728:
    addiu $a0, $s0, 0x10
    addiu $a2, $s0, 0x20
    lw $t0, 0x28($sp)
    addiu $a3, $s0, 0x28
    addu $v0, $t0, $a1
    sh $v0, 0x20($s0)
    addu $v0, $fp, $a1
    sh $v0, 0x28($s0)
    addiu $v0, $s2, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s2, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s2, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s2, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $s0, 0x4
    sw $v0, 0x20($sp)
    addiu $v0, $s0, 0xC
    addiu $a1, $s0, 0x18
    jal RotAverage4
     sw $v0, 0x24($sp)
    lhu $v1, 0x20($s0)
    lhu $a0, 0x28($s0)
    lhu $a1, 0x22($s0)
    lhu $a2, 0x2A($s0)
    sw $v0, 0x8($s0)
    lhu $v0, 0x22($s0)
    lui $t0, 0x7808
    sh $v1, 0x10($s0)
    lhu $v1, 0x2A($s0)
    addiu $v0, $v0, 0x8
    sh $a0, 0x18($s0)
    sh $a1, 0x12($s0)
    sh $a2, 0x1A($s0)
    sh $v0, 0x22($s0)
    addiu $v1, $v1, 0x8
    sh $v1, 0x2A($s0)
    sll $v1, $s3, 8
    addu $v0, $t0, $v1
    addu $v1, $s7, $v1
    sw $v0, 0x5($s1)
    addiu $v0, $v0, 0x100
    sw $v1, 0xD($s1)
    addiu $v1, $v1, 0x100
    sw $v0, 0x15($s1)
    sw $v1, 0x1D($s1)
    lw $t0, 0x30($sp)
    ori $v0, $zero, 0x9
    sb $v0, -0x4($s1)
    sw $t0, -0x3($s1)
    lw $v0, 0x40($s0)
    nop
    bne $v0, $zero, .L801B0808
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B0808:
    sb $v0, 0x0($s1)
    addiu $s3, $s3, 0x1
    lw $v0, 0x8($s0)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $v1, 0x0($s2)
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x70($v0)
    and $v1, $v1, $s6
    and $v0, $v0, $s5
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v1, 0x8($s0)
    addiu $s1, $s1, 0x28
    sra $v1, $v1, 2
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    and $a0, $s2, $s5
    lw $v0, 0x70($v1)
    nop
    and $v0, $v0, $s6
    or $v0, $v0, $a0
    sw $v0, 0x70($v1)
    slti $v0, $s3, 0xFF
    bne $v0, $zero, .L801B06F0
     addiu $s2, $s2, 0x28
    lui $at, %hi(howling_moon_packet_pointer)
    sw $s2, %lo(howling_moon_packet_pointer)($at)
    lw $ra, 0x5C($sp)
    lw $fp, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_hmoon 801B08B4 DrawHowlingMoonTask
# WHAT IT DOES: Draws the moon.
# HOW: The moon faces the camera from behind the attacker. It wavers and is half clear in frames 0 to 12 and from 49 on. It gets bright over
#      8 frames, dark from frame 57 on, and ends at 65.
# Entry: nothing; the running task has the attacker's place, how far behind him the moon is in valueC and its size in stepC. The turn and
#        the way to the camera are in the globals. Exit: nothing.
.section .text.DrawHowlingMoonTask, "ax", @progbits
.globl DrawHowlingMoonTask
DrawHowlingMoonTask:
    addiu $sp, $sp, -0x60
    addiu $a0, $sp, 0x10
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lui $a0, %hi(howling_moon_matrix)
    addiu $a0, $a0, %lo(howling_moon_matrix)
    jal MulMatrix2
     addu $a1, $s0, $zero
    lh $v1, 0x14($s1)
    lui $v0, %hi(howling_moon_level_way)
    lw $v0, %lo(howling_moon_level_way)($v0)
    nop
    mult $v1, $v0
    lh $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sw $v1, 0x34($sp)
    lh $v1, 0x14($s1)
    lui $v0, %hi(D_801E3750)
    lw $v0, %lo(D_801E3750)($v0)
    nop
    mult $v1, $v0
    lh $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sw $v1, 0x38($sp)
    lh $v1, 0x14($s1)
    lui $v0, %hi(D_801E3754)
    lw $v0, %lo(D_801E3754)($v0)
    nop
    mult $v1, $v0
    addu $a0, $s0, $zero
    lh $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sw $v1, 0x3C($sp)
    lh $v0, 0x16($s1)
    addiu $a1, $sp, 0x40
    sw $v0, 0x48($sp)
    sw $v0, 0x44($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800034)
    sw $v0, %lo(D_1F800034)($at)
    lh $v0, 0x2($s1)
    nop
    sll $v0, $v0, 7
    lui $at, %hi(D_1F800038)
    sw $v0, %lo(D_1F800038)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xD
    beq $v0, $zero, .L801B0A10
     lui $s0, %hi(D_1F80003C)
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v0, $a0, 4
    jal rcos
     addu $a0, $a0, $v0
    j .L801B0A28
     sll $v0, $v0, 11
.L801B0A10:
    slti $v0, $v1, 0x31
    bne $v0, $zero, .L801B0A48
     addiu $a0, $v1, -0x31
    jal rsin
     sll $a0, $a0, 6
    sll $v0, $v0, 11
.L801B0A28:
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800030)
    sw $v0, %lo(D_1F800030)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_1F800040)
    sw $v0, %lo(D_1F800040)($at)
    j .L801B0A58
     nop
.L801B0A48:
    lui $at, %hi(D_1F800030)
    sw $zero, %lo(D_1F800030)($at)
    lui $at, %hi(D_1F800040)
    sw $zero, %lo(D_1F800040)($at)
.L801B0A58:
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0A78
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0AA0
     sll $v0, $v0, 2
.L801B0A78:
    slti $v0, $v1, 0x39
    bne $v0, $zero, .L801B0A9C
     addiu $v0, $v1, -0x39
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x60
    j .L801B0AA0
     subu $v0, $v0, $v1
.L801B0A9C:
    ori $v0, $zero, 0x60
.L801B0AA0:
    sw $v0, %lo(D_1F80003C)($s0)
    jal DrawHowlingMoonStrips
     addu $a0, $s0, $zero
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x41
    bne $v0, $zero, .L801B0AC4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0AC4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0AE8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0AE8:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_hmoon 801B0B00 DirectHowlingMoonTask
# WHAT IT DOES: Runs the limit break frame by frame.
# HOW: Each frame works out the turn that lets the moon face the camera, first round the upright axis and then up or down. Frame 2 starts the
#      moon 2400 above the attacker's place. Frames 58 to 60 throw up 16 puffs of dust each. The stage is red from frame 0 to 70. Frame 65
#      tells the battle of the hits, frame 70 ends the task and the sound.
# Entry: nothing; the running task has the attacker's middle, and how far behind him the moon is in valueC. Exit: nothing.
.section .text.DirectHowlingMoonTask, "ax", @progbits
.globl DirectHowlingMoonTask
DirectHowlingMoonTask:
    addiu $sp, $sp, -0x80
    sw $s5, 0x74($sp)
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    sw $s0, 0x60($sp)
    lui $s0, %hi(camera_eye)
    addiu $s0, $s0, %lo(camera_eye)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x78($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $s5
    lh $v0, 0x0($s0)
    lh $v1, 0x4($s4)
    lui $s2, %hi(howling_moon_level_way)
    addiu $s2, $s2, %lo(howling_moon_level_way)
    sw $zero, 0x14($sp)
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_80158D04)
    lh $v0, %lo(D_80158D04)($v0)
    lh $v1, 0x8($s4)
    addu $a1, $s2, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lui $a0, %hi(howling_moon_front)
    addiu $a0, $a0, %lo(howling_moon_front)
    addu $a1, $s2, $zero
    addiu $s1, $sp, 0x30
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    lui $s3, %hi(howling_moon_matrix)
    addiu $s3, $s3, %lo(howling_moon_matrix)
    addu $a1, $s3, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    lh $v0, 0x0($s0)
    lh $v1, 0x4($s4)
    addiu $s0, $sp, 0x20
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lui $v0, %hi(D_80158D02)
    lh $v0, %lo(D_80158D02)($v0)
    lh $v1, 0x6($s4)
    addu $a0, $s0, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x24($sp)
    lui $v0, %hi(D_80158D04)
    lh $v0, %lo(D_80158D04)($v0)
    lh $v1, 0x8($s4)
    addu $a1, $s0, $zero
    subu $v0, $v0, $v1
    jal func_8003A08C
     sw $v0, 0x28($sp)
    addu $a0, $s2, $zero
    addu $a1, $s0, $zero
    jal AngleBetweenVectors
     addu $a2, $s1, $zero
    addu $a0, $v0, $zero
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    jal MulMatrix2
     addu $a1, $s3, $zero
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0FEC
     ori $v0, $zero, 0x2
    lh $v1, 0x2($s4)
    nop
    bne $v1, $v0, .L801B0CF4
     ori $v0, $zero, 0x1
    lui $a0, %hi(DrawHowlingMoonTask)
    addiu $a0, $a0, %lo(DrawHowlingMoonTask)
    jal StartEffectTask
     sh $v0, 0x1C($s4)
    sll $v0, $v0, 5
    lui $a0, %hi(howling_moon_attacker)
    lw $a0, %lo(howling_moon_attacker)($a0)
    addu $s1, $v0, $s5
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $v0
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lwr $v1, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $v0
    lwl $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lwr $a0, 0x0($at)
    swl $v1, 0x7($s1)
    swr $v1, 0x4($s1)
    swl $a0, 0xB($s1)
    swr $a0, 0x8($s1)
    lhu $v0, 0x6($s1)
    nop
    addiu $v0, $v0, -0x960
    sh $v0, 0x6($s1)
    lhu $v1, 0x14($s4)
    ori $v0, $zero, 0xC80
    sh $v0, 0x16($s1)
    sh $v1, 0x14($s1)
.L801B0CF4:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x3A
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L801B0EFC
     nop
    ori $s5, $zero, 0xC80
    addu $s3, $zero, $zero
.L801B0D14:
    lui $a0, %hi(DrawHowlingMoonDustTask)
    addiu $a0, $a0, %lo(DrawHowlingMoonDustTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(howling_moon_attacker)
    lw $a0, %lo(howling_moon_attacker)($a0)
    addu $s1, $v0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4F)
    addiu $at, $at, %lo(D_80151A4F)
    addu $at, $at, $v0
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lwr $v1, 0x0($at)
    lui $at, %hi(D_80151A53)
    addiu $at, $at, %lo(D_80151A53)
    addu $at, $at, $v0
    lwl $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lwr $a0, 0x0($at)
    swl $v1, 0x7($s1)
    swr $v1, 0x4($s1)
    swl $a0, 0xB($s1)
    swr $a0, 0x8($s1)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0DC0
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0DC0:
    sra $s2, $v0, 12
    sll $v0, $s2, 12
    jal func_80042DA8
     subu $s2, $v1, $v0
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $a0, $s2, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal rsin
     addiu $s0, $v0, 0xC8
    mult $v0, $s0
    addu $a0, $s2, $zero
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s1)
    mult $v0, $s0
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s2, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 4
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rsin
     addiu $s0, $v0, 0x50
    mult $v0, $s0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0xC($s1)
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0xA00
    mult $s5, $s0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($s1)
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B0D14
     nop
.L801B0EFC:
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0F34
     ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lh $v0, 0x2($s4)
    j .L801B0F50
     sll $s0, $v0, 8
.L801B0F34:
    slti $v0, $v1, 0x3E
    bne $v0, $zero, .L801B0F50
     ori $s0, $zero, 0x800
    addiu $v0, $v1, -0x3E
    sll $v0, $v0, 8
    ori $v1, $zero, 0x800
    subu $s0, $v1, $v0
.L801B0F50:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x41
    bne $v1, $v0, .L801B0F98
     nop
    addu $s3, $zero, $zero
    ori $s1, $zero, 0x1
.L801B0F68:
    lui $v1, %hi(howling_moon_targets)
    lw $v1, %lo(howling_moon_targets)($v1)
    sllv $v0, $s1, $s3
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0F88
     nop
    jal ShowTargetHit
     addu $a0, $s3, $zero
.L801B0F88:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0xA
    bne $v0, $zero, .L801B0F68
     nop
.L801B0F98:
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L801B0FD4
     addiu $a0, $s4, 0x4
    addu $s0, $zero, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal GetSoundPan
     sh $v0, 0x0($s4)
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     addu $a2, $zero, $zero
.L801B0FD4:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B0FEC:
    lw $ra, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x80
    jr $ra
     nop

# @routine m_hmoon 801B1014 SetUpHowlingMoonTask
# WHAT IT DOES: Finds the attacker's middle and starts the limit break with its two sounds.
# HOW: The moon stands behind the attacker by the size of his body and 384 more, but not further than 1900.
# Entry: nothing; the attacker is in the global. Exit: nothing; the task ends at once.
.section .text.SetUpHowlingMoonTask, "ax", @progbits
.globl SetUpHowlingMoonTask
SetUpHowlingMoonTask:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(DirectHowlingMoonTask)
    addiu $a0, $a0, %lo(DirectHowlingMoonTask)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lui $a0, %hi(howling_moon_attacker)
    lw $a0, %lo(howling_moon_attacker)($a0)
    addiu $s1, $s0, 0x4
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
     addu $a2, $s1, $zero
    lui $a0, %hi(howling_moon_attacker)
    lw $a0, %lo(howling_moon_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0x180
    slti $v0, $v1, 0x76D
    bne $v0, $zero, .L801B10F4
     addu $a0, $s1, $zero
    ori $v1, $zero, 0x76C
.L801B10F4:
    sh $v1, 0x14($s0)
    jal GetSoundPan
     sh $zero, 0x1C($s0)
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x128
    jal GetSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x1AA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
