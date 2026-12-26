# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A7060 ShakeSubPicture
# WHAT IT DOES: Works out how far the picture is moved by the shaking.
# HOW: Two angles run on at speeds of their own, and the sine of each times the strength gives one direction. The
#      strength dies down with each frame. A shake that starts takes its first angles from the record.
# Entry: the record sub_picture_shake. Exit: its x and y.
.section .text.ShakeSubPicture, "ax", @progbits
.globl ShakeSubPicture
ShakeSubPicture:
    lui $a0, %hi(sub_picture_shake)
    addiu $a0, $a0, %lo(sub_picture_shake)
    lw $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800A70BC
     addiu $sp, $sp, -0x8
    lw $v0, 0x18($a0)
    nop
    bne $v0, $zero, .L800A70A8
     nop
    lui $v0, %hi(D_800AD960)
    lhu $v0, %lo(D_800AD960)($v0)
    lui $v1, %hi(D_800AD962)
    lhu $v1, %lo(D_800AD962)($v1)
    lui $at, %hi(D_800AD96E)
    sh $v0, %lo(D_800AD96E)($at)
    lui $at, %hi(D_800AD972)
    sh $v1, %lo(D_800AD972)($at)
.L800A70A8:
    lui $v0, %hi(sub_shake_step)
    lw $v0, %lo(sub_shake_step)($v0)
    sw $zero, 0x0($a0)
    j .L800A70FC
     sw $v0, 0x18($a0)
.L800A70BC:
    lui $v0, %hi(D_800AD96E)
    lhu $v0, %lo(D_800AD96E)($v0)
    lui $v1, %hi(D_800AD96C)
    lhu $v1, %lo(D_800AD96C)($v1)
    lui $a0, %hi(D_800AD970)
    lhu $a0, %lo(D_800AD970)($a0)
    addu $v0, $v0, $v1
    lui $v1, %hi(D_800AD972)
    lhu $v1, %lo(D_800AD972)($v1)
    andi $v0, $v0, 0xFFF
    lui $at, %hi(D_800AD96E)
    sh $v0, %lo(D_800AD96E)($at)
    addu $v1, $v1, $a0
    andi $v1, $v1, 0xFFF
    lui $at, %hi(D_800AD972)
    sh $v1, %lo(D_800AD972)($at)
.L800A70FC:
    lui $v0, %hi(D_800AD96E)
    lh $v0, %lo(D_800AD96E)($v0)
    lui $a0, %hi(sub_shake)
    lw $a0, %lo(sub_shake)($a0)
    sll $v0, $v0, 2
    lui $at, %hi(sin_cos_rows)
    addiu $at, $at, %lo(sin_cos_rows)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    mult $a0, $v1
    lui $a1, %hi(sin_cos_rows)
    addiu $a1, $a1, %lo(sin_cos_rows)
    mflo $v1
    bgez $v1, .L800A7140
     nop
    addiu $v1, $v1, 0xFFF
.L800A7140:
    lui $v0, %hi(D_800AD972)
    lh $v0, %lo(D_800AD972)($v0)
    sra $v1, $v1, 20
    lui $at, %hi(sub_shake_x)
    sh $v1, %lo(sub_shake_x)($at)
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lh $v1, 0x0($v0)
    nop
    mult $a0, $v1
    mflo $v1
    bgez $v1, .L800A7178
     nop
    addiu $v1, $v1, 0xFFF
.L800A7178:
    lui $v0, %hi(sub_shake_change)
    lw $v0, %lo(sub_shake_change)($v0)
    sra $v1, $v1, 20
    lui $at, %hi(sub_shake_y)
    sh $v1, %lo(sub_shake_y)($at)
    addu $v0, $a0, $v0
    lui $at, %hi(sub_shake)
    sw $v0, %lo(sub_shake)($at)
    bgez $v0, .L800A71A8
     nop
    lui $at, %hi(sub_shake)
    sw $zero, %lo(sub_shake)($at)
.L800A71A8:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine submar 800A71B4 PlayTorpedoNoise
# WHAT IT DOES: Sets the noise of the torpedoes that run near the player, and two of the warnings.
# HOW: Each running torpedo nearer than 256 adds its nearness to two sums: squared for how loud the noise is, and
#      times the cosine of its direction, to the left or the right, for where it is heard. The mean of both goes to
#      the sound driver. Any enemy torpedo that runs gives a warning, and one that follows from behind another.
# Entry: the torpedoes. Exit: the commands 166 and 174; the player's warnings.
.section .text.PlayTorpedoNoise, "ax", @progbits
.globl PlayTorpedoNoise
PlayTorpedoNoise:
    addiu $sp, $sp, -0x20
    addu $a3, $zero, $zero
    addu $a2, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    addu $t0, $zero, $zero
    lui $t1, %hi(player_sub)
    addiu $t1, $t1, %lo(player_sub)
    ori $t4, $zero, 0x100
    lui $t3, %hi(sin_cos_rows)
    addiu $t3, $t3, %lo(sin_cos_rows)
    lui $v0, %hi(torpedoes)
    addiu $v0, $v0, %lo(torpedoes)
    addiu $a0, $v0, 0x5C
    addiu $t2, $v0, 0xCDC
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L800A71FC:
    lw $v0, 0x20($a0)
    nop
    andi $v0, $v0, 0x6
    beq $v0, $zero, .L800A72C4
     sltu $v0, $a0, $t2
    bne $v0, $zero, .L800A7228
     nop
    lw $v0, 0x9C($t1)
    nop
    ori $v0, $v0, 0x8000
    sw $v0, 0x9C($t1)
.L800A7228:
    lw $a1, -0x4($a0)
    nop
    subu $a1, $t4, $a1
    bltz $a1, .L800A72C4
     nop
    lw $v1, 0x4($a0)
    nop
    slti $v0, $v1, -0x800
    beq $v0, $zero, .L800A7274
     addiu $a3, $a3, 0x1
    lw $v0, 0x20($a0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800A7274
     nop
    lw $v0, 0x9C($t1)
    nop
    ori $v0, $v0, 0x2000
    sw $v0, 0x9C($t1)
.L800A7274:
    bgez $v1, .L800A7280
     nop
    subu $v1, $zero, $v1
.L800A7280:
    bgez $v1, .L800A728C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800A728C:
    andi $v0, $v0, 0x3FFC
    addu $v0, $v0, $t3
    lw $v1, 0x0($v0)
    lw $v0, 0x0($a0)
    nop
    bgez $v0, .L800A72AC
     sra $v1, $v1, 17
    subu $v1, $zero, $v1
.L800A72AC:
    mult $v1, $a1
    mflo $v1
    mult $a1, $a1
    addu $s2, $s2, $v1
    mflo $v0
    addu $a2, $a2, $v0
.L800A72C4:
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0x20
    bne $v0, $zero, .L800A71FC
     addiu $a0, $a0, 0xC8
    beq $a3, $zero, .L800A73F4
     nop
    bgez $s2, .L800A72E8
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0xFF
.L800A72E8:
    sra $s2, $v0, 8
    bgez $a2, .L800A72F8
     addu $v1, $a2, $zero
    addiu $v1, $a2, 0xFF
.L800A72F8:
    div $zero, $s2, $a3
    bne $a3, $zero, .L800A7308
     nop
    break 7
.L800A7308:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800A7320
     lui $at, 0x8000
    bne $s2, $at, .L800A7320
     nop
    break 6
.L800A7320:
    mflo $s2
    sra $a2, $v1, 8
    div $zero, $a2, $a3
    bne $a3, $zero, .L800A7338
     nop
    break 7
.L800A7338:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800A7350
     lui $at, 0x8000
    bne $a2, $at, .L800A7350
     nop
    break 6
.L800A7350:
    mflo $a2
    bgez $s2, .L800A7360
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0x1F
.L800A7360:
    sra $s2, $v0, 5
    srl $v0, $a2, 31
    addu $v0, $a2, $v0
    sra $a2, $v0, 1
    slti $v0, $s2, -0x40
    beq $v0, $zero, .L800A7384
     slti $v0, $s2, 0x40
    addiu $s2, $zero, -0x40
    slti $v0, $s2, 0x40
.L800A7384:
    bne $v0, $zero, .L800A7390
     slti $v0, $a2, 0x80
    ori $s2, $zero, 0x3F
.L800A7390:
    bne $v0, $zero, .L800A739C
     nop
    ori $a2, $zero, 0x7F
.L800A739C:
    bne $a2, $zero, .L800A73A8
     nop
    ori $a2, $zero, 0x1
.L800A73A8:
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0xA6
    ori $s0, $zero, 0x4
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a2, %lo(sound_second_value)($at)
    jal RunSoundCommand
     addiu $s2, $s2, 0x40
    ori $v0, $zero, 0xAE
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s2, %lo(sound_second_value)($at)
    j .L800A7444
     nop
.L800A73F4:
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    ori $v0, $zero, 0xA6
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x8
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xAE
    sh $v0, 0x0($s0)
    ori $v0, $zero, 0x2
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
.L800A7444:
    jal RunSoundCommand
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine submar 800A7468 PlayEnemySubNoise
# WHAT IT DOES: Sets the noise of the enemies that are near the player, and two of the warnings.
# HOW: As for the torpedoes. When none is near, the noise stays at its least. An enemy whose alarm is on gives a
#      warning, and one that sees the player from behind another.
# Entry: the enemies. Exit: the commands 165 and 173; the player's warnings.
.section .text.PlayEnemySubNoise, "ax", @progbits
.globl PlayEnemySubNoise
PlayEnemySubNoise:
    addiu $sp, $sp, -0x20
    addu $a3, $zero, $zero
    addu $a2, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    lui $t0, %hi(player_sub)
    addiu $t0, $t0, %lo(player_sub)
    ori $t3, $zero, 0x100
    lui $t2, %hi(sin_cos_rows)
    addiu $t2, $t2, %lo(sin_cos_rows)
    lui $v0, %hi(enemy_subs)
    addiu $v0, $v0, %lo(enemy_subs)
    addiu $a0, $v0, 0x48
    addiu $t1, $v0, 0x5B8
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L800A74AC:
    lw $v0, -0x14($a0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800A7580
     nop
    lw $v0, -0x10($a0)
    nop
    andi $v0, $v0, 0xF00
    beq $v0, $zero, .L800A74E4
     nop
    lw $v0, 0x9C($t0)
    nop
    ori $v0, $v0, 0x4000
    sw $v0, 0x9C($t0)
.L800A74E4:
    lw $a1, -0x8($a0)
    nop
    subu $a1, $t3, $a1
    bltz $a1, .L800A7580
     nop
    lw $v1, -0x4($a0)
    nop
    slti $v0, $v1, -0x800
    beq $v0, $zero, .L800A7530
     addiu $a3, $a3, 0x1
    lw $v0, -0x14($a0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A7530
     nop
    lw $v0, 0x9C($t0)
    nop
    ori $v0, $v0, 0x1000
    sw $v0, 0x9C($t0)
.L800A7530:
    bgez $v1, .L800A753C
     nop
    subu $v1, $zero, $v1
.L800A753C:
    bgez $v1, .L800A7548
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800A7548:
    andi $v0, $v0, 0x3FFC
    addu $v0, $v0, $t2
    lw $v1, 0x0($v0)
    lw $v0, 0x0($a0)
    nop
    bgez $v0, .L800A7568
     sra $v1, $v1, 17
    subu $v1, $zero, $v1
.L800A7568:
    mult $v1, $a1
    mflo $v1
    mult $a1, $a1
    addu $s2, $s2, $v1
    mflo $v0
    addu $a2, $a2, $v0
.L800A7580:
    addiu $a0, $a0, 0x74
    sltu $v0, $a0, $t1
    bne $v0, $zero, .L800A74AC
     nop
    beq $a3, $zero, .L800A764C
     nop
    bgez $s2, .L800A75A4
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0xFF
.L800A75A4:
    sra $s2, $v0, 8
    bgez $a2, .L800A75B4
     addu $v1, $a2, $zero
    addiu $v1, $a2, 0xFF
.L800A75B4:
    div $zero, $s2, $a3
    bne $a3, $zero, .L800A75C4
     nop
    break 7
.L800A75C4:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800A75DC
     lui $at, 0x8000
    bne $s2, $at, .L800A75DC
     nop
    break 6
.L800A75DC:
    mflo $s2
    sra $a2, $v1, 8
    div $zero, $a2, $a3
    bne $a3, $zero, .L800A75F4
     nop
    break 7
.L800A75F4:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L800A760C
     lui $at, 0x8000
    bne $a2, $at, .L800A760C
     nop
    break 6
.L800A760C:
    mflo $a2
    bgez $s2, .L800A761C
     addu $v0, $s2, $zero
    addiu $v0, $s2, 0x1F
.L800A761C:
    sra $s2, $v0, 5
    srl $v0, $a2, 31
    addu $v0, $a2, $v0
    sra $a2, $v0, 1
    slti $v0, $s2, -0x40
    beq $v0, $zero, .L800A7640
     slti $v0, $s2, 0x40
    addiu $s2, $zero, -0x40
    slti $v0, $s2, 0x40
.L800A7640:
    bne $v0, $zero, .L800A764C
     nop
    ori $s2, $zero, 0x3F
.L800A764C:
    addiu $a2, $a2, 0x18
    slti $v0, $a2, 0x80
    bne $v0, $zero, .L800A7660
     addiu $s2, $s2, 0x40
    ori $a2, $zero, 0x7F
.L800A7660:
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0xA5
    ori $s0, $zero, 0x4
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a2, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xAD
    sh $v0, 0x0($s1)
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s2, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
