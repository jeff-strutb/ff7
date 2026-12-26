# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800AF98C UpdateFortExplosion
# WHAT IT DOES: Draws an explosion on the map and moves it on by one frame.
# HOW: A table holds the look, the time and the picture of each step. Look 0 covers the map, 1 is added to it and 4 is
#      added by a quarter. When the last step begins, the units near the place are hit by a unit made up for that.
# Entry: the packet and the explosion. Exit: nothing.
.section .text.UpdateFortExplosion, "ax", @progbits
.globl UpdateFortExplosion
UpdateFortExplosion:
    addiu $sp, $sp, -0xE0
    sw $s1, 0xD4($sp)
    addu $s1, $a0, $zero
    sw $s0, 0xD0($sp)
    addu $s0, $a1, $zero
    addiu $a3, $sp, 0x88
    lui $a2, %hi(D_800A0234)
    addiu $a2, $a2, %lo(D_800A0234)
    or $v0, $a3, $a2
    andi $v0, $v0, 0x3
    sw $ra, 0xDC($sp)
    beq $v0, $zero, .L800AFA18
     sw $s2, 0xD8($sp)
    addiu $t0, $a2, 0x40
.L800AF9C4:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    lwl $a1, 0xF($a2)
    lwr $a1, 0xC($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    swl $a1, 0xF($a3)
    swr $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AF9C4
     addiu $a3, $a3, 0x10
    j .L800AFA48
     nop
.L800AFA18:
    addiu $t0, $a2, 0x40
.L800AFA1C:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AFA1C
     addiu $a3, $a3, 0x10
.L800AFA48:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    lbu $v1, 0x8($s0)
    nop
    sltiu $v0, $v1, 0x40
    bne $v0, $zero, .L800AFA8C
     sltiu $v0, $v1, 0xB
    ori $v0, $zero, 0xFF
    sb $v0, 0x8($s0)
    j .L800AFCFC
     sb $zero, 0x9($s0)
.L800AFA8C:
    beq $v0, $zero, .L800AFCEC
     nop
    lbu $v0, 0x9($s0)
    nop
    bne $v0, $zero, .L800AFB04
     ori $a0, $zero, 0x340
    lbu $v0, 0x8($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x8($s0)
    lbu $v1, 0x8($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $sp, $v0
    lbu $v0, 0x8A($v0)
    lbu $v1, 0x8($s0)
    addiu $v0, $v0, -0x1
    sb $v0, 0x9($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $sp, $v0
    lbu $v0, 0x8C($v0)
    ori $a1, $zero, 0xF3
    jal GetClut
     sb $v0, 0xA($s0)
    j .L800AFB14
     sh $v0, 0xE($s1)
.L800AFB04:
    lbu $v0, 0x9($s0)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x9($s0)
.L800AFB14:
    lbu $v0, 0x8($s0)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v0, $sp, $v1
    lh $s2, 0x88($v0)
    nop
    bne $s2, $zero, .L800AFB4C
     ori $v0, $zero, 0x1
    addu $a0, $s1, $zero
    jal SetSemiTrans
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x1
.L800AFB4C:
    bne $s2, $v0, .L800AFB7C
     ori $v0, $zero, 0x4
    addu $a0, $s1, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x340
    jal GetTPage
     addu $a3, $zero, $zero
    sh $v0, 0x16($s1)
    ori $v0, $zero, 0x4
.L800AFB7C:
    bne $s2, $v0, .L800AFBA4
     addu $a0, $s1, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x3
    ori $a2, $zero, 0x340
    jal GetTPage
     addu $a3, $zero, $zero
    sh $v0, 0x16($s1)
.L800AFBA4:
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 6
    sb $v0, 0xC($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x4
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x40
    sb $v0, 0xD($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x3F
    sb $v0, 0x14($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x4
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x40
    sb $v0, 0x15($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 6
    sb $v0, 0x1C($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x4
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x5F
    sb $v0, 0x1D($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x3
    sll $v0, $v0, 6
    addiu $v0, $v0, 0x3F
    sb $v0, 0x24($s1)
    lbu $v0, 0xA($s0)
    nop
    andi $v0, $v0, 0x4
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x5F
    sb $v0, 0x25($s1)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x80
    sh $v0, 0x8($s1)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x68
    sh $v0, 0xA($s1)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0xC0
    sh $v0, 0x10($s1)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x68
    sh $v0, 0x12($s1)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x80
    sh $v0, 0x18($s1)
    lhu $v0, 0x2($s0)
    addu $a1, $s1, $zero
    addiu $v0, $v0, 0x88
    sh $v0, 0x1A($s1)
    lhu $v0, 0x0($s0)
    lui $a0, %hi(fort_current_buffer)
    lw $a0, %lo(fort_current_buffer)($a0)
    addiu $v0, $v0, 0xC0
    sh $v0, 0x20($a1)
    lhu $v0, 0x2($s0)
    addiu $a0, $a0, 0x70
    addiu $v0, $v0, 0x88
    jal AddPrim
     sh $v0, 0x22($a1)
    j .L800AFCFC
     nop
.L800AFCEC:
    lbu $v0, 0x8($s0)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x8($s0)
.L800AFCFC:
    lbu $v1, 0x8($s0)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L800AFD58
     addiu $a0, $sp, 0x10
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x100
    sh $v0, 0x58($sp)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x210
    sh $v0, 0x5A($sp)
    lhu $v1, 0x4($s0)
    ori $v0, $zero, 0x20
    sb $v0, 0x32($sp)
    sb $v0, 0x33($sp)
    sh $v1, 0x5C($sp)
    lbu $v0, 0xB($s0)
    nop
    sb $v0, 0x22($sp)
    lbu $v0, 0xC($s0)
    jal HitFortEnemies
     sb $v0, 0x53($sp)
.L800AFD58:
    lw $ra, 0xDC($sp)
    lw $s2, 0xD8($sp)
    lw $s1, 0xD4($sp)
    lw $s0, 0xD0($sp)
    addiu $sp, $sp, 0xE0
    jr $ra
     nop

# @routine condor 800AFD74 StartFortExplosion
# WHAT IT DOES: Starts an explosion where a shot is.
# HOW: Takes the first of the eight places that is free, with the shot's place, attack and kind, and plays the sound.
# Entry: the shot. Exit: 1, or 0 when all places are taken.
.section .text.StartFortExplosion, "ax", @progbits
.globl StartFortExplosion
StartFortExplosion:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(fort_explosions)
    addiu $a0, $a0, %lo(fort_explosions)
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s3, 0x1C($sp)
    ori $s3, $zero, 0x29
    sw $ra, 0x20($sp)
    sw $s0, 0x10($sp)
.L800AFDA0:
    lbu $v1, 0x8($a0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800AFE94
     ori $v0, $zero, 0x40
    lhu $s0, 0x48($s1)
    lui $at, %hi(sound_command)
    sh $s3, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     andi $s0, $s0, 0x1FF
    ori $v0, $zero, 0xF
    lui $at, %hi(sound_command)
    sh $s3, %lo(sound_command)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    srl $s0, $s0, 2
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    sll $v1, $s2, 16
    sra $v1, $v1, 12
    lui $at, %hi(D_8011CB44)
    addiu $at, $at, %lo(D_8011CB44)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lhu $v0, 0x50($s1)
    nop
    lui $at, %hi(fort_explosions)
    addiu $at, $at, %lo(fort_explosions)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x52($s1)
    nop
    lui $at, %hi(D_8011CB3E)
    addiu $at, $at, %lo(D_8011CB3E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x54($s1)
    nop
    lui $at, %hi(D_8011CB40)
    addiu $at, $at, %lo(D_8011CB40)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lbu $v0, 0x12($s1)
    nop
    lui $at, %hi(D_8011CB47)
    addiu $at, $at, %lo(D_8011CB47)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $a0, 0x43($s1)
    nop
    lui $at, %hi(D_8011CB48)
    addiu $at, $at, %lo(D_8011CB48)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    j .L800AFEB4
     ori $v0, $zero, 0x1
.L800AFE94:
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800AFDA0
     addiu $a0, $a0, 0x10
    addu $v0, $zero, $zero
.L800AFEB4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800AFED4 MoveFortShot
# WHAT IT DOES: Moves a shot on by one step.
# HOW: The pose says what kind of shot it is. Poses 0 and 1 roll over the ground, hit what is near and end when their
#      time, kept in the health, is over. Poses 2 and 3 fly in an arc and explode at their goal. Poses 4 and 5 go
#      straight on, three steps at a time, and end soon after they hit.
# Entry: the shot. Exit: nothing.
.section .text.MoveFortShot, "ax", @progbits
.globl MoveFortShot
MoveFortShot:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal StepFortUnit
     addu $s0, $a0, $zero
    lbu $v1, 0x2B($s0)
    nop
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800AFFEC
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0280)
    addiu $at, $at, %lo(D_800A0280)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AFF18:
    lhu $v0, 0x60($s0)
    addu $a0, $s0, $zero
    addiu $v0, $v0, 0x80
    jal HitFortEnemies
     sh $v0, 0x60($s0)
    j .L800AFFE8
     nop
.L800AFF34:
    lhu $v1, 0x60($s0)
    lhu $v0, 0xE($s0)
    lhu $a0, 0x52($s0)
    addiu $v1, $v1, 0x200
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    sh $v1, 0x60($s0)
    lhu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x52($s0)
    addiu $v1, $v1, 0x14
    j .L800AFFE8
     sh $v1, 0xE($s0)
.L800AFF68:
    jal StepFortUnit
     addu $a0, $s0, $zero
    jal StepFortUnit
     addu $a0, $s0, $zero
    lbu $v0, 0x10($s0)
    ori $v1, $zero, 0x200
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800AFFC4
     sh $v1, 0x60($s0)
    lbu $v1, 0x43($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800AFFAC
     nop
    jal HitFortEnemies
     addu $a0, $s0, $zero
    j .L800AFFB8
     sll $v0, $v0, 16
.L800AFFAC:
    jal HitFortAlly
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
.L800AFFB8:
    beq $v0, $zero, .L800AFFC4
     ori $v0, $zero, 0x2
    sb $v0, 0x10($s0)
.L800AFFC4:
    lbu $v0, 0x10($s0)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x10($s0)
    lbu $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800AFFE8
     nop
    sh $zero, 0x0($s0)
.L800AFFE8:
    lbu $v1, 0x2B($s0)
.L800AFFEC:
    nop
    bltz $v1, .L800B00E0
     nop
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800B005C
     slti $v0, $v1, 0x4
    lbu $v0, 0x10($s0)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x10($s0)
    lbu $v0, 0x10($s0)
    nop
    bne $v0, $zero, .L800B00E0
     nop
    ori $v0, $zero, 0x29
    sh $zero, 0x0($s0)
    sb $zero, 0x5($s0)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800B00E0
     nop
.L800B005C:
    beq $v0, $zero, .L800B00E0
     nop
    lh $v0, 0x52($s0)
    lhu $v1, 0x28($s0)
    addiu $v0, $v0, 0x200
    slt $v1, $v1, $v0
    bne $v1, $zero, .L800B00C4
     addu $a0, $zero, $zero
    lhu $v1, 0x26($s0)
    lh $v0, 0x48($s0)
    nop
    bne $v1, $v0, .L800B0094
     nop
    sh $zero, 0x58($s0)
.L800B0094:
    lhu $v1, 0x28($s0)
    lh $v0, 0x4A($s0)
    nop
    bne $v1, $v0, .L800B00AC
     nop
    sh $zero, 0x5A($s0)
.L800B00AC:
    lhu $v0, 0x58($s0)
    lhu $v1, 0x5A($s0)
    nop
    or $v0, $v0, $v1
    bne $v0, $zero, .L800B00CC
     addu $v0, $a0, $zero
.L800B00C4:
    ori $a0, $zero, 0x1
    addu $v0, $a0, $zero
.L800B00CC:
    beq $v0, $zero, .L800B00E0
     addu $a0, $s0, $zero
    sh $zero, 0x0($a0)
    jal StartFortExplosion
     sb $zero, 0x5($a0)
.L800B00E0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table condor 800A0280 D_800A0280
.section .rodata.D_800A0280, "a", @progbits
.globl D_800A0280
D_800A0280:
    .word .L800AFF18
    .word .L800AFF18
    .word .L800AFF34
    .word .L800AFF34
    .word .L800AFF68
    .word .L800AFF68

# @routine condor 800B00F4 UpdateFortEffects
# WHAT IT DOES: Moves all shots and pictures of blows on.
# HOW: Goes through the slots behind the units while the battle runs. Each has its own time from one step to the next.
# Entry: nothing. Exit: nothing.
.section .text.UpdateFortEffects, "ax", @progbits
.globl UpdateFortEffects
UpdateFortEffects:
    lui $v0, %hi(fort_cursor_mode)
    lw $v0, %lo(fort_cursor_mode)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800B02C0
     sw $s0, 0x10($sp)
    lui $v0, %hi(fort_paused)
    lh $v0, %lo(fort_paused)($v0)
    nop
    bne $v0, $zero, .L800B02C0
     nop
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0x7
    beq $v1, $v0, .L800B02C0
     ori $s2, $zero, 0x28
    lui $s1, %hi(D_800BFB80)
    addiu $s1, $s1, %lo(D_800BFB80)
    addiu $s3, $s1, -0x12C0
    addiu $s0, $s1, 0x5
.L800B0154:
    lhu $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L800B02A0
     nop
    lhu $v0, 0x13($s0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x13($s0)
    lhu $v0, 0x13($s0)
    nop
    bne $v0, $zero, .L800B02A0
     nop
    lhu $v0, 0x15($s0)
    lhu $v1, 0x1($s0)
    sh $v0, 0x13($s0)
    ori $v0, $zero, 0x18
    bne $v1, $v0, .L800B01AC
     ori $v0, $zero, 0x7
    jal MoveFortShot
     addu $a0, $s1, $zero
    j .L800B02A4
     addiu $s0, $s0, 0x78
.L800B01AC:
    lbu $v1, 0x25($s0)
    nop
    bne $v1, $v0, .L800B01FC
     nop
    lbu $v0, 0x3E($s0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $s3
    lbu $v0, 0x5($v1)
    nop
    beq $v0, $zero, .L800B01E8
     nop
    sh $zero, 0x0($s1)
.L800B01E8:
    lbu $v1, 0x2A($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B01FC
     nop
    sh $zero, 0x0($s1)
.L800B01FC:
    lhu $v1, 0x1($s0)
    ori $v0, $zero, 0xB
    bne $v1, $v0, .L800B0280
     addu $a0, $s1, $zero
    ori $a1, $zero, 0x14
    jal FindFortUnitsNear
     ori $a2, $zero, 0x28
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $v1, $zero, -0x1
    beq $v0, $v1, .L800B0280
     addu $a0, $s1, $zero
    sh $zero, 0x0($s1)
    jal StartFortExplosion
     sb $zero, 0x0($s0)
    lbu $v0, 0x3C($s0)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $a0, $v1, $s3
    lhu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800B0280
     ori $v0, $zero, 0xD
    lhu $v1, 0x6($a0)
    nop
    bne $v1, $v0, .L800B0280
     nop
    lhu $v0, 0x24($a0)
    nop
    andi $v0, $v0, 0x7F
    sh $v0, 0x24($a0)
.L800B0280:
    jal AnimateFortUnit
     addu $a0, $s1, $zero
    lbu $v1, 0x27($s0)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800B02A0
     nop
    sh $zero, 0x0($s1)
    sb $zero, 0x0($s0)
.L800B02A0:
    addiu $s0, $s0, 0x78
.L800B02A4:
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x46
    bne $v0, $zero, .L800B0154
     addiu $s1, $s1, 0x78
.L800B02C0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800B02E0 SetFortWayFromAngle
# WHAT IT DOES: Turns an angle and a length into a way on the map.
# HOW: The sine and cosine come from the part of the angle below a quarter turn. The quarter then says which of them is
#      x and which is y, and their signs.
# Entry: the angle, 4096 to a turn, and the length. Exit: the way in fort_step_x and fort_step_y.
.section .text.SetFortWayFromAngle, "ax", @progbits
.globl SetFortWayFromAngle
SetFortWayFromAngle:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x14($sp)
    andi $s1, $s2, 0x3FF
    sw $ra, 0x1C($sp)
    jal rsin
     addu $a0, $s1, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    mflo $v0
    jal rcos
     sra $s1, $v0, 12
    mult $v0, $s0
    andi $s2, $s2, 0xC00
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x400
    beq $s2, $v0, .L800B0384
     slti $v0, $s2, 0x401
    beq $v0, $zero, .L800B0358
     nop
    beq $s2, $zero, .L800B0374
     subu $v0, $zero, $s1
    j .L800B03D8
     nop
.L800B0358:
    ori $v0, $zero, 0x800
    beq $s2, $v0, .L800B03A4
     ori $v0, $zero, 0xC00
    beq $s2, $v0, .L800B03C0
     nop
    j .L800B03D8
     nop
.L800B0374:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    j .L800B03E0
     nop
.L800B0384:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    subu $v0, $zero, $s1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B03E8
     nop
.L800B03A4:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $s1, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B03E8
     nop
.L800B03C0:
    lui $at, %hi(fort_step_x)
    sw $v1, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $s1, %lo(fort_step_y)($at)
    j .L800B03E8
     nop
.L800B03D8:
    lui $at, %hi(fort_step_x)
    sw $s1, %lo(fort_step_x)($at)
.L800B03E0:
    lui $at, %hi(fort_step_y)
    sw $v1, %lo(fort_step_y)($at)
.L800B03E8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine condor 800B0404 SetFortShotForm
# WHAT IT DOES: Gives a new shot the form that belongs to the one who fires it, and plays its sound.
# HOW: Kinds 4 and 19 shoot a small arrow, 5 one rock, 6 three beside each other, 7 and 8 the shots that fly in an arc.
#      The two rocks at the sides are made from the middle one, whose kind is 24.
# Entry: the one who fires and the shot. Exit: nothing.
.section .text.SetFortShotForm, "ax", @progbits
.globl SetFortShotForm
SetFortShotForm:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x6($a0)
    nop
    addiu $v1, $v0, -0x4
    sltiu $v0, $v1, 0x15
    beq $v0, $zero, .L800B05EC
     addu $s0, $a1, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0298)
    addiu $at, $at, %lo(D_800A0298)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B044C:
    ori $v0, $zero, 0x4
    sb $v0, 0x2B($s0)
    ori $v0, $zero, 0x2
    ori $s1, $zero, 0x2A
    sb $v0, 0x23($s0)
    sb $v0, 0x22($s0)
    lhu $v0, 0x4A($s0)
    lhu $v1, 0x52($s0)
    addiu $v0, $v0, -0x10
    addiu $v1, $v1, -0x10
    sh $v0, 0x4A($s0)
    sh $v1, 0x52($s0)
    lhu $s0, 0x48($s0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     andi $s0, $s0, 0x1FF
    ori $v0, $zero, 0xE4
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    srl $s0, $s0, 2
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    j .L800B05EC
     nop
.L800B04D4:
    lhu $v0, 0x48($s0)
    ori $v1, $zero, 0x29
    sb $zero, 0x2B($s0)
    lui $at, %hi(sound_command)
    sh $v1, %lo(sound_command)($at)
    j .L800B0520
     ori $v1, $zero, 0xF3
.L800B04F0:
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    jal CreateFortShot
     sb $zero, 0x2B($s0)
    addu $a0, $s0, $zero
    jal CreateFortShot
     ori $a1, $zero, 0x1
    lhu $v0, 0x48($s0)
    ori $v1, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v1, %lo(sound_command)($at)
    ori $v1, $zero, 0xE6
.L800B0520:
    lui $at, %hi(sound_second_value)
    sw $v1, %lo(sound_second_value)($at)
    andi $v0, $v0, 0x1FF
    srl $v0, $v0, 2
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    j .L800B05EC
     nop
.L800B0548:
    j .L800B0554
     ori $v0, $zero, 0x2
.L800B0550:
    ori $v0, $zero, 0x3
.L800B0554:
    sb $v0, 0x2B($s0)
    lhu $v0, 0x4A($s0)
    lhu $v1, 0x52($s0)
    addiu $v0, $v0, -0x28
    sh $v0, 0x4A($s0)
    lhu $v0, 0x48($s0)
    addiu $v1, $v1, -0x28
    sh $v1, 0x52($s0)
    ori $v1, $zero, 0x29
    lui $at, %hi(sound_command)
    sh $v1, %lo(sound_command)($at)
    andi $v0, $v0, 0x1FF
    srl $v0, $v0, 2
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0xE7
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800B05EC
     nop
.L800B05AC:
    lbu $v0, 0x2B($s0)
    nop
    bne $v0, $zero, .L800B05D0
     nop
    lhu $v0, 0x48($s0)
    lhu $v1, 0x50($s0)
    addiu $v0, $v0, -0x10
    j .L800B05E0
     addiu $v1, $v1, -0x10
.L800B05D0:
    lhu $v0, 0x48($s0)
    lhu $v1, 0x50($s0)
    addiu $v0, $v0, 0x10
    addiu $v1, $v1, 0x10
.L800B05E0:
    sh $v0, 0x48($s0)
    sh $v1, 0x50($s0)
    sb $zero, 0x2B($s0)
.L800B05EC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table condor 800A0298 D_800A0298
.section .rodata.D_800A0298, "a", @progbits
.globl D_800A0298
D_800A0298:
    .word .L800B044C
    .word .L800B04D4
    .word .L800B04F0
    .word .L800B0548
    .word .L800B0550
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B044C
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05EC
    .word .L800B05AC

# @routine condor 800B0604 CreateFortShot
# WHAT IT DOES: Makes a shot at the place of the unit that fires it.
# HOW: Takes a free slot behind the units and lets the ordinary routine make a unit there. The shot then gets the place,
#      the turn and the attack of the one who fires, its form and its goal. The goal lies 100 steps ahead, or as far as
#      the unit reaches for the shots that fly in an arc. These start upwards so that they are down again at the goal.
# Entry: the unit; the kind of the shot, or 0 and 1 for the rocks beside a rock. Exit: its slot, -1 when none is free.
.section .text.CreateFortShot, "ax", @progbits
.globl CreateFortShot
CreateFortShot:
    addiu $sp, $sp, -0x38
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(D_800BFB80)
    addiu $a0, $a0, %lo(D_800BFB80)
    ori $v1, $zero, 0x28
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
.L800B0638:
    lhu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800B065C
     addu $s5, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x45
    bne $v0, $zero, .L800B0638
     addiu $a0, $a0, 0x78
    ori $s5, $zero, 0xFFFF
.L800B065C:
    andi $a2, $s5, 0xFFFF
    ori $v0, $zero, 0xFFFF
    beq $a2, $v0, .L800B0D24
     sll $v0, $s1, 16
    sra $s2, $v0, 16
    slti $s4, $s2, 0x2
    beq $s4, $zero, .L800B0680
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x18
.L800B0680:
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $a0, 0x0($v0)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $zero, 0x3($v0)
    sh $zero, 0x4($v0)
    sll $v0, $a2, 4
    subu $v0, $v0, $a2
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    sll $v0, $v0, 3
    sb $zero, 0x2($v1)
    sb $zero, 0x1($v1)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    addu $s3, $v0, $v1
    lbu $v0, 0x1($a1)
    addiu $a3, $sp, 0x10
    sh $v0, 0x10($sp)
    lbu $v0, 0x2($a1)
    addu $a0, $s3, $zero
    jal CreateFortUnit
     sh $v0, 0x12($sp)
    lhu $v0, 0x48($s0)
    nop
    sh $v0, 0x48($s3)
    lhu $v0, 0x4A($s0)
    nop
    sh $v0, 0x4A($s3)
    lhu $v0, 0x4C($s0)
    nop
    sh $v0, 0x4C($s3)
    lhu $v0, 0x50($s0)
    nop
    sh $v0, 0x50($s3)
    lhu $v0, 0x52($s0)
    nop
    sh $v0, 0x52($s3)
    lhu $v0, 0x54($s0)
    nop
    sh $v0, 0x54($s3)
    lhu $a0, 0x34($s0)
    lhu $v0, 0x4C($s3)
    lhu $v1, 0x54($s3)
    addiu $v0, $v0, -0x14
    addiu $v1, $v1, -0x14
    sh $v0, 0x4C($s3)
    sh $a0, 0x34($s3)
    sh $v1, 0x54($s3)
    lbu $v1, 0x12($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0x18($s3)
    sh $v0, 0x1A($s3)
    sb $v1, 0x12($s3)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x43($s3)
    slti $v0, $s2, 0x19
    beq $v0, $zero, .L800B0858
     nop
    beq $s4, $zero, .L800B07A8
     nop
    sb $s1, 0x2B($s3)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x10($s3)
    lbu $v0, 0x43($s0)
    j .L800B07B4
     sb $v0, 0x43($s3)
.L800B07A8:
    lbu $v0, 0x14($s0)
    nop
    sb $v0, 0x10($s3)
.L800B07B4:
    addu $a0, $s0, $zero
    jal SetFortShotForm
     addu $a1, $s3, $zero
    lhu $v0, 0x30($s3)
    lhu $v1, 0x32($s3)
    lui $a1, 0x8018
    addu $v0, $v0, $v1
    andi $v0, $v0, 0xFFFF
    addu $v0, $v0, $a1
    lhu $v1, 0x0($v0)
    ori $v0, $zero, 0xFFFF
    andi $a0, $v1, 0xFFFF
    bne $a0, $v0, .L800B0804
     ori $v0, $zero, 0xFFFE
    ori $v0, $zero, 0xFF
    sb $v0, 0x2C($s3)
    jal SetFortUnitModel
     addu $a0, $s3, $zero
    j .L800B0858
     nop
.L800B0804:
    bne $a0, $v0, .L800B081C
     nop
    lhu $v0, 0x30($s3)
    sh $zero, 0x32($s3)
    addu $v0, $v0, $a1
    lhu $v1, 0x0($v0)
.L800B081C:
    nop
    andi $a1, $v1, 0x80
    beq $a1, $zero, .L800B0830
     andi $a0, $v1, 0xFF
    addu $a0, $zero, $zero
.L800B0830:
    srl $v0, $v1, 8
    sb $a0, 0x2B($s3)
    bne $a1, $zero, .L800B0848
     sb $v0, 0x2C($s3)
    jal SetFortUnitModel
     addu $a0, $s3, $zero
.L800B0848:
    lhu $v0, 0x32($s3)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x32($s3)
.L800B0858:
    lbu $v0, 0x10($s3)
    lbu $v1, 0x2B($s3)
    sb $v0, 0x11($s3)
    slti $v0, $v1, 0x4
    beq $v0, $zero, .L800B0964
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800B0964
     nop
    lhu $s2, 0x34($s3)
    lbu $s0, 0x14($s0)
    andi $s1, $s2, 0x3FF
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s0
    addu $a0, $s1, $zero
    mflo $v0
    jal rcos
     sra $s1, $v0, 12
    mult $v0, $s0
    andi $s2, $s2, 0xC00
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x400
    beq $s2, $v0, .L800B0900
     slti $v0, $s2, 0x401
    beq $v0, $zero, .L800B08D4
     nop
    beq $s2, $zero, .L800B08F0
     subu $v0, $zero, $s1
    j .L800B0954
     nop
.L800B08D4:
    ori $v0, $zero, 0x800
    beq $s2, $v0, .L800B0920
     ori $v0, $zero, 0xC00
    beq $s2, $v0, .L800B093C
     nop
    j .L800B0954
     nop
.L800B08F0:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    j .L800B0A4C
     nop
.L800B0900:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    subu $v0, $zero, $s1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B0A54
     nop
.L800B0920:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $s1, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B0A54
     nop
.L800B093C:
    lui $at, %hi(fort_step_x)
    sw $v1, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $s1, %lo(fort_step_y)($at)
    j .L800B0A54
     nop
.L800B0954:
    lui $at, %hi(fort_step_x)
    sw $s1, %lo(fort_step_x)($at)
    j .L800B0A4C
     nop
.L800B0964:
    lhu $s2, 0x34($s3)
    nop
    andi $s0, $s2, 0x3FF
    jal rsin
     addu $a0, $s0, $zero
    ori $s1, $zero, 0x64
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $v0
    jal rcos
     sra $s0, $v0, 12
    mult $v0, $s1
    andi $s2, $s2, 0xC00
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x400
    beq $s2, $v0, .L800B09F0
     slti $v0, $s2, 0x401
    beq $v0, $zero, .L800B09C4
     nop
    beq $s2, $zero, .L800B09E0
     subu $v0, $zero, $s0
    j .L800B0A44
     nop
.L800B09C4:
    ori $v0, $zero, 0x800
    beq $s2, $v0, .L800B0A10
     ori $v0, $zero, 0xC00
    beq $s2, $v0, .L800B0A2C
     nop
    j .L800B0A44
     nop
.L800B09E0:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    j .L800B0A4C
     nop
.L800B09F0:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    subu $v0, $zero, $s0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B0A54
     nop
.L800B0A10:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $s0, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B0A54
     nop
.L800B0A2C:
    lui $at, %hi(fort_step_x)
    sw $v1, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $s0, %lo(fort_step_y)($at)
    j .L800B0A54
     nop
.L800B0A44:
    lui $at, %hi(fort_step_x)
    sw $s0, %lo(fort_step_x)($at)
.L800B0A4C:
    lui $at, %hi(fort_step_y)
    sw $v1, %lo(fort_step_y)($at)
.L800B0A54:
    lhu $v0, 0x48($s3)
    lui $v1, %hi(fort_step_x)
    lhu $v1, %lo(fort_step_x)($v1)
    lh $a1, 0x48($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x26($s3)
    lhu $v0, 0x4A($s3)
    lhu $a0, 0x26($s3)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    subu $a0, $a0, $a1
    lh $a1, 0x4A($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x28($s3)
    lhu $v1, 0x28($s3)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $a0, %lo(fort_walk_left_x)($at)
    bgez $a0, .L800B0AD8
     subu $v1, $v1, $a1
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $a0
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800B0AD8:
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800B0AFC
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800B0AFC:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800B0B94
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800B0B38
     nop
    j .L800B0B64
     ori $v0, $zero, 0x1
.L800B0B38:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800B0B48
     nop
    break 7
.L800B0B48:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800B0B60
     lui $at, 0x8000
    bne $v0, $at, .L800B0B60
     nop
    break 6
.L800B0B60:
    mflo $v0
.L800B0B64:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800B0C04
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B0C04
     nop
.L800B0B94:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800B0BB0
     nop
    j .L800B0BDC
     ori $v0, $zero, 0x1
.L800B0BB0:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B0BC0
     nop
    break 7
.L800B0BC0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B0BD8
     lui $at, 0x8000
    bne $v0, $at, .L800B0BD8
     nop
    break 6
.L800B0BD8:
    mflo $v0
.L800B0BDC:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800B0C04
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B0C04:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800B0C30
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B0C30:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800B0C5C
     nop
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800B0C5C:
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    lbu $a0, 0x2B($s3)
    sh $v0, 0x58($s3)
    slti $v0, $a0, 0x4
    beq $v0, $zero, .L800B0D18
     sh $v1, 0x5A($s3)
    slti $v0, $a0, 0x2
    bne $v0, $zero, .L800B0D1C
     sll $v0, $s5, 16
    lh $v1, 0x58($s3)
    ori $v0, $zero, 0x100
    bne $v1, $v0, .L800B0CAC
     nop
    lhu $v0, 0x48($s3)
    lhu $v1, 0x26($s3)
    j .L800B0CBC
     subu $v0, $v0, $v1
.L800B0CAC:
    lhu $v0, 0x4A($s3)
    lhu $v1, 0x28($s3)
    nop
    subu $v0, $v0, $v1
.L800B0CBC:
    addu $a2, $v0, $zero
    sll $v0, $a2, 16
    bgez $v0, .L800B0CD4
     addu $a1, $zero, $zero
    subu $a2, $zero, $a2
    sll $v0, $a2, 16
.L800B0CD4:
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    blez $v1, .L800B0D08
     addu $a0, $zero, $zero
.L800B0CEC:
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800B0CEC
     addiu $a1, $a1, 0x14
.L800B0D08:
    sll $v0, $a2, 16
    sra $v0, $v0, 15
    subu $v0, $v0, $a1
    sh $v0, 0xE($s3)
.L800B0D18:
    sll $v0, $s5, 16
.L800B0D1C:
    j .L800B0D28
     sra $v0, $v0, 16
.L800B0D24:
    addiu $v0, $zero, -0x1
.L800B0D28:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine condor 800B0D50 PlaceFortMarkers
# WHAT IT DOES: Puts the markers of direction and range at the chosen unit.
# HOW: The first marker stands over the unit and points where it goes. While a unit is aimed, a second one shows its
#      line of fire, or a third one lies where the shots that fly in an arc come down. The size of these two depends on
#      the kind of the unit. Without a chosen unit all markers go off the map.
# Entry: nothing. Exit: nothing.
.section .text.PlaceFortMarkers, "ax", @progbits
.globl PlaceFortMarkers
PlaceFortMarkers:
    addiu $sp, $sp, -0x30
    lui $v1, %hi(chosen_fort_unit)
    lh $v1, %lo(chosen_fort_unit)($v1)
    addiu $v0, $zero, -0x1
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v1, $v0, .L800B1178
     sw $s0, 0x10($sp)
    lui $s3, %hi(D_800C0918)
    addiu $s3, $s3, %lo(D_800C0918)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v1, $s3, -0x2058
    addu $s4, $v0, $v1
    lhu $v0, 0x48($s4)
    nop
    lui $at, %hi(D_800C0960)
    sh $v0, %lo(D_800C0960)($at)
    lhu $v0, 0x4A($s4)
    nop
    lui $at, %hi(D_800C0962)
    sh $v0, %lo(D_800C0962)($at)
    lhu $v1, 0x4C($s4)
    nop
    lui $at, %hi(D_800C0964)
    sh $v1, %lo(D_800C0964)($at)
    lhu $v0, 0x50($s4)
    nop
    lui $at, %hi(D_800C0968)
    sh $v0, %lo(D_800C0968)($at)
    lhu $a0, 0x52($s4)
    nop
    lui $at, %hi(D_800C096A)
    sh $a0, %lo(D_800C096A)($at)
    lhu $v0, 0x54($s4)
    addiu $v1, $v1, -0xA
    lui $at, %hi(D_800C096C)
    sh $v0, %lo(D_800C096C)($at)
    lhu $s5, 0x34($s4)
    addiu $v0, $v0, -0xA
    lui $at, %hi(D_800C0964)
    sh $v1, %lo(D_800C0964)($at)
    lui $at, %hi(D_800C096C)
    sh $v0, %lo(D_800C096C)($at)
    lui $at, %hi(D_800C094C)
    sh $s5, %lo(D_800C094C)($at)
    lhu $v0, 0x6($s4)
    nop
    lui $at, %hi(fort_marker_heights)
    addiu $at, $at, %lo(fort_marker_heights)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $v0, %hi(fort_state)
    lw $v0, %lo(fort_state)($v0)
    lui $at, %hi(D_800C0978)
    sh $zero, %lo(D_800C0978)($at)
    lui $at, %hi(D_800C097A)
    sh $zero, %lo(D_800C097A)($at)
    lui $at, %hi(D_800C097C)
    sh $s5, %lo(D_800C097C)($at)
    lui $at, %hi(D_800C094E)
    sh $zero, %lo(D_800C094E)($at)
    subu $a0, $a0, $v1
    lui $at, %hi(D_800C096A)
    sh $a0, %lo(D_800C096A)($at)
    bne $v0, $zero, .L800B11F4
     andi $s0, $s5, 0x3FF
    jal rsin
     addu $a0, $s0, $zero
    ori $s1, $zero, 0x64
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $v0
    jal rcos
     sra $s2, $v0, 12
    mult $v0, $s1
    andi $s0, $s5, 0xC00
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x400
    beq $s0, $v0, .L800B0EF0
     slti $v0, $s0, 0x401
    beq $v0, $zero, .L800B0EC4
     nop
    beq $s0, $zero, .L800B0EE0
     subu $v0, $zero, $s2
    j .L800B0F44
     nop
.L800B0EC4:
    ori $v0, $zero, 0x800
    beq $s0, $v0, .L800B0F10
     ori $v0, $zero, 0xC00
    beq $s0, $v0, .L800B0F2C
     nop
    j .L800B0F44
     nop
.L800B0EE0:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    j .L800B0F4C
     nop
.L800B0EF0:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    subu $v0, $zero, $s2
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B0F54
     nop
.L800B0F10:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $s2, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B0F54
     nop
.L800B0F2C:
    lui $at, %hi(fort_step_x)
    sw $v1, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $s2, %lo(fort_step_y)($at)
    j .L800B0F54
     nop
.L800B0F44:
    lui $at, %hi(fort_step_x)
    sw $s2, %lo(fort_step_x)($at)
.L800B0F4C:
    lui $at, %hi(fort_step_y)
    sw $v1, %lo(fort_step_y)($at)
.L800B0F54:
    lhu $v0, 0x48($s3)
    lui $v1, %hi(fort_step_x)
    lhu $v1, %lo(fort_step_x)($v1)
    lh $a1, 0x48($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x26($s3)
    lhu $v0, 0x4A($s3)
    lhu $a0, 0x26($s3)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    subu $a0, $a0, $a1
    lh $a1, 0x4A($s3)
    addu $v0, $v0, $v1
    sh $v0, 0x28($s3)
    lhu $v1, 0x28($s3)
    lui $at, %hi(fort_walk_rest_y)
    sw $zero, %lo(fort_walk_rest_y)($at)
    lui $at, %hi(fort_walk_rest_x)
    sw $zero, %lo(fort_walk_rest_x)($at)
    lui $at, %hi(fort_walk_goes_up)
    sw $zero, %lo(fort_walk_goes_up)($at)
    lui $at, %hi(fort_walk_goes_left)
    sw $zero, %lo(fort_walk_goes_left)($at)
    lui $at, %hi(fort_walk_left_x)
    sw $a0, %lo(fort_walk_left_x)($at)
    bgez $a0, .L800B0FD8
     subu $v1, $v1, $a1
    ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_left)
    sw $v0, %lo(fort_walk_goes_left)($at)
    subu $v0, $zero, $a0
    lui $at, %hi(fort_walk_left_x)
    sw $v0, %lo(fort_walk_left_x)($at)
.L800B0FD8:
    lui $at, %hi(fort_walk_left_y)
    sw $v1, %lo(fort_walk_left_y)($at)
    bgez $v1, .L800B0FFC
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_walk_goes_up)
    sw $v0, %lo(fort_walk_goes_up)($at)
    subu $v0, $zero, $v1
    lui $at, %hi(fort_walk_left_y)
    sw $v0, %lo(fort_walk_left_y)($at)
.L800B0FFC:
    lui $a0, %hi(fort_walk_left_x)
    lw $a0, %lo(fort_walk_left_x)($a0)
    lui $v1, %hi(fort_walk_left_y)
    lw $v1, %lo(fort_walk_left_y)($v1)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800B1094
     ori $v0, $zero, 0x100
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    sll $v0, $v1, 8
    bne $v0, $zero, .L800B1038
     nop
    j .L800B1064
     ori $v0, $zero, 0x1
.L800B1038:
    div $zero, $v0, $a0
    bne $a0, $zero, .L800B1048
     nop
    break 7
.L800B1048:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800B1060
     lui $at, 0x8000
    bne $v0, $at, .L800B1060
     nop
    break 6
.L800B1060:
    mflo $v0
.L800B1064:
    nop
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    bne $v0, $zero, .L800B1104
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B1104
     nop
.L800B1094:
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    sll $v0, $a0, 8
    bne $v0, $zero, .L800B10B0
     nop
    j .L800B10DC
     ori $v0, $zero, 0x1
.L800B10B0:
    div $zero, $v0, $v1
    bne $v1, $zero, .L800B10C0
     nop
    break 7
.L800B10C0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800B10D8
     lui $at, 0x8000
    bne $v0, $at, .L800B10D8
     nop
    break 6
.L800B10D8:
    mflo $v0
.L800B10DC:
    nop
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    bne $v0, $zero, .L800B1104
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B1104:
    lui $v0, %hi(fort_walk_goes_left)
    lw $v0, %lo(fort_walk_goes_left)($v0)
    nop
    beq $v0, $zero, .L800B1130
     nop
    lui $v0, %hi(fort_step_x)
    lw $v0, %lo(fort_step_x)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
.L800B1130:
    lui $v0, %hi(fort_walk_goes_up)
    lw $v0, %lo(fort_walk_goes_up)($v0)
    nop
    beq $v0, $zero, .L800B115C
     nop
    lui $v0, %hi(fort_step_y)
    lw $v0, %lo(fort_step_y)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
.L800B115C:
    lui $v0, %hi(fort_step_x)
    lhu $v0, %lo(fort_step_x)($v0)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    sh $v0, 0x58($s3)
    j .L800B11F4
     sh $v1, 0x5A($s3)
.L800B1178:
    ori $v0, $zero, 0x400
    lui $at, %hi(D_800C0968)
    sh $v0, %lo(D_800C0968)($at)
    lui $at, %hi(D_800C0960)
    sh $v0, %lo(D_800C0960)($at)
    lui $at, %hi(D_800C0978)
    sh $zero, %lo(D_800C0978)($at)
    lui $at, %hi(D_800C097A)
    sh $zero, %lo(D_800C097A)($at)
    lui $at, %hi(D_800C097C)
    sh $zero, %lo(D_800C097C)($at)
    lui $at, %hi(D_800C08F0)
    sh $v0, %lo(D_800C08F0)($at)
    lui $at, %hi(D_800C08E8)
    sh $v0, %lo(D_800C08E8)($at)
    lui $at, %hi(D_800C0900)
    sh $zero, %lo(D_800C0900)($at)
    lui $at, %hi(D_800C0902)
    sh $zero, %lo(D_800C0902)($at)
    lui $at, %hi(D_800C0904)
    sh $zero, %lo(D_800C0904)($at)
    lui $at, %hi(D_800C0878)
    sh $v0, %lo(D_800C0878)($at)
    lui $at, %hi(D_800C0870)
    sh $v0, %lo(D_800C0870)($at)
    lui $at, %hi(D_800C0888)
    sh $zero, %lo(D_800C0888)($at)
    lui $at, %hi(D_800C088A)
    sh $zero, %lo(D_800C088A)($at)
    lui $at, %hi(D_800C088C)
    sh $zero, %lo(D_800C088C)($at)
.L800B11F4:
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0x8
    beq $v1, $v0, .L800B1210
     ori $v0, $zero, 0x10
    bne $v1, $v0, .L800B15F8
     nop
.L800B1210:
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    lui $a0, %hi(fort_units)
    addiu $a0, $a0, %lo(fort_units)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $s4, $v1, $a0
    lhu $v1, 0x6($s4)
    ori $v0, $zero, 0x6
    beq $v1, $v0, .L800B12B8
     slti $v0, $v1, 0x7
    beq $v0, $zero, .L800B1350
     ori $v0, $zero, 0x5
    bne $v1, $v0, .L800B1350
     addiu $s3, $a0, 0x1FE0
    addu $a0, $s3, $zero
    lui $at, %hi(D_800C08CB)
    sb $zero, %lo(D_800C08CB)($at)
    jal SetFortShadedModel
     ori $a1, $zero, 0x1
    lui $v0, %hi(fort_model_divisor)
    lhu $v0, %lo(fort_model_divisor)($v0)
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800B1288
     nop
    break 7
.L800B1288:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B12A0
     lui $at, 0x8000
    bne $v1, $at, .L800B12A0
     nop
    break 6
.L800B12A0:
    mflo $v1
    nop
    lui $at, %hi(D_800C0910)
    sw $v1, %lo(D_800C0910)($at)
    j .L800B1370
     nop
.L800B12B8:
    addiu $s3, $a0, 0x1FE0
    addu $a0, $s3, $zero
    lui $at, %hi(D_800C08CB)
    sb $zero, %lo(D_800C08CB)($at)
    jal SetFortShadedModel
     ori $a1, $zero, 0x1
    lui $v0, %hi(fort_model_divisor)
    lhu $v0, %lo(fort_model_divisor)($v0)
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800B12F4
     nop
    break 7
.L800B12F4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B130C
     lui $at, 0x8000
    bne $v1, $at, .L800B130C
     nop
    break 6
.L800B130C:
    mflo $v1
    lui $a0, 0x1B4E
    ori $a0, $a0, 0x81B5
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    mult $v0, $a0
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 3
    subu $v1, $v1, $v0
    lui $at, %hi(D_800C0910)
    sw $v1, %lo(D_800C0910)($at)
    j .L800B1370
     nop
.L800B1350:
    lui $s3, %hi(D_800C0828)
    addiu $s3, $s3, %lo(D_800C0828)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800C0853)
    sb $v0, %lo(D_800C0853)($at)
    addu $a0, $s3, $zero
    jal SetFortShadedModel
     ori $a1, $zero, 0x2
.L800B1370:
    lhu $v0, 0x48($s4)
    nop
    sh $v0, 0x48($s3)
    lhu $v0, 0x4A($s4)
    nop
    sh $v0, 0x4A($s3)
    lhu $v0, 0x4C($s4)
    nop
    sh $v0, 0x4C($s3)
    lhu $v0, 0x50($s4)
    nop
    sh $v0, 0x50($s3)
    lhu $v0, 0x52($s4)
    nop
    sh $v0, 0x52($s3)
    lhu $v0, 0x54($s4)
    nop
    sh $v0, 0x54($s3)
    lhu $v0, 0x4C($s3)
    lhu $a0, 0x34($s4)
    lhu $v1, 0x54($s3)
    sh $zero, 0x62($s3)
    sh $zero, 0x64($s3)
    sh $zero, 0x36($s3)
    addiu $v0, $v0, -0xA
    sh $v0, 0x4C($s3)
    ori $v0, $zero, 0x400
    addiu $v1, $v1, -0xA
    sh $v1, 0x54($s3)
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s3, $v1
    sh $v0, 0x60($s3)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    ori $v1, $zero, 0x44
    bne $v0, $v1, .L800B142C
     sh $a0, 0x34($s3)
    lhu $v0, 0x34($s4)
    j .L800B15F8
     sh $v0, 0x62($s3)
.L800B142C:
    lhu $s2, 0x36($s4)
    lui $s0, %hi(fort_aim_range)
    lhu $s0, %lo(fort_aim_range)($s0)
    andi $s1, $s2, 0x3FF
    jal rsin
     addu $a0, $s1, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    mflo $v0
    jal rcos
     sra $s1, $v0, 12
    mult $v0, $s0
    andi $s2, $s2, 0xC00
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x400
    beq $s2, $v0, .L800B14C0
     slti $v0, $s2, 0x401
    beq $v0, $zero, .L800B1494
     nop
    beq $s2, $zero, .L800B14B0
     subu $v0, $zero, $s1
    j .L800B1514
     nop
.L800B1494:
    ori $v0, $zero, 0x800
    beq $s2, $v0, .L800B14E0
     ori $v0, $zero, 0xC00
    beq $s2, $v0, .L800B14FC
     nop
    j .L800B1514
     nop
.L800B14B0:
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    j .L800B151C
     nop
.L800B14C0:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $v0, %lo(fort_step_x)($at)
    subu $v0, $zero, $s1
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B1524
     nop
.L800B14E0:
    subu $v0, $zero, $v1
    lui $at, %hi(fort_step_x)
    sw $s1, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $v0, %lo(fort_step_y)($at)
    j .L800B1524
     nop
.L800B14FC:
    lui $at, %hi(fort_step_x)
    sw $v1, %lo(fort_step_x)($at)
    lui $at, %hi(fort_step_y)
    sw $s1, %lo(fort_step_y)($at)
    j .L800B1524
     nop
.L800B1514:
    lui $at, %hi(fort_step_x)
    sw $s1, %lo(fort_step_x)($at)
.L800B151C:
    lui $at, %hi(fort_step_y)
    sw $v1, %lo(fort_step_y)($at)
.L800B1524:
    lhu $v0, 0x50($s4)
    lui $v1, %hi(fort_step_x)
    lhu $v1, %lo(fort_step_x)($v1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x50($s3)
    lhu $v0, 0x52($s4)
    lui $v1, %hi(fort_step_y)
    lhu $v1, %lo(fort_step_y)($v1)
    nop
    addu $v0, $v0, $v1
    addiu $v0, $v0, -0x28
    sh $v0, 0x52($s3)
    lhu $v1, 0x6($s4)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L800B15B0
     nop
    lui $v0, %hi(fort_model_divisor)
    lhu $v0, %lo(fort_model_divisor)($v0)
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800B158C
     nop
    break 7
.L800B158C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B15A4
     lui $at, 0x8000
    bne $v1, $at, .L800B15A4
     nop
    break 6
.L800B15A4:
    mflo $v1
    j .L800B15F0
     sll $v1, $v1, 1
.L800B15B0:
    lui $v0, %hi(fort_model_divisor)
    lhu $v0, %lo(fort_model_divisor)($v0)
    lui $v1, %hi(fort_camera_distance)
    lw $v1, %lo(fort_camera_distance)($v1)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800B15D4
     nop
    break 7
.L800B15D4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800B15EC
     lui $at, 0x8000
    bne $v1, $at, .L800B15EC
     nop
    break 6
.L800B15EC:
    mflo $v1
.L800B15F0:
    nop
    sw $v1, 0x68($s3)
.L800B15F8:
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

# @routine condor 800B1620 CreateFortMarkers
# WHAT IT DOES: Makes the three markers of direction and range.
# HOW: They are units of kinds 26 and 27 in the last slots. All of them start off the map.
# Entry: nothing. Exit: nothing.
.section .text.CreateFortMarkers, "ax", @progbits
.globl CreateFortMarkers
CreateFortMarkers:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    lui $s0, %hi(D_800C0918)
    addiu $s0, $s0, %lo(D_800C0918)
    addu $a0, $s0, $zero
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    ori $a2, $zero, 0x45
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sb $zero, 0x3($v1)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    addiu $a3, $sp, 0x10
    sh $zero, 0x4($v1)
    sb $zero, 0x2($v0)
    sb $zero, 0x1($v0)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    ori $v0, $zero, 0x1A
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    sb $v0, 0x0($v1)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    jal CreateFortUnit
     addiu $s0, $s0, -0x78
    addu $a0, $s0, $zero
    ori $a2, $zero, 0x44
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    ori $s1, $zero, 0x1B
    sb $s1, 0x0($v0)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    jal CreateFortUnit
     addiu $a3, $sp, 0x10
    addu $a0, $s0, $zero
    lui $at, %hi(D_800C08CB)
    sb $zero, %lo(D_800C08CB)($at)
    jal SetFortShadedModel
     ori $a1, $zero, 0x1
    addiu $s0, $s0, -0x78
    addu $a0, $s0, $zero
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    ori $a2, $zero, 0x43
    sb $s1, 0x0($v0)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    jal CreateFortUnit
     addiu $a3, $sp, 0x10
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800C0853)
    sb $v0, %lo(D_800C0853)($at)
    jal SetFortShadedModel
     ori $a1, $zero, 0x2
    ori $v0, $zero, 0x400
    lui $at, %hi(D_800C0968)
    sh $v0, %lo(D_800C0968)($at)
    lui $at, %hi(D_800C0960)
    sh $v0, %lo(D_800C0960)($at)
    lui $at, %hi(D_800C0978)
    sh $zero, %lo(D_800C0978)($at)
    lui $at, %hi(D_800C097A)
    sh $zero, %lo(D_800C097A)($at)
    lui $at, %hi(D_800C097C)
    sh $zero, %lo(D_800C097C)($at)
    lui $at, %hi(D_800C08F0)
    sh $v0, %lo(D_800C08F0)($at)
    lui $at, %hi(D_800C08E8)
    sh $v0, %lo(D_800C08E8)($at)
    lui $at, %hi(D_800C0900)
    sh $zero, %lo(D_800C0900)($at)
    lui $at, %hi(D_800C0902)
    sh $zero, %lo(D_800C0902)($at)
    lui $at, %hi(D_800C0904)
    sh $zero, %lo(D_800C0904)($at)
    lui $at, %hi(D_800C0878)
    sh $v0, %lo(D_800C0878)($at)
    lui $at, %hi(D_800C0870)
    sh $v0, %lo(D_800C0870)($at)
    lui $at, %hi(D_800C0888)
    sh $zero, %lo(D_800C0888)($at)
    lui $at, %hi(D_800C088A)
    sh $zero, %lo(D_800C088A)($at)
    lui $at, %hi(D_800C088C)
    sh $zero, %lo(D_800C088C)($at)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine condor 800B17A0 CreateFortEffect
# WHAT IT DOES: Puts the picture of a blow at the place of a unit.
# HOW: Takes a free slot behind the units and gives what is made there the place and the turn of the unit.
# Entry: the unit and the kind of the picture. Exit: its slot, -1 when none is free.
.section .text.CreateFortEffect, "ax", @progbits
.globl CreateFortEffect
CreateFortEffect:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(D_800BFB80)
    addiu $a0, $a0, %lo(D_800BFB80)
    ori $v1, $zero, 0x28
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
.L800B17C4:
    lhu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800B17E8
     addu $s2, $v1, $zero
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x45
    bne $v0, $zero, .L800B17C4
     addiu $a0, $a0, 0x78
    ori $s2, $zero, 0xFFFF
.L800B17E8:
    andi $a2, $s2, 0xFFFF
    ori $v0, $zero, 0xFFFF
    bne $a2, $v0, .L800B1800
     sll $s0, $a2, 4
    j .L800B18C4
     addiu $v0, $zero, -0x1
.L800B1800:
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $a1, 0x0($v0)
    lui $v0, %hi(new_fort_unit)
    lw $v0, %lo(new_fort_unit)($v0)
    nop
    sb $zero, 0x3($v0)
    lui $v1, %hi(new_fort_unit)
    lw $v1, %lo(new_fort_unit)($v1)
    sh $zero, 0x4($v0)
    sb $zero, 0x2($v1)
    sb $zero, 0x1($v1)
    lui $a1, %hi(new_fort_unit)
    lw $a1, %lo(new_fort_unit)($a1)
    subu $s0, $s0, $a2
    lbu $v0, 0x1($a1)
    sll $s0, $s0, 3
    sh $v0, 0x10($sp)
    lbu $v0, 0x2($a1)
    addiu $a3, $sp, 0x10
    sh $v0, 0x12($sp)
    lui $v0, %hi(fort_units)
    addiu $v0, $v0, %lo(fort_units)
    addu $s0, $s0, $v0
    jal CreateFortUnit
     addu $a0, $s0, $zero
    lhu $v0, 0x48($s1)
    nop
    sh $v0, 0x48($s0)
    lhu $v0, 0x4A($s1)
    nop
    sh $v0, 0x4A($s0)
    lhu $v0, 0x4C($s1)
    nop
    sh $v0, 0x4C($s0)
    lhu $v0, 0x50($s1)
    nop
    sh $v0, 0x50($s0)
    lhu $v0, 0x52($s1)
    nop
    sh $v0, 0x52($s0)
    lhu $v0, 0x54($s1)
    nop
    sh $v0, 0x54($s0)
    sll $v0, $s2, 16
    lhu $v1, 0x34($s1)
    sra $v0, $v0, 16
    sh $v1, 0x34($s0)
.L800B18C4:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
