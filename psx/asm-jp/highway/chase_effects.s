# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine highway 800AFE98 ResetHighwayEffects
# WHAT IT DOES: empties the pool of effects.
# HOW: marks all 100 as free and chains each to the one after it.
# Entry: nothing. Exit: chase_effects, first_free_effect, next_free_effects.
.section .text.ResetHighwayEffects, "ax", @progbits
.globl ResetHighwayEffects
ResetHighwayEffects:
    addu $v1, $zero, $zero
    addiu $a1, $zero, -0x1
    addu $a0, $zero, $zero
.L800AFEA4:
    lui $at, %hi(D_80110E14)
    addiu $at, $at, %lo(D_80110E14)
    addu $at, $at, $a0
    sh $a1, 0x0($at)
    lui $at, %hi(D_80110E16)
    addiu $at, $at, %lo(D_80110E16)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L800AFEA4
     addiu $a0, $a0, 0xDC
    lui $at, %hi(first_free_effect)
    sh $zero, %lo(first_free_effect)($at)
    addu $v1, $zero, $zero
    lui $a0, %hi(next_free_effects)
    addiu $a0, $a0, %lo(next_free_effects)
.L800AFEE8:
    sll $v0, $v1, 1
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($v0)
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L800AFEE8
     nop
    jr $ra
     nop

# @routine highway 800AFF0C AddHighwayEffect
# WHAT IT DOES: takes a free effect and gives it what it is to be.
# HOW: copies the whole record and makes the object with its model. When the pool is full nothing is made, and the
#      number that comes back was never set.
# Entry: effect = what it is made from, parent = the effect its object hangs on, 0 for the root. Exit: its number.
.section .text.AddHighwayEffect, "ax", @progbits
.globl AddHighwayEffect
AddHighwayEffect:
    lui $v0, %hi(chase_effect_count)
    lh $v0, %lo(chase_effect_count)($v0)
    addiu $sp, $sp, -0x50
    sw $s0, 0x38($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x44($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x48($sp)
    sw $s2, 0x40($sp)
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x63
    beq $v0, $zero, .L800B00B4
     sw $s1, 0x3C($sp)
    addiu $v0, $v1, 0x1
    lui $at, %hi(chase_effect_count)
    sh $v0, %lo(chase_effect_count)($at)
    jal TakeHighwayEffectPlace
     nop
    addu $s2, $v0, $zero
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    lui $a0, %hi(chase_effects)
    addiu $a0, $a0, %lo(chase_effects)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a3, $v0, $a0
    addu $a2, $s0, $zero
    addiu $t0, $s0, 0xD0
.L800AFF88:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AFF88
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sll $v1, $s2, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $s1, $v0, 2
    lhu $a0, 0x2C($s0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80110E16)
    addiu $at, $at, %lo(D_80110E16)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    sll $v0, $s3, 16
    sra $v1, $v0, 16
    lui $at, %hi(D_80110E14)
    addiu $at, $at, %lo(D_80110E14)
    addu $at, $at, $s1
    sh $s2, 0x0($at)
    bne $v1, $zero, .L800B0030
     sll $v0, $v1, 3
    lui $v0, %hi(chase_root_object)
    addiu $v0, $v0, %lo(chase_root_object)
    j .L800B0058
     sw $v0, 0x10($sp)
.L800B0030:
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80110E10)
    addiu $at, $at, %lo(D_80110E10)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x10($sp)
.L800B0058:
    lw $v0, 0x0($s0)
    nop
    sw $v0, 0x14($sp)
    lw $v0, 0x4($s0)
    sll $a0, $a0, 16
    sw $v0, 0x18($sp)
    lw $v0, 0x8($s0)
    sra $a0, $a0, 16
    sw $v0, 0x1C($sp)
    lh $v0, 0x18($s0)
    addu $a1, $zero, $zero
    sw $v0, 0x20($sp)
    lh $v0, 0x1A($s0)
    addu $a2, $zero, $zero
    sw $v0, 0x24($sp)
    lh $v0, 0x1C($s0)
    ori $a3, $zero, 0x1
    jal MakeChaseObject
     sw $v0, 0x28($sp)
    lui $at, %hi(D_80110E10)
    addiu $at, $at, %lo(D_80110E10)
    addu $at, $at, $s1
    sw $v0, 0x0($at)
.L800B00B4:
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    lw $ra, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine highway 800B00DC RemoveHighwayEffect
# WHAT IT DOES: takes an effect away.
# HOW: gives its object and its number back.
# Entry: effect. Exit: it is free.
.section .text.RemoveHighwayEffect, "ax", @progbits
.globl RemoveHighwayEffect
RemoveHighwayEffect:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lh $v1, 0xD8($s0)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B0134
     nop
    lui $v0, %hi(chase_effect_count)
    lhu $v0, %lo(chase_effect_count)($v0)
    lw $a0, 0xD4($s0)
    addiu $v0, $v0, -0x1
    lui $at, %hi(chase_effect_count)
    sh $v0, %lo(chase_effect_count)($at)
    jal RemoveChaseObject
     nop
    lh $a0, 0xD8($s0)
    jal GiveBackHighwayEffectPlace
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0xD8($s0)
    sh $zero, 0xDA($s0)
.L800B0134:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine highway 800B01AC RunHighwayEffects
# WHAT IT DOES: moves and draws all effects.
# HOW: kind 1 stays with a rider on the road, falls back and rises, for 11 frames. Kinds 2 and 3 show three models in
#      turn, for 3 frames and for 2. Kind 4 goes up, slows down and turns, for 61 frames. Then the effect goes. It is
#      still drawn in the frame in which it goes.
# Entry: frame = the frame. Exit: the effects and their packets.
.section .text.RunHighwayEffects, "ax", @progbits
.globl RunHighwayEffects
RunHighwayEffects:
    addiu $sp, $sp, -0x48
    sw $s7, 0x3C($sp)
    addu $s7, $a0, $zero
    sw $s5, 0x34($sp)
    addu $s5, $zero, $zero
    sw $s3, 0x2C($sp)
    ori $s3, $zero, 0x1
    sw $s2, 0x28($sp)
    addiu $s2, $zero, -0x1
    sw $fp, 0x40($sp)
    addu $fp, $zero, $zero
    sw $s4, 0x30($sp)
    addu $s4, $zero, $zero
    sw $ra, 0x44($sp)
    sw $s6, 0x38($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
.L800B01F0:
    lui $v0, %hi(chase_effects)
    addiu $v0, $v0, %lo(chase_effects)
    addu $s0, $s4, $v0
    lh $v0, 0xDA($s0)
    nop
    beq $v0, $zero, .L800B059C
     ori $s1, $zero, 0x2
    lw $v1, 0x28($s0)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800B032C
     addu $s6, $zero, $zero
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800B0238
     nop
    beq $v1, $s3, .L800B0254
     nop
    j .L800B0514
     nop
.L800B0238:
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L800B03C8
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800B0464
     nop
    j .L800B0514
     nop
.L800B0254:
    lw $v1, 0x78($s0)
    lw $a0, 0x34($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    lui $v1, %hi(D_800B4F8C)
    addiu $v1, $v1, %lo(D_800B4F8C)
    bne $a0, $zero, .L800B0288
     addu $a1, $v0, $v1
    sw $s3, 0x34($s0)
    sw $zero, 0x38($s0)
    sw $zero, 0x50($s0)
    sw $zero, 0x54($s0)
.L800B0288:
    addu $a2, $s0, $zero
    addiu $a3, $s0, 0x18
    lui $v0, %hi(chase_place)
    lw $v0, %lo(chase_place)($v0)
    lw $v1, 0x50($s0)
    lw $a0, 0x20($a1)
    lw $a1, 0x18($a1)
    addu $v0, $v0, $v1
    sra $a0, $a0, 8
    addu $a0, $v0, $a0
    jal FindRoadPlaceAndTurn
     sra $a1, $a1, 8
    lw $v0, 0x38($s0)
    lw $v1, 0x50($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, -0x28
    sw $v0, 0x38($s0)
    jal func_80042BE0
     sw $v1, 0x50($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    lw $a0, 0x54($s0)
    lw $v1, 0x4($s0)
    addu $v0, $v0, $a0
    lw $a0, 0x38($s0)
    subu $v1, $v1, $v0
    sw $v0, 0x54($s0)
    slti $a0, $a0, 0xB
    bne $a0, $zero, .L800B0514
     sw $v1, 0x4($s0)
    j .L800B04D0
     nop
.L800B032C:
    lw $v0, 0x34($s0)
    nop
    bne $v0, $zero, .L800B0350
     lui $v0, 0x5555
    sw $s3, 0x34($s0)
    sw $zero, 0x38($s0)
    sw $zero, 0x50($s0)
    sw $zero, 0x54($s0)
    sw $zero, 0x58($s0)
.L800B0350:
    lw $a0, 0x58($s0)
    ori $v0, $v0, 0x5556
    addiu $a0, $a0, 0x1
    mult $a0, $v0
    sra $v0, $a0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sw $a0, 0x58($s0)
    addiu $a0, $a0, 0xAA
    sw $a0, 0x5C($s0)
    sll $a0, $a0, 2
    lw $v1, 0xD4($s0)
    lui $at, %hi(chase_models)
    addiu $at, $at, %lo(chase_models)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x0($v1)
    lw $v0, 0x38($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x38($s0)
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L800B04D0
     nop
    j .L800B0514
     nop
.L800B03C8:
    lw $v0, 0x34($s0)
    nop
    bne $v0, $zero, .L800B03EC
     lui $v0, 0x5555
    sw $s3, 0x34($s0)
    sw $zero, 0x38($s0)
    sw $zero, 0x50($s0)
    sw $zero, 0x54($s0)
    sw $zero, 0x58($s0)
.L800B03EC:
    lw $a0, 0x58($s0)
    ori $v0, $v0, 0x5556
    addiu $a0, $a0, 0x1
    mult $a0, $v0
    sra $v0, $a0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sw $a0, 0x58($s0)
    addiu $a0, $a0, 0xB2
    sw $a0, 0x5C($s0)
    sll $a0, $a0, 2
    lw $v1, 0xD4($s0)
    lui $at, %hi(chase_models)
    addiu $at, $at, %lo(chase_models)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x0($v1)
    lw $v0, 0x38($s0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x38($s0)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L800B04D0
     nop
    j .L800B0514
     nop
.L800B0464:
    lw $v0, 0x34($s0)
    nop
    bne $v0, $zero, .L800B0488
     addiu $v0, $zero, -0x1E
    sw $s3, 0x34($s0)
    sw $zero, 0x38($s0)
    sw $zero, 0x50($s0)
    sw $v0, 0x54($s0)
    sw $zero, 0x58($s0)
.L800B0488:
    lw $v0, 0x58($s0)
    lw $v1, 0x4($s0)
    lw $a0, 0x54($s0)
    addiu $v0, $v0, 0x1
    sw $v0, 0x58($s0)
    lhu $v0, 0x1A($s0)
    addu $v1, $v1, $a0
    sw $v1, 0x4($s0)
    lw $v1, 0x38($s0)
    addiu $v0, $v0, 0x100
    sh $v0, 0x1A($s0)
    lw $v0, 0x54($s0)
    addiu $v1, $v1, 0x1
    sw $v1, 0x38($s0)
    slti $v1, $v1, 0x3D
    addiu $v0, $v0, 0x1
    bne $v1, $zero, .L800B0514
     sw $v0, 0x54($s0)
.L800B04D0:
    lh $v0, 0xD8($s0)
    nop
    beq $v0, $s2, .L800B0514
     nop
    lui $v0, %hi(chase_effect_count)
    lhu $v0, %lo(chase_effect_count)($v0)
    lw $a0, 0xD4($s0)
    addiu $v0, $v0, -0x1
    lui $at, %hi(chase_effect_count)
    sh $v0, %lo(chase_effect_count)($at)
    jal RemoveChaseObject
     nop
    lh $a0, 0xD8($s0)
    jal GiveBackHighwayEffectPlace
     nop
    sh $s2, 0xD8($s0)
    sh $zero, 0xDA($s0)
.L800B0514:
    lw $v1, 0xD4($s0)
    lw $v0, 0x0($s0)
    nop
    sw $v0, 0x18($v1)
    lw $v1, 0xD4($s0)
    lw $v0, 0x4($s0)
    nop
    sw $v0, 0x1C($v1)
    lw $v1, 0xD4($s0)
    lw $v0, 0x8($s0)
    andi $s1, $s1, 0xFF
    bne $s1, $zero, .L800B0558
     sw $v0, 0x20($v1)
    lw $a1, 0xD4($s0)
    addiu $a0, $s0, 0x18
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x4
.L800B0558:
    bne $s1, $s3, .L800B056C
     addiu $a0, $s0, 0x18
    lw $a1, 0xD4($s0)
    jal RotMatrixZYX
     addiu $a1, $a1, 0x4
.L800B056C:
    beq $s1, $zero, .L800B0580
     addiu $a0, $s0, 0x18
    lw $a1, 0xD4($s0)
    jal RotMatrix
     addiu $a1, $a1, 0x4
.L800B0580:
    andi $v0, $s6, 0xFF
    bne $v0, $zero, .L800B059C
     addu $a0, $s7, $zero
    lw $a1, 0xD4($s0)
    sra $a2, $fp, 16
    jal DrawChaseObject
     addu $a3, $zero, $zero
.L800B059C:
    addiu $s5, $s5, 0x1
    slti $v0, $s5, 0x64
    bne $v0, $zero, .L800B01F0
     addiu $s4, $s4, 0xDC
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine highway 800B05E0 StartHighwayEffect
# WHAT IT DOES: starts an effect.
# HOW: fills in the record that new effects are made from and hands it on.
# Entry: its place, its kind and its model. Exit: the effect.
.section .text.StartHighwayEffect, "ax", @progbits
.globl StartHighwayEffect
StartHighwayEffect:
    addiu $sp, $sp, -0x18
    lui $t0, %hi(new_chase_effect)
    addiu $t0, $t0, %lo(new_chase_effect)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    sw $a0, 0x0($t0)
    lw $v1, 0x28($sp)
    addu $a0, $t0, $zero
    lui $at, %hi(D_80110BF0)
    sw $a1, %lo(D_80110BF0)($at)
    lui $at, %hi(D_80110BF4)
    sw $a2, %lo(D_80110BF4)($at)
    lui $at, %hi(D_80110C14)
    sw $a3, %lo(D_80110C14)($at)
    lui $at, %hi(D_80110C20)
    sw $v0, %lo(D_80110C20)($at)
    lui $at, %hi(D_80110C94)
    sw $zero, %lo(D_80110C94)($at)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_80110C18)
    sw $v1, %lo(D_80110C18)($at)
    jal AddHighwayEffect
     addu $a1, $zero, $zero
    sll $v1, $v0, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(chase_effects)
    addiu $v1, $v1, %lo(chase_effects)
    addu $v0, $v0, $v1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
