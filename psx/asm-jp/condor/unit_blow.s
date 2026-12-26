# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine condor 800A6808 PlayFortHitSound
# WHAT IT DOES: Plays the sound of a unit's blow.
# HOW: Ends the sound of channel 3 and starts the one of the unit's kind, from the side where the unit stands.
# Entry: the unit. Exit: nothing.
.section .text.PlayFortHitSound, "ax", @progbits
.globl PlayFortHitSound
PlayFortHitSound:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x6($a0)
    nop
    addiu $v1, $v0, -0x4
    sltiu $v0, $v1, 0x10
    beq $v0, $zero, .L800A691C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0058)
    addiu $at, $at, %lo(D_800A0058)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A684C:
    ori $s1, $zero, 0x2A
    lhu $s0, 0x48($a0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800A694C
     ori $v0, $zero, 0xE3
.L800A6880:
    ori $s1, $zero, 0x2A
    lhu $s0, 0x48($a0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800A694C
     ori $v0, $zero, 0xE4
.L800A68B4:
    ori $s1, $zero, 0x2A
    lhu $s0, 0x48($a0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800A694C
     ori $v0, $zero, 0xE1
.L800A68E8:
    ori $s1, $zero, 0x2A
    lhu $s0, 0x48($a0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800A694C
     ori $v0, $zero, 0xE8
.L800A691C:
    ori $s1, $zero, 0x2A
    lhu $s0, 0x48($a0)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0xE2
.L800A694C:
    lui $at, %hi(sound_command)
    sh $s1, %lo(sound_command)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    andi $s0, $s0, 0x1FF
    srl $s0, $s0, 2
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table condor 800A0058 D_800A0058
.section .rodata.D_800A0058, "a", @progbits
.globl D_800A0058
D_800A0058:
    .word .L800A6880
    .word .L800A691C
    .word .L800A691C
    .word .L800A691C
    .word .L800A691C
    .word .L800A691C
    .word .L800A691C
    .word .L800A691C
    .word .L800A68B4
    .word .L800A68B4
    .word .L800A691C
    .word .L800A691C
    .word .L800A691C
    .word .L800A68E8
    .word .L800A68B4
    .word .L800A684C

# @routine condor 800A698C RunFortHit
# WHAT IT DOES: Does one step of the blow of a unit against another.
# HOW: Step 1 starts the attacker's animation, its sound and the picture of the blow. Step 2 waits for the animation.
#      Step 3 shows the number of damage and lets the target flinch, step 4 waits for that. Step 5 takes the damage from
#      the health. An enemy that falls is told in a notice; a unit that falls starts to fade and is no longer counted.
# Entry: the slots of the attacker and the target. Exit: 0 while it goes on, 1 when it is done, 2 when the target falls.
.section .text.RunFortHit, "ax", @progbits
.globl RunFortHit
RunFortHit:
    addiu $sp, $sp, -0x38
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sll $v0, $s3, 4
    subu $v0, $v0, $s3
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    sw $s1, 0x24($sp)
    addu $s1, $v0, $v1
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    sw $ra, 0x30($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    lbu $s0, 0x2D($s1)
    addu $s2, $v0, $v1
    addiu $v1, $s0, -0x1
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L800A7078
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0098)
    addiu $at, $at, %lo(D_800A0098)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A6A00:
    addu $a0, $s1, $zero
    lbu $v0, 0x4($s1)
    ori $s0, $zero, 0x2
    sb $s0, 0x2A($s1)
    ori $v0, $v0, 0x2
    jal StartFortAnimation
     sb $v0, 0x4($s1)
    addu $a0, $s1, $zero
    jal PlayFortHitSound
     sb $s0, 0x2D($s1)
    addu $a0, $s1, $zero
    lh $a1, 0x6($s1)
    ori $v0, $zero, 0xFF
    jal CreateFortEffect
     sw $v0, 0x44($s1)
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L800A7078
     sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    addu $s0, $v0, $v1
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x7
    sw $a1, 0x44($s1)
    sb $v0, 0x2A($s0)
    ori $v0, $zero, 0x1
    sh $v0, 0x1A($s0)
    sh $v0, 0x18($s0)
    jal StartFortAnimation
     sb $s3, 0x43($s0)
    sll $v0, $v0, 16
    bne $v0, $zero, .L800A707C
     addu $v0, $zero, $zero
    j .L800A707C
     sh $zero, 0x0($s0)
.L800A6A9C:
    lbu $v0, 0x2C($s1)
    ori $a0, $zero, 0xFF
    bne $v0, $a0, .L800A6B28
     ori $v0, $zero, 0x5
    addu $a0, $s1, $zero
    jal StartFortAnimation
     sb $zero, 0x2A($s1)
    ori $v0, $zero, 0x3
    sb $v0, 0x2D($s1)
    lhu $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L800A6AE0
     ori $v0, $zero, 0x5
    lbu $v0, 0x5($s2)
    nop
    beq $v0, $zero, .L800A6AE4
     ori $v0, $zero, 0x5
.L800A6AE0:
    sb $v0, 0x2D($s1)
.L800A6AE4:
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800A707C
     addu $v0, $zero, $zero
    lw $v1, 0x44($s1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A7078
     sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    j .L800A707C
     addu $v0, $zero, $zero
.L800A6B28:
    lui $v1, %hi(fort_state)
    lw $v1, %lo(fort_state)($v1)
    nop
    bne $v1, $v0, .L800A7078
     nop
    lw $v1, 0x44($s1)
    nop
    beq $v1, $a0, .L800A7078
     sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    addu $a0, $v0, $v1
    lhu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800A707C
     addu $v0, $zero, $zero
    jal AnimateFortUnit
     nop
    j .L800A707C
     addu $v0, $zero, $zero
.L800A6B80:
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800A6B88:
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800A6BB8
     addu $a1, $a0, $zero
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x10
    bne $v0, $zero, .L800A6B88
     addiu $v1, $v1, 0x8
    ori $a1, $zero, 0xFF
.L800A6BB8:
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A6CAC
     sll $v1, $v1, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(damage_numbers)
    addiu $at, $at, %lo(damage_numbers)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $v0, 0x8018
    lui $v1, %hi(fort_damage_table_place)
    lhu $v1, %lo(fort_damage_table_place)($v1)
    lbu $a0, 0x43($s1)
    addu $v1, $v1, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lbu $a0, 0x43($s2)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    lbu $v1, 0x0($v1)
    nop
    beq $v1, $zero, .L800A6C44
     nop
    lbu $v0, 0x12($s1)
    nop
    mult $v0, $v1
    mflo $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    mfhi $v0
    j .L800A6C48
     srl $v0, $v0, 5
.L800A6C44:
    addu $v0, $zero, $zero
.L800A6C48:
    andi $v0, $v0, 0xFF
    sll $a0, $a1, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 3
    lui $at, %hi(D_8012C5FE)
    addiu $at, $at, %lo(D_8012C5FE)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x48($s2)
    lui $at, %hi(D_8012C5FE)
    addiu $at, $at, %lo(D_8012C5FE)
    addu $at, $at, $v1
    lh $a1, 0x0($at)
    lui $at, %hi(D_8012C600)
    addiu $at, $at, %lo(D_8012C600)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x4A($s2)
    nop
    lui $at, %hi(D_8012C602)
    addiu $at, $at, %lo(D_8012C602)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetDamageNumber
     nop
.L800A6CAC:
    lbu $v0, 0x4($s2)
    lbu $v1, 0x2A($s2)
    ori $v0, $v0, 0x2
    addiu $v1, $v1, -0x2
    sltiu $v1, $v1, 0x2
    bne $v1, $zero, .L800A6D28
     sb $v0, 0x4($s2)
    addu $a0, $s2, $zero
    ori $v0, $zero, 0x3
    jal StartFortAnimation
     sb $v0, 0x2A($a0)
    ori $v0, $zero, 0x4
    j .L800A7078
     sb $v0, 0x2D($s1)
.L800A6CE4:
    lbu $v1, 0x2C($s2)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A6D04
     ori $v0, $zero, 0x3
    lbu $v1, 0x2A($s2)
    nop
    beq $v1, $v0, .L800A707C
     addu $v0, $zero, $zero
.L800A6D04:
    lbu $v0, 0x2A($s2)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A6D2C
     ori $v0, $zero, 0x5
    sb $zero, 0x2A($s2)
    jal StartFortAnimation
     addu $a0, $s2, $zero
.L800A6D28:
    ori $v0, $zero, 0x5
.L800A6D2C:
    j .L800A7078
     sb $v0, 0x2D($s1)
.L800A6D34:
    addu $a0, $s1, $zero
    ori $v0, $zero, 0x78
    sb $zero, 0x2D($s1)
    sb $v0, 0x2E($s1)
    jal StartFortAnimation
     sb $zero, 0x2A($s1)
    lui $v0, 0x8018
    lui $v1, %hi(fort_damage_table_place)
    lhu $v1, %lo(fort_damage_table_place)($v1)
    lbu $a0, 0x43($s1)
    addu $v1, $v1, $v0
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lbu $a0, 0x43($s2)
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    lbu $v1, 0x0($v1)
    lbu $s0, 0x10($s2)
    beq $v1, $zero, .L800A6DB0
     nop
    lbu $v0, 0x12($s1)
    nop
    mult $v0, $v1
    mflo $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    mfhi $v0
    j .L800A6DB4
     srl $v0, $v0, 5
.L800A6DB0:
    addu $v0, $zero, $zero
.L800A6DB4:
    andi $v0, $v0, 0xFF
    subu $v0, $s0, $v0
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    bgez $v0, .L800A6DD0
     addiu $s3, $zero, -0x1
    addu $s0, $zero, $zero
.L800A6DD0:
    sb $s0, 0x10($s2)
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    nop
    beq $v0, $s3, .L800A6DF0
     nop
    jal UpdateFortUnitHealth
     nop
.L800A6DF0:
    lhu $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L800A707C
     ori $v0, $zero, 0x2
    lbu $v0, 0x5($s2)
    nop
    bne $v0, $zero, .L800A707C
     ori $v0, $zero, 0x2
    sll $v0, $s0, 16
    bne $v0, $zero, .L800A704C
     nop
    lhu $v0, 0x6($s2)
    nop
    sltiu $v0, $v0, 0x10
    bne $v0, $zero, .L800A6F98
     nop
    lui $v0, %hi(chosen_fort_unit)
    lh $v0, %lo(chosen_fort_unit)($v0)
    nop
    bne $v0, $s3, .L800A6E8C
     nop
    lui $v1, %hi(fort_units)
    addiu $v1, $v1, %lo(fort_units)
    subu $v1, $s1, $v1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 8
    addu $v0, $v0, $v1
    sll $v1, $v0, 16
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sra $v0, $v0, 3
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    jal UpdateFortUnitHealth
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
.L800A6E8C:
    lui $v0, %hi(fort_units)
    addiu $v0, $v0, %lo(fort_units)
    subu $v0, $s1, $v0
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v0, $v1, 8
    addu $v1, $v1, $v0
    sll $v0, $v1, 16
    addu $v1, $v1, $v0
    subu $v1, $zero, $v1
    sra $v1, $v1, 3
    sll $a1, $v1, 16
    sra $a1, $a1, 16
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8C6)
    addiu $at, $at, %lo(D_800BE8C6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    ori $v0, $zero, 0xB
    lui $at, %hi(fort_notice)
    sh $v0, %lo(fort_notice)($at)
    ori $v0, $zero, 0xA
    lui $at, %hi(fort_state_time)
    sh $zero, %lo(fort_state_time)($at)
    lui $at, %hi(fort_notice_unit)
    sh $v1, %lo(fort_notice_unit)($at)
    lui $at, %hi(next_fort_message)
    sh $v0, %lo(next_fort_message)($at)
    jal SetFortUnitTitle
     ori $s0, $zero, 0x1
    ori $a0, $zero, 0x2
    addiu $v0, $zero, -0x8
    lui $at, %hi(fort_order_line)
    sh $zero, %lo(fort_order_line)($at)
    lui $at, %hi(fort_order_hand_x_copy)
    sh $v0, %lo(fort_order_hand_x_copy)($at)
    lui $at, %hi(fort_order_hand_x)
    sh $v0, %lo(fort_order_hand_x)($at)
    lui $at, %hi(fort_order_top_y)
    sh $s0, %lo(fort_order_top_y)($at)
    lui $at, %hi(fort_answer_y)
    sh $s0, %lo(fort_answer_y)($at)
    jal PlayFortSound
     ori $a1, $zero, 0x1
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x2
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x3
    addu $a0, $zero, $zero
    jal PlayFortSound
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x20
    lui $at, %hi(fort_paused)
    sh $s0, %lo(fort_paused)($at)
    lui $at, %hi(fort_state_time)
    sh $zero, %lo(fort_state_time)($at)
    lui $at, %hi(fort_message_y)
    sh $v0, %lo(fort_message_y)($at)
    jal StartFortDimming
     nop
    ori $v0, $zero, 0x11
    lui $at, %hi(fort_state)
    sw $v0, %lo(fort_state)($at)
.L800A6F98:
    lbu $v0, 0x41($s1)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(fort_units)
    addiu $v0, $v0, %lo(fort_units)
    addu $v1, $v1, $v0
    bne $s2, $v1, .L800A6FE0
     ori $v0, $zero, 0xFF
    lbu $v1, 0x4($s1)
    sb $v0, 0x41($s1)
    sh $zero, 0x28($s1)
    sh $zero, 0x26($s1)
    sh $zero, 0x5A($s1)
    sh $zero, 0x58($s1)
    andi $v1, $v1, 0xFC
    sb $v1, 0x4($s1)
.L800A6FE0:
    lbu $v0, 0x5($s2)
    nop
    bne $v0, $zero, .L800A707C
     ori $v0, $zero, 0x2
    lhu $v0, 0x6($s2)
    ori $v1, $zero, 0xFF
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800A7024
     sb $v1, 0x5($s2)
    lui $v0, %hi(fort_ally_count)
    lw $v0, %lo(fort_ally_count)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_ally_count)
    sw $v0, %lo(fort_ally_count)($at)
    j .L800A703C
     nop
.L800A7024:
    lui $v0, %hi(fort_enemy_count)
    lw $v0, %lo(fort_enemy_count)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(fort_enemy_count)
    sw $v0, %lo(fort_enemy_count)($at)
.L800A703C:
    jal UpdateFortUnitCounts
     nop
    j .L800A707C
     ori $v0, $zero, 0x2
.L800A704C:
    lbu $v0, 0x2A($s2)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800A707C
     ori $v0, $zero, 0x1
    sb $zero, 0x2A($s2)
    jal StartFortAnimation
     addu $a0, $s2, $zero
    j .L800A707C
     ori $v0, $zero, 0x1
.L800A7078:
    addu $v0, $zero, $zero
.L800A707C:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @table condor 800A0098 D_800A0098
.section .rodata.D_800A0098, "a", @progbits
.globl D_800A0098
D_800A0098:
    .word .L800A6A00
    .word .L800A6A9C
    .word .L800A6B80
    .word .L800A6CE4
    .word .L800A6D34

# @routine condor 800A709C EndFortFight
# WHAT IT DOES: Ends a fight that was shown to the player.
# HOW: The unit whose fight it was is the chosen one again and can get a new order, if it stands and can fight.
#      Otherwise the map only gets bright again.
# Entry: the slots of the attacker and the target. Exit: the battle runs again.
.section .text.EndFortFight, "ax", @progbits
.globl EndFortFight
EndFortFight:
    addiu $sp, $sp, -0x18
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    sw $ra, 0x10($sp)
    lui $at, %hi(fort_state)
    sw $zero, %lo(fort_state)($at)
    lui $at, %hi(fort_paused)
    sh $zero, %lo(fort_paused)($at)
    lui $at, %hi(D_800BE8ED)
    addiu $at, $at, %lo(D_800BE8ED)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    sll $v0, $a1, 4
    subu $v0, $v0, $a1
    sll $v0, $v0, 3
    lui $at, %hi(D_800BE8ED)
    addiu $at, $at, %lo(D_800BE8ED)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $v0, %hi(fort_skips_orders)
    lh $v0, %lo(fort_skips_orders)($v0)
    nop
    bne $v0, $zero, .L800A7190
     ori $v0, $zero, 0x1
    lui $a0, %hi(fort_fight_unit)
    lhu $a0, %lo(fort_fight_unit)($a0)
    nop
    sll $v1, $a0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    lui $at, %hi(fort_units)
    addiu $at, $at, %lo(fort_units)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(chosen_fort_unit)
    sh $a0, %lo(chosen_fort_unit)($at)
    beq $v0, $zero, .L800A71A8
     ori $v0, $zero, 0x1
    lui $at, %hi(D_800BE8C5)
    addiu $at, $at, %lo(D_800BE8C5)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800A71A8
     ori $v0, $zero, 0x1
    lui $at, %hi(fort_cursor_moved)
    sh $zero, %lo(fort_cursor_moved)($at)
    lui $a0, %hi(fort_units)
    addiu $a0, $a0, %lo(fort_units)
    jal CanFortUnitFight
     addu $a0, $v1, $a0
    sll $v0, $v0, 16
    beq $v0, $zero, .L800A71A8
     ori $v0, $zero, 0x1
    jal OpenFortOrders
     nop
    j .L800A71C0
     nop
.L800A7190:
    lui $at, %hi(fort_cursor_mode)
    sw $v0, %lo(fort_cursor_mode)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(chosen_fort_unit)
    sh $v0, %lo(chosen_fort_unit)($at)
    ori $v0, $zero, 0x1
.L800A71A8:
    lui $at, %hi(fort_fade)
    sh $v0, %lo(fort_fade)($at)
    lui $at, %hi(fort_fade_second_buffer)
    sh $v0, %lo(fort_fade_second_buffer)($at)
    lui $at, %hi(fort_fade_first_buffer)
    sh $v0, %lo(fort_fade_first_buffer)($at)
.L800A71C0:
    lui $at, %hi(fort_skips_orders)
    sh $zero, %lo(fort_skips_orders)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
