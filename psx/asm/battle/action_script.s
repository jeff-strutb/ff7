# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C7C4C RunActorScript
# WHAT IT DOES: Runs a unit's animation script for one picture, and then moves its parts.
# HOW: Bytes from 0x8E on are orders and are carried out one after the other. Any other byte is an animation: it starts,
#      and the script rests until that animation is over. An order that has to wait steps back, so that it is read again
#      in the next picture. How fast the parts move goes by the unit's states, but only while it stands idle.
# Entry: the unit, the scripts of its model, the model's parts, the model. Exit: nothing.
.section .text.RunActorScript, "ax", @progbits
.globl RunActorScript
RunActorScript:
    addiu $sp, $sp, -0x88
    sw $s3, 0x6C($sp)
    lui $s3, 0x1F80
    ori $s3, $s3, 0x20
    ori $v0, $zero, 0x1
    sw $a1, 0x18($sp)
    sll $a1, $a0, 16
    sra $a1, $a1, 16
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sw $a2, 0x20($sp)
    sw $a3, 0x28($sp)
    sb $v0, 0x0($s3)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lw $t2, 0x18($sp)
    sll $v0, $v0, 2
    addu $v0, $v0, $t2
    lw $v0, 0x0($v0)
    nop
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x2E
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0xE
    beq $v0, $zero, .L800C7E48
     addu $fp, $a0, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0888)
    addiu $at, $at, %lo(D_800A0888)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C7D30:
    lui $v0, %hi(takeHitScript)
    addiu $v0, $v0, %lo(takeHitScript)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7D40:
    lui $v0, %hi(dieAtOnceScript)
    addiu $v0, $v0, %lo(dieAtOnceScript)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7D50:
    lui $v0, %hi(turnHomeScript)
    addiu $v0, $v0, %lo(turnHomeScript)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7D60:
    lui $v0, %hi(stepToBackRowScript)
    addiu $v0, $v0, %lo(stepToBackRowScript)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7D70:
    lui $v0, %hi(stepToFrontRowScript)
    addiu $v0, $v0, %lo(stepToFrontRowScript)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7D80:
    lui $v0, %hi(effectOnlyScript)
    addiu $v0, $v0, %lo(effectOnlyScript)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7D90:
    lui $v0, %hi(standWithAuraScript)
    addiu $v0, $v0, %lo(standWithAuraScript)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7DA0:
    lui $v0, %hi(approachWithAuraScriptC)
    addiu $v0, $v0, %lo(approachWithAuraScriptC)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7DB0:
    lui $v0, %hi(approachWithAuraScriptB)
    addiu $v0, $v0, %lo(approachWithAuraScriptB)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7DC0:
    lui $v0, %hi(approachWithAuraScriptA)
    addiu $v0, $v0, %lo(approachWithAuraScriptA)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7DD0:
    sll $a0, $fp, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x80
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v0, %hi(fadeInScript)
    addiu $v0, $v0, %lo(fadeInScript)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7E2C:
    lui $v0, %hi(emptyScriptA)
    addiu $v0, $v0, %lo(emptyScriptA)
    j .L800C7E48
     sw $v0, 0x4($s3)
.L800C7E3C:
    lui $v0, %hi(emptyScriptB)
    addiu $v0, $v0, %lo(emptyScriptB)
    sw $v0, 0x4($s3)
.L800C7E48:
    sll $s1, $fp, 16
    sra $s4, $s1, 16
    sll $v0, $s4, 1
    addu $s0, $v0, $s4
    sll $v0, $s0, 5
    subu $v0, $v0, $s0
    sll $v0, $v0, 3
    subu $v0, $v0, $s4
    sll $s2, $v0, 2
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800C7EBC
     nop
    jal RestartActorScript
     addu $a0, $s4, $zero
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFE
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s2
    sb $v0, 0x0($at)
.L800C7EBC:
    lui $at, %hi(D_8015191F)
    addiu $at, $at, %lo(D_8015191F)
    addu $at, $at, $s2
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800CD21C
     sll $v0, $fp, 16
    lbu $v0, 0x0($s3)
    nop
    beq $v0, $zero, .L800CD218
     lui $t2, 0x1F80
    addu $s5, $s1, $zero
    lui $s6, %hi(D_1F800000)
    lui $s7, 0x1F80
    ori $s7, $s7, 0x4
    ori $t2, $t2, 0x8
    sw $t2, 0x30($sp)
    sw $s4, 0x38($sp)
    sw $s0, 0x40($sp)
.L800C7F08:
    lw $t2, 0x40($sp)
    nop
    sll $v0, $t2, 5
    subu $v0, $v0, $t2
    lw $t2, 0x38($sp)
    sll $v0, $v0, 3
    subu $v0, $v0, $t2
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x1($s3)
    lbu $v0, 0x1($s3)
    nop
    addiu $v1, $v0, -0x8E
    sltiu $v0, $v1, 0x72
    beq $v0, $zero, .L800CD188
     sll $v0, $v1, 2
    lui $at, %hi(D_800A08C0)
    addiu $at, $at, %lo(D_800A08C0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C7F9C:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a1, $v1, 2
    lui $at, %hi(D_80151921)
    addiu $at, $at, %lo(D_80151921)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CD208
     nop
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    sb $v0, 0x1($s3)
    lbu $v1, 0x1($s3)
    ori $v0, $zero, 0xC0
    bne $v1, $v0, .L800CD208
     sll $v0, $a0, 6
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
    lui $at, %hi(actor_weapons)
    addiu $at, $at, %lo(actor_weapons)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    addu $v0, $a1, $t2
    sw $zero, 0x74($v0)
    lui $at, %hi(D_80151921)
    addiu $at, $at, %lo(D_80151921)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(D_801518F2)
    addiu $at, $at, %lo(D_801518F2)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(actorIdleAnimations)
    addiu $at, $at, %lo(actorIdleAnimations)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800CB7D0
     nop
.L800C80C0:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(FlashScreenTask)
    addiu $a0, $a0, %lo(FlashScreenTask)
    jal StartDrawTask
     sw $v0, %lo(D_1F800000)($s6)
    sb $v0, 0x14($s3)
    lbu $v0, 0x14($s3)
    lhu $v1, %lo(D_1F800000)($s6)
    sll $v0, $v0, 5
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C8150:
    jal ResetBattleSoundVolume
     nop
    j .L800CD208
     nop
.L800C8160:
    sra $s0, $s5, 16
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(ScrollActorTextureTask)
    addiu $a0, $a0, %lo(ScrollActorTextureTask)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal StartDrawTask
     nop
    sh $v0, 0xA($s3)
    slti $v0, $s0, 0x4
    beq $v0, $zero, .L800C8200
     sll $v0, $s0, 2
    lui $at, %hi(loadedModels)
    addiu $at, $at, %lo(loadedModels)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $at, %hi(D_1F800008)
    sw $s0, %lo(D_1F800008)($at)
    j .L800C8240
     nop
.L800C8200:
    addiu $v1, $s0, -0x4
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(picture_enemies)
    addiu $at, $at, %lo(picture_enemies)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 2
    lui $at, %hi(loadedModels)
    addiu $at, $at, %lo(loadedModels)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $at, %hi(D_1F800008)
    sw $v1, %lo(D_1F800008)($at)
.L800C8240:
    lw $a0, 0x8($v0)
    lhu $v1, 0xA($s3)
    lui $v0, %hi(D_1F800000)
    lw $v0, %lo(D_1F800000)($v0)
    sll $v1, $v1, 16
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lw $v0, 0x24($v0)
    sra $v1, $v1, 11
    lui $at, %hi(D_80162200)
    addiu $at, $at, %lo(D_80162200)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    lhu $v0, 0xA($s3)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F6)
    addiu $at, $at, %lo(D_801621F6)
    addu $at, $at, $v0
    sh $fp, 0x0($at)
    lhu $v0, 0xA($s3)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lhu $v0, 0xA($s3)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sra $v0, $s5, 16
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151234)
    addiu $at, $at, %lo(D_80151234)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80151234)
    addiu $at, $at, %lo(D_80151234)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lhu $v0, 0xA($s3)
    lui $at, %hi(D_80151234)
    addiu $at, $at, %lo(D_80151234)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C8348:
    sra $a1, $s5, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addu $v1, $a0, $t2
    addiu $v0, $v0, 0x1
    sb $v0, 0x3C($v1)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    lui $at, %hi(D_80151958)
    addiu $at, $at, %lo(D_80151958)
    addu $at, $at, $a0
    sw $zero, 0x0($at)
    lui $at, %hi(D_801518F2)
    addiu $at, $at, %lo(D_801518F2)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $a0, $v0, 2
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    lui $v0, %hi(idleStartSkip)
    lbu $v0, %lo(idleStartSkip)($v0)
    sll $v1, $a1, 6
    lui $at, %hi(actor_weapons)
    addiu $at, $at, %lo(actor_weapons)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    addiu $v0, $v0, 0x3
    lui $at, %hi(idleStartSkip)
    sb $v0, %lo(idleStartSkip)($at)
    andi $v0, $v0, 0xF
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    beq $v0, $zero, .L800CD204
     addu $s2, $zero, $zero
    addu $s4, $a1, $zero
    addu $s0, $a0, $zero
    lui $v0, %hi(actorLooks)
    addiu $v0, $v0, %lo(actorLooks)
    addu $s1, $s0, $v0
    addu $a0, $s4, $zero
.L800C845C:
    lw $a1, 0x20($sp)
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lw $a2, 0x28($sp)
    addiu $v0, $v0, 0x1
    jal ActorMovementStep
     sb $v0, 0x36($s1)
    lui $v0, %hi(D_1F800000)
    lw $v0, %lo(D_1F800000)($v0)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800C845C
     addu $a0, $s4, $zero
    j .L800CD208
     sb $zero, 0x0($s3)
.L800C84A0:
    lui $at, %hi(turnMarkerHidden)
    sb $zero, %lo(turnMarkerHidden)($at)
    j .L800CD208
     nop
.L800C84B0:
    lui $v0, %hi(turnMarkerHideUsed)
    lbu $v0, %lo(turnMarkerHideUsed)($v0)
    nop
    bne $v0, $zero, .L800CD208
     ori $v0, $zero, 0x1
    lui $at, %hi(turnMarkerHidden)
    sb $v0, %lo(turnMarkerHidden)($at)
    lui $at, %hi(turnMarkerHideUsed)
    sb $v0, %lo(turnMarkerHideUsed)($at)
    j .L800CD208
     nop
.L800C84DC:
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    j .L800CD208
     nop
.L800C84F0:
    lui $a0, %hi(FadeToBlackTask)
    addiu $a0, $a0, %lo(FadeToBlackTask)
    jal StartDrawTask
     nop
    j .L800CD208
     nop
.L800C8508:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    nop
    addiu $v1, $a1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    lui $a0, %hi(animRecordPlace)
    lbu $a0, %lo(animRecordPlace)($a0)
    addu $a1, $a1, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lbu $a0, 0x0($a1)
    addiu $v0, $zero, -0x2
    lui $at, %hi(D_801637A0)
    addiu $at, $at, %lo(D_801637A0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(openingMovement)
    sb $a0, %lo(openingMovement)($at)
    jal StartRecordCamera
     nop
    j .L800CD208
     nop
.L800C859C:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(fixedCameraNumber)
    sb $v0, %lo(fixedCameraNumber)($at)
    j .L800CD208
     nop
.L800C8608:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $s1, $v1, 5
    subu $s1, $s1, $v1
    sll $s1, $s1, 3
    subu $s1, $s1, $s0
    sll $s1, $s1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    j .L800CD208
     nop
.L800C8684:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    lw $a1, 0x4($s3)
    sra $v0, $v0, 16
    jal ReadScriptWord
     sw $v0, %lo(D_1F800000)($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sw $v0, 0x0($s7)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    lw $t2, 0x30($sp)
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(TurnActorTask)
    addiu $a0, $a0, %lo(TurnActorTask)
    jal StartActorTask
     sw $v0, 0x0($t2)
    sb $v0, 0x14($s3)
    lbu $v0, 0x14($s3)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v0
    sh $fp, 0x0($at)
    lbu $v0, 0x14($s3)
    lhu $v1, %lo(D_1F800000)($s6)
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lbu $v0, 0x14($s3)
    lhu $v1, 0x0($s7)
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lw $v1, 0x0($s7)
    lw $t2, 0x30($sp)
    lw $a0, %lo(D_1F800000)($s6)
    lw $v0, 0x0($t2)
    subu $v1, $v1, $a0
    div $zero, $v1, $v0
    bne $v0, $zero, .L800C8798
     nop
    break 7
.L800C8798:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800C87B0
     lui $at, 0x8000
    bne $v1, $at, .L800C87B0
     nop
    break 6
.L800C87B0:
    mflo $v1
    lbu $v0, 0x14($s3)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lbu $v0, 0x14($s3)
    lhu $v1, 0x0($t2)
    j .L800C901C
     sll $v0, $v0, 5
.L800C87E0:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     nop
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
.L800C8858:
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C887C
     ori $v0, $zero, 0x4
    beq $v1, $v0, .L800C88B8
     sra $a0, $s5, 16
    j .L800C8E68
     sll $v1, $a0, 1
.L800C887C:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800C8E68
     sll $v1, $a0, 1
.L800C88B8:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
.L800C88D0:
    sll $v0, $v0, 2
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    j .L800C8E64
     sra $a0, $s5, 16
.L800C88EC:
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800C8E64
     sra $a0, $s5, 16
    j .L800C8B54
     slti $v0, $a0, 0x4
.L800C8908:
    lui $v0, %hi(shownFormation)
    lbu $v0, %lo(shownFormation)($v0)
    nop
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800C8E60
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0A88)
    addiu $at, $at, %lo(D_800A0A88)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C8940:
    sra $a1, $s5, 16
    slti $v0, $a1, 0x4
    beq $v0, $zero, .L800C8E64
     sra $a0, $s5, 16
    lui $a2, %hi(singleTargetActor)
    lbu $a2, %lo(singleTargetActor)($a2)
    nop
    bne $a1, $a2, .L800C8978
     nop
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    nop
    beq $a1, $v0, .L800C8E68
     sll $v1, $a0, 1
.L800C8978:
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    bne $v0, $zero, .L800C8E64
     sra $a0, $s5, 16
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    bne $a1, $a0, .L800C89F4
     sll $v0, $a0, 1
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C8B18
     nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    j .L800C8B70
     subu $v1, $v1, $a1
.L800C89F4:
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C8B18
     nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    j .L800C8B70
     subu $v1, $v1, $a1
.L800C8A44:
    sra $a1, $s5, 16
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800C8E64
     sra $a0, $s5, 16
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    bne $a1, $a0, .L800C8AC8
     sll $v0, $a0, 1
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C8B18
     nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    j .L800C8B70
     subu $v1, $v1, $a1
.L800C8AC8:
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C8B18
     nop
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    j .L800C8B70
     subu $v1, $v1, $a1
.L800C8B18:
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    j .L800C88D0
     subu $v0, $v0, $a1
.L800C8B34:
    sra $a0, $s5, 16
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L800C8E68
     sll $v1, $a0, 1
    j .L800C8B5C
     sll $v0, $a0, 1
.L800C8B4C:
    sra $a0, $s5, 16
    slti $v0, $a0, 0x4
.L800C8B54:
    beq $v0, $zero, .L800C8E60
     sll $v0, $a0, 1
.L800C8B5C:
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
.L800C8B70:
    sll $v1, $v1, 2
    ori $v0, $zero, 0x800
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800C8E64
     sra $a0, $s5, 16
.L800C8B90:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    addu $v0, $fp, $v0
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sh $v0, 0xE($s3)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $a1, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lhu $a0, 0xE($s3)
    addu $v1, $v1, $v0
    addiu $v0, $a0, -0x4
    lbu $a2, 0x0($v1)
    sltiu $v0, $v0, 0x6
    beq $v0, $zero, .L800CD208
     sh $a2, 0x10($s3)
    sll $v0, $s0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x4
    bne $v0, $zero, .L800C8CFC
     andi $v0, $v1, 0x8
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800CD208
     nop
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addu $v0, $a0, $t2
    sh $v1, 0x18($v0)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lhu $a0, 0xE($s3)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lhu $v1, 0x10($s3)
    sll $v0, $v0, 2
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800C8D7C
     nop
.L800C8CFC:
    beq $v0, $zero, .L800CD208
     nop
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    beq $v0, $zero, .L800C8D2C
     sll $a0, $a0, 16
    lui $v0, %hi(fallen_actor)
    lbu $v0, %lo(fallen_actor)($v0)
    nop
    bne $v0, $s0, .L800CD208
     nop
.L800C8D2C:
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v1, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800CD208
     nop
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
.L800C8D7C:
    lhu $a0, 0xE($s3)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x1
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lhu $a0, 0xE($s3)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lhu $v1, 0xE($s3)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x4
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C8E60:
    sra $a0, $s5, 16
.L800C8E64:
    sll $v1, $a0, 1
.L800C8E68:
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C8EAC:
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    sll $v1, $v1, 1
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CD208
     nop
.L800C8F24:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sh $v0, 0x12($s3)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v1, 0x4($s3)
    lhu $v0, 0x12($s3)
    addu $a0, $a0, $v1
    sll $v0, $v0, 16
    lbu $a1, 0x0($a0)
    sra $v0, $v0, 16
    div $zero, $v0, $a1
    bne $a1, $zero, .L800C8FA4
     nop
    break 7
.L800C8FA4:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800C8FBC
     lui $at, 0x8000
    bne $v0, $at, .L800C8FBC
     nop
    break 6
.L800C8FBC:
    mflo $v0
    lui $a0, %hi(RaiseActorTask)
    addiu $a0, $a0, %lo(RaiseActorTask)
    sh $a1, 0x10($s3)
    jal StartActorTask
     sw $v0, %lo(D_1F800000)($s6)
    sb $v0, 0x14($s3)
    lbu $v0, 0x14($s3)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v0
    sh $fp, 0x0($at)
    lbu $v0, 0x14($s3)
    lhu $v1, %lo(D_1F800000)($s6)
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lbu $v0, 0x14($s3)
    lhu $v1, 0x10($s3)
    sll $v0, $v0, 5
.L800C901C:
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C9034:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s3, 0x16
    sra $v1, $s5, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v1
    sll $s0, $s0, 2
    lhu $a2, 0x16($s3)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lhu $a1, 0x1A($s3)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    subu $a0, $a2, $a0
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    jal ratan2
     subu $a1, $a1, $v0
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    j .L800CD208
     nop
.L800C90C4:
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    beq $v0, $zero, .L800C9220
     ori $v0, $zero, 0x4
    lui $v1, %hi(shownFormation)
    lbu $v1, %lo(shownFormation)($v1)
    nop
    beq $v1, $v0, .L800C917C
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L800C9104
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800C9110
     sra $a0, $s5, 16
    j .L800CD208
     nop
.L800C9104:
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800CD208
     sra $a0, $s5, 16
.L800C9110:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $v0, %hi(D_801518FC)
    addiu $v0, $v0, %lo(D_801518FC)
    addiu $v1, $v0, 0x2E70
    addiu $a1, $v0, 0x7418
.L800C913C:
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C9160
     ori $v0, $zero, 0x800
    j .L800C9164
     sh $v0, 0x0($v1)
.L800C9160:
    sh $zero, 0x0($v1)
.L800C9164:
    addiu $v1, $v1, 0xB9C
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800C913C
     nop
    j .L800CD208
     nop
.L800C917C:
    lui $v0, %hi(D_8016376E)
    lhu $v0, %lo(D_8016376E)($v0)
    lui $v1, %hi(actionTargets)
    lh $v1, %lo(actionTargets)($v1)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800C91C8
     sra $a0, $s5, 16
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
    sh $zero, 0x0($at)
.L800C91C8:
    lui $v0, %hi(D_80163772)
    lhu $v0, %lo(D_80163772)($v0)
    lui $v1, %hi(actionTargets)
    lh $v1, %lo(actionTargets)($v1)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800CD208
     sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C9220:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $s0, $v0, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x15
    bne $v1, $v0, .L800C9278
     ori $v0, $zero, 0xD
    lui $at, %hi(D_80151907)
    addiu $at, $at, %lo(D_80151907)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800CD208
     nop
.L800C9278:
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    nop
    beq $v0, $a0, .L800CD208
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s0
    lh $a1, 0x0($at)
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    nop
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_8015122C)
    addiu $at, $at, %lo(D_8015122C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CD208
     nop
.L800C93B4:
    sra $s1, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s1, $zero
    lw $a1, 0x4($s3)
    addu $a0, $s1, $zero
    jal ReadScriptWord
     sh $v0, 0x12($s3)
    lui $a1, %hi(attackedActor)
    lbu $a1, %lo(attackedActor)($a1)
    lhu $a0, 0x12($s3)
    ori $v1, $zero, 0x800
    sh $v0, 0xC($s3)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015122C)
    addiu $at, $at, %lo(D_8015122C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sll $a0, $a0, 16
    subu $v1, $v1, $v0
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    sh $v1, 0x8($s3)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    sra $a0, $a0, 16
    mult $a0, $v0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    mflo $v1
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    lhu $a0, 0x8($s3)
    sra $v1, $v1, 12
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0xA($s3)
    lhu $v1, 0xA($s3)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v0, $v1
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lhu $a0, 0x8($s3)
    nop
    sll $a0, $a0, 16
    jal rcos
     sra $a0, $a0, 16
    lhu $v1, 0xA($s3)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v0, $v1
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    lhu $v0, 0xC($s3)
    nop
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    j .L800CD208
     nop
.L800C95BC:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    nop
    addiu $v0, $a1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a1, $a1, $v0
    lbu $v0, 0x0($a1)
    nop
    sw $v0, %lo(D_1F800000)($s6)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    nop
    addiu $v0, $a1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lh $a2, %lo(D_1F800000)($s6)
    addu $a1, $a1, $v0
    lbu $v0, 0x0($a1)
    nop
    sw $v0, 0x0($s7)
    lh $a1, 0x0($s7)
    jal StartActorReturn
     nop
    j .L800CD208
     nop
.L800C9670:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x12($s3)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $t0, 0x0($at)
    lui $a3, %hi(MoveActorTask)
    addiu $a3, $a3, %lo(MoveActorTask)
    addiu $v1, $t0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $a1, 0x4($s3)
    lw $v0, 0x4($s3)
    lhu $a2, 0x12($s3)
    lui $t1, %hi(attackedActor)
    lbu $t1, %lo(attackedActor)($t1)
    addu $t0, $t0, $v0
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lbu $v0, 0x0($t0)
    sll $t0, $a0, 3
    subu $t0, $t0, $a0
    sll $t0, $t0, 2
    addu $t0, $t0, $a0
    sll $t0, $t0, 2
    sll $v1, $t1, 1
    addu $v1, $v1, $t1
    sh $v0, 0x10($s3)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $t1
    sll $v0, $v0, 2
    lui $t1, %hi(D_80151A4C)
    addiu $t1, $t1, %lo(D_80151A4C)
    lui $at, %hi(D_80151228)
    addiu $at, $at, %lo(D_80151228)
    addu $at, $at, $t0
    lh $t0, 0x0($at)
    lhu $v1, 0x10($s3)
    addu $v0, $v0, $t1
    sw $v0, 0x14($sp)
    sll $v1, $v1, 16
    lui $at, %hi(D_1F800000)
    sw $t0, %lo(D_1F800000)($at)
    j .L800CA710
     sra $v1, $v1, 16
.L800C9760:
    sra $s1, $s5, 16
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lw $a1, 0x4($s3)
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(actorMoveDelay)
    sb $v0, %lo(actorMoveDelay)($at)
    jal ReadScriptWord
     addu $a0, $s1, $zero
    lw $a1, 0x4($s3)
    addu $a0, $s1, $zero
    jal ReadScriptWord
     sh $v0, 0x12($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v1, 0x0($v1)
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    bne $v0, $zero, .L800C986C
     sh $v1, 0x10($s3)
    addu $a0, $s1, $zero
    lw $a1, 0x4($s3)
    lhu $a2, 0x12($s3)
    lui $t0, %hi(attackedActor)
    lbu $t0, %lo(attackedActor)($t0)
    lui $a3, %hi(MoveActorTask)
    addiu $a3, $a3, %lo(MoveActorTask)
    sw $v1, 0x10($sp)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $v1, $t0, 1
    j .L800CA990
     addu $v1, $v1, $t0
.L800C986C:
    addiu $s0, $s3, 0x16
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsCentre
     addu $a1, $s0, $zero
    lw $a1, 0x4($s3)
    lhu $a2, 0x12($s3)
    lui $a3, %hi(MoveActorTask)
    addiu $a3, $a3, %lo(MoveActorTask)
    j .L800CA9E4
     addu $a0, $s1, $zero
.L800C9898:
    sra $s1, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s1, $zero
    lw $a1, 0x4($s3)
    addu $a0, $s1, $zero
    jal ReadScriptWord
     sh $v0, 0x12($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v1, 0x0($a0)
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    bne $v0, $zero, .L800C9964
     sh $v1, 0x10($s3)
    addu $a0, $s1, $zero
    lw $a1, 0x4($s3)
    lhu $a2, 0x12($s3)
    lui $t0, %hi(attackedActor)
    lbu $t0, %lo(attackedActor)($t0)
    lui $a3, %hi(MoveActorTask)
    addiu $a3, $a3, %lo(MoveActorTask)
    sw $v1, 0x10($sp)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $v1, $t0, 1
    j .L800CA990
     addu $v1, $v1, $t0
.L800C9964:
    addiu $s0, $s3, 0x16
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsCentre
     addu $a1, $s0, $zero
    lw $a1, 0x4($s3)
    lhu $a2, 0x12($s3)
    lui $a3, %hi(MoveActorTask)
    addiu $a3, $a3, %lo(MoveActorTask)
    j .L800CA9E4
     addu $a0, $s1, $zero
.L800C9990:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    lw $a1, 0x4($s3)
    sra $v0, $v0, 16
    jal ReadScriptWord
     sw $v0, %lo(D_1F800000)($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sw $v0, 0x0($s7)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    lw $t2, 0x30($sp)
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(SlideActorTask)
    addiu $a0, $a0, %lo(SlideActorTask)
    jal StartActorTask
     sw $v0, 0x0($t2)
    sll $a0, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a0
    sh $fp, 0x0($at)
    lhu $v1, %lo(D_1F800000)($s6)
    nop
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lhu $v1, 0x0($s7)
    nop
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lw $t2, 0x30($sp)
    nop
    lhu $v1, 0x0($t2)
    lui $at, %hi(D_1F80000C)
    sw $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C9A98:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    jal ResetActorOwnScale
     nop
    lui $a0, %hi(VanishScatterTask)
    addiu $a0, $a0, %lo(VanishScatterTask)
    jal StartActorTask
     nop
    sb $v0, 0x14($s3)
    lbu $v0, 0x14($s3)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v0
    sh $fp, 0x0($at)
    lbu $v0, 0x14($s3)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lbu $v0, 0x14($s3)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C9B44:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x7F
    ori $v0, $v0, 0x4
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800CD208
     nop
.L800C9B98:
    j .L800CAF2C
     sra $a0, $s5, 16
.L800C9BA0:
    lui $v0, %hi(runSoundPlayed)
    lbu $v0, %lo(runSoundPlayed)($v0)
    nop
    bne $v0, $zero, .L800C9BD0
     sra $s0, $s5, 16
    ori $a0, $zero, 0x185
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $v0, $zero, 0x1
    lui $at, %hi(runSoundPlayed)
    sb $v0, %lo(runSoundPlayed)($at)
.L800C9BD0:
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    lw $t2, 0x30($sp)
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(SlideActorTask)
    addiu $a0, $a0, %lo(SlideActorTask)
    jal StartActorTask
     sw $v0, 0x0($t2)
    sll $v1, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v1
    sh $fp, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lw $t2, 0x30($sp)
    lui $a1, %hi(shownFormation)
    lbu $a1, %lo(shownFormation)($a1)
    lhu $a0, 0x0($t2)
    lui $at, %hi(D_1F80000C)
    sw $v0, %lo(D_1F80000C)($at)
    sltiu $v0, $a1, 0x9
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    beq $v0, $zero, .L800C9DD8
     sll $v0, $a1, 2
    lui $at, %hi(D_800A0AA0)
    addiu $at, $at, %lo(D_800A0AA0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800C9CC4:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C9D1C
     nop
.L800C9D00:
    lui $v0, %hi(D_1F800004)
    lw $v0, %lo(D_1F800004)($v0)
    nop
    lui $at, %hi(D_1F800010)
    sw $v0, %lo(D_1F800010)($at)
    j .L800C9DD8
     nop
.L800C9D1C:
    lui $v0, %hi(D_1F800004)
    lw $v0, %lo(D_1F800004)($v0)
    nop
    subu $v0, $zero, $v0
    lui $at, %hi(D_1F800010)
    sw $v0, %lo(D_1F800010)($at)
    j .L800C9DD8
     nop
.L800C9D3C:
    lui $v0, %hi(D_80163780)
    lhu $v0, %lo(D_80163780)($v0)
    nop
    beq $v0, $zero, .L800C9D94
     sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $v1, %hi(D_1F800004)
    lw $v1, %lo(D_1F800004)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_1F800010)
    sw $v1, %lo(D_1F800010)($at)
    j .L800C9DD8
     nop
.L800C9D94:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $a0, %hi(D_1F800004)
    lw $a0, %lo(D_1F800004)($a0)
    ori $v1, $zero, 0x800
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    subu $a0, $zero, $a0
    lui $at, %hi(D_1F800010)
    sw $a0, %lo(D_1F800010)($at)
.L800C9DD8:
    lui $v0, %hi(D_1F80000C)
    lw $v0, %lo(D_1F80000C)($v0)
    lui $v1, %hi(D_1F800010)
    lhu $v1, %lo(D_1F800010)($v1)
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C9E04:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    ori $v0, $zero, 0x1
    lui $at, %hi(keepAttackerTurned)
    sb $v0, %lo(keepAttackerTurned)($at)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    lw $a1, 0x4($s3)
    addu $a0, $s0, $zero
    jal ReadScriptWord
     sh $v0, 0x12($s3)
    andi $a0, $fp, 0xFF
    sll $a3, $v0, 16
    lui $a1, %hi(attackedActor)
    lbu $a1, %lo(attackedActor)($a1)
    lhu $a2, 0x12($s3)
    sra $a3, $a3, 16
    sh $v0, 0xC($s3)
    sll $a2, $a2, 16
    jal PlaceActorBeforeTarget
     sra $a2, $a2, 16
    j .L800CD208
     nop
.L800C9E60:
    lui $v1, %hi(hitSourceActor)
    lbu $v1, %lo(hitSourceActor)($v1)
    nop
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a0, $a0, 1
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80163C82)
    addiu $at, $at, %lo(D_80163C82)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800C9EFC:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v0, $v0, 16
    lw $a1, 0x4($s3)
    sra $v0, $v0, 16
    sw $v0, %lo(D_1F800000)($s6)
    jal ReadScriptWord
     sh $zero, 0x12($s3)
    sh $v0, 0xC($s3)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $s1, $v0, 5
    subu $s1, $s1, $v0
    sll $s1, $s1, 3
    subu $s1, $s1, $s0
    lui $a2, %hi(hitSourceActor)
    lbu $a2, %lo(hitSourceActor)($a2)
    sll $s1, $s1, 2
    sll $a0, $a2, 1
    addu $a0, $a0, $a2
    sll $v1, $a0, 1
    sll $a1, $a0, 5
    subu $a1, $a1, $a0
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    sll $a1, $a1, 3
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163C82)
    addiu $at, $at, %lo(D_80163C82)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    subu $a1, $a1, $a2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    sll $a1, $a1, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    sll $v1, $a0, 1
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lhu $v0, %lo(D_1F800000)($s6)
    addu $v1, $v1, $a0
    sh $zero, 0xC($s3)
    sh $v0, 0x12($s3)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x800
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lhu $v0, 0x12($s3)
    subu $v1, $v1, $a0
    sll $v0, $v0, 16
    sh $v1, 0x8($s3)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v0, $v1
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    mflo $a1
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    lhu $a0, 0x8($s3)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sra $a1, $a1, 12
    mflo $v0
    sra $v0, $v0, 12
    addu $a1, $a1, $v0
    jal rsin
     sh $a1, 0xA($s3)
    lhu $v1, 0xA($s3)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v0, $v1
    lui $a0, %hi(hitSourceActor)
    lbu $a0, %lo(hitSourceActor)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    subu $a0, $a0, $v0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    lhu $a0, 0x8($s3)
    nop
    sll $a0, $a0, 16
    jal rcos
     sra $a0, $a0, 16
    lhu $v1, 0xA($s3)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v0, $v1
    lui $a0, %hi(hitSourceActor)
    lbu $a0, %lo(hitSourceActor)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    addu $a0, $a0, $v0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    lhu $v0, 0xC($s3)
    nop
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CD208
     nop
.L800CA1B4:
    sra $s0, $s5, 16
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    sh $zero, 0x12($s3)
    lui $at, %hi(D_1F800000)
    sw $zero, %lo(D_1F800000)($at)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    addiu $s1, $s3, 0x16
    addiu $v1, $a1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    addu $a1, $a1, $v0
    lbu $v0, 0x0($a1)
    addu $a1, $s1, $zero
    jal GetTargetsCentre
     sh $v0, 0x10($s3)
    addu $a0, $s0, $zero
    lw $a1, 0x4($s3)
    lhu $a2, 0x12($s3)
    lui $a3, %hi(MoveActorTask)
    addiu $a3, $a3, %lo(MoveActorTask)
    sw $s1, 0x14($sp)
    lhu $v0, 0x16($s3)
    lhu $v1, 0x1A($s3)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 15
    sll $v1, $v1, 16
    sh $v0, 0x16($s3)
    lhu $v0, 0x10($s3)
    sra $v1, $v1, 15
    j .L800CA9F4
     sh $v1, 0x1A($s3)
.L800CA270:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xA4
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    j .L800CD208
     nop
.L800CA2F4:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $s0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lw $a1, 0x4($s3)
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    jal ReadScriptWord
     sw $v0, %lo(D_1F800000)($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x0($s7)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lw $t2, 0x30($sp)
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    sw $v0, 0x0($t2)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lui $a2, 0x1F80
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    ori $a2, $a2, 0x18
    sw $v0, 0x0($a2)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lui $a1, 0x1F80
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    ori $a1, $a1, 0x1C
    sw $v0, 0x0($a1)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lui $a3, 0x1F80
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    ori $a3, $a3, 0xC
    sw $v0, 0x0($a3)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lbu $v1, 0x0($t2)
    addu $a0, $a0, $v0
    sll $v1, $v1, 10
    lbu $v0, 0x0($a2)
    lbu $t0, 0x0($a0)
    sll $v0, $v0, 5
    or $v1, $v1, $v0
    lbu $v0, 0x0($a1)
    lui $at, %hi(D_1F800010)
    sw $t0, %lo(D_1F800010)($at)
    or $a2, $v1, $v0
    lui $at, %hi(D_1F800014)
    sw $a2, %lo(D_1F800014)($at)
    lw $a1, %lo(D_1F800000)($s6)
    ori $v0, $zero, 0xFF
    bne $a1, $v0, .L800CA4E8
     nop
    lui $a0, %hi(D_80151A24)
    addiu $a0, $a0, %lo(D_80151A24)
    lw $a1, 0x0($s7)
    lw $a3, 0x0($a3)
    j .L800CA514
     addu $a0, $s0, $a0
.L800CA4E8:
    lui $t2, %hi(actor_part_nodes)
    addiu $t2, $t2, %lo(actor_part_nodes)
    addu $v0, $s0, $t2
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    lw $a1, 0x0($s7)
    lw $a3, 0x0($a3)
    addu $a0, $v0, $a0
.L800CA514:
    jal StartWeaponTrail
     sw $t0, 0x10($sp)
    j .L800CD208
     nop
.L800CA524:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    lw $a1, 0x4($s3)
    addu $a0, $s0, $zero
    jal ReadScriptWord
     sh $v0, 0x12($s3)
    sll $v0, $v0, 16
    lw $a1, 0x4($s3)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $t1, 0x1F80
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a3, %hi(RiseThenMoveActorTask)
    addiu $a3, $a3, %lo(RiseThenMoveActorTask)
    j .L800CA67C
     ori $t1, $t1, 0xC
.L800CA5D4:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    lw $a1, 0x4($s3)
    addu $a0, $s0, $zero
    jal ReadScriptWord
     sh $v0, 0x12($s3)
    sll $v0, $v0, 16
    lw $a1, 0x4($s3)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $t1, 0x1F80
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    ori $t1, $t1, 0xC
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a3, %hi(MoveThenDropActorTask)
    addiu $a3, $a3, %lo(MoveThenDropActorTask)
.L800CA67C:
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $t0, 0x0($at)
    addu $a0, $s0, $zero
    addiu $v0, $t0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $a1, 0x4($s3)
    lw $v0, 0x4($s3)
    lhu $a2, 0x12($s3)
    addu $t0, $t0, $v0
    sll $a2, $a2, 16
    lbu $v0, 0x0($t0)
    lui $t0, %hi(attackedActor)
    lbu $t0, %lo(attackedActor)($t0)
    sra $a2, $a2, 16
    sll $v1, $t0, 1
    addu $v1, $v1, $t0
    sw $v0, 0x0($t1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $t0
    sll $v0, $v0, 2
    lui $t0, %hi(D_80151A4C)
    addiu $t0, $t0, %lo(D_80151A4C)
    lhu $v1, 0x0($t1)
    addu $v0, $v0, $t0
    sw $v0, 0x14($sp)
    sh $v1, 0x10($s3)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
.L800CA710:
    jal StartActorMoveToTarget
     sw $v1, 0x10($sp)
    j .L800CD208
     nop
.L800CA720:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    bne $v0, $zero, .L800CA7BC
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x4
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L800CD208
     nop
.L800CA7BC:
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFB
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L800CD208
     nop
.L800CA7EC:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lui $a1, 0x1F80
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    ori $a1, $a1, 0xC
    sw $v0, 0x0($a1)
    addiu $v0, $a0, -0x4
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($a1)
    sll $v1, $v1, 2
    addiu $v0, $v0, 0x3
    lui $at, %hi(picture_enemies)
    addiu $at, $at, %lo(picture_enemies)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal LoadEnemyActorData
     nop
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    j .L800CD208
     nop
.L800CA8AC:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sh $v0, 0x12($s3)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v1, 0x0($a0)
    nop
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    bltz $v1, .L800CA940
     slti $v0, $v1, 0x4
    bne $v0, $zero, .L800CA93C
     ori $v0, $zero, 0x5
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L800CA940
     ori $v0, $zero, 0x8
.L800CA93C:
    sh $v0, 0x10($s3)
.L800CA940:
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    bne $v0, $zero, .L800CA9C0
     addiu $s0, $s3, 0x16
    sra $a0, $s5, 16
    lui $a3, %hi(HopActorTask)
    addiu $a3, $a3, %lo(HopActorTask)
    lhu $a2, 0x12($s3)
    lw $a1, 0x4($s3)
    lhu $v0, 0x10($s3)
    lui $t0, %hi(attackedActor)
    lbu $t0, %lo(attackedActor)($t0)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $t0, 1
    addu $v1, $v1, $t0
    sw $v0, 0x10($sp)
.L800CA990:
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $t0
    sll $v0, $v0, 2
    lui $v1, %hi(D_80151A4C)
    addiu $v1, $v1, %lo(D_80151A4C)
    addu $v0, $v0, $v1
    jal StartActorMoveToTarget
     sw $v0, 0x14($sp)
    j .L800CD208
     nop
.L800CA9C0:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsCentre
     addu $a1, $s0, $zero
    sra $a0, $s5, 16
    lw $a1, 0x4($s3)
    lhu $a2, 0x12($s3)
    lui $a3, %hi(HopActorTask)
    addiu $a3, $a3, %lo(HopActorTask)
.L800CA9E4:
    sw $s0, 0x14($sp)
    lhu $v0, 0x10($s3)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
.L800CA9F4:
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal StartActorMoveToTarget
     sw $v0, 0x10($sp)
    j .L800CD208
     nop
.L800CAA0C:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_80151921)
    addiu $at, $at, %lo(D_80151921)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800CD208
     addiu $v0, $v0, -0x1
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    addu $v1, $a0, $t2
    sb $v0, 0x3D($v1)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x3C($v1)
    j .L800CD3CC
     sb $zero, 0x0($s3)
.L800CAA7C:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(D_80151921)
    addiu $at, $at, %lo(D_80151921)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800CD208
     nop
.L800CAAF0:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lui $v1, %hi(actorFadeFrames)
    lbu $v1, %lo(actorFadeFrames)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151921)
    addiu $at, $at, %lo(D_80151921)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800CD208
     nop
.L800CAB30:
    jal ReturnActorToStartPlace
     andi $a0, $fp, 0xFF
    j .L800CD208
     nop
.L800CAB40:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(ShowHitNumberTask)
    addiu $a0, $a0, %lo(ShowHitNumberTask)
    jal StartEffectTask
     sw $v0, %lo(D_1F800000)($s6)
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    sw $v0, 0x0($s7)
    lui $v1, %hi(singleTargetActor)
    lbu $v1, %lo(singleTargetActor)($v1)
    sll $v0, $v0, 5
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal FindActionTarget
     nop
    sll $v0, $v0, 16
    sra $s2, $v0, 16
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v1, $v1, 2
    lw $a0, 0x0($s7)
    lui $at, %hi(pendingHits)
    addiu $at, $at, %lo(pendingHits)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    sll $a0, $a0, 5
    lui $at, %hi(D_80162982)
    addiu $at, $at, %lo(D_80162982)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F99EE)
    addiu $at, $at, %lo(D_800F99EE)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80162986)
    addiu $at, $at, %lo(D_80162986)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F99F4)
    addiu $at, $at, %lo(D_800F99F4)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F99F6)
    addiu $at, $at, %lo(D_800F99F6)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80162991)
    addiu $at, $at, %lo(D_80162991)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lw $v0, 0x0($s7)
    lhu $v1, %lo(D_1F800000)($s6)
    sll $v0, $v0, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800CACA4:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(hitTaskSilent)
    sb $zero, %lo(hitTaskSilent)($at)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $a1, 0x0($a0)
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $at, %hi(D_1F800000)
    sw $a1, %lo(D_1F800000)($at)
    jal StartHitMessages
     ori $a2, $zero, 0x1
    j .L800CD208
     nop
.L800CAD24:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(hitTaskSilent)
    sb $zero, %lo(hitTaskSilent)($at)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sw $v0, %lo(D_1F800000)($s6)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $a1, 0x0($a0)
    lw $a0, %lo(D_1F800000)($s6)
    lui $at, %hi(D_1F800004)
    sw $a1, %lo(D_1F800004)($at)
    jal StartHitListMessages
     nop
    j .L800CD208
     nop
.L800CADE0:
    ori $v0, $zero, 0x1
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(hitTaskSilent)
    sb $v0, %lo(hitTaskSilent)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    lbu $a0, 0x0($a0)
    sll $v0, $v0, 4
    lui $at, %hi(D_1F800000)
    sw $a0, %lo(D_1F800000)($at)
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800CAEAC
     ori $v0, $zero, 0x8
    bne $a0, $v0, .L800CAEAC
     nop
    lui $v0, %hi(singleTargetActor)
    lbu $v0, %lo(singleTargetActor)($v0)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_801636C0)
    addiu $at, $at, %lo(D_801636C0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x800
    bne $v0, $zero, .L800CD208
     nop
.L800CAEAC:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(D_1F800000)
    lw $a1, %lo(D_1F800000)($a1)
    jal StartHitMessages
     ori $a2, $zero, 0x1
    j .L800CD208
     nop
.L800CAECC:
    lui $v0, %hi(oneHitOfSeveral)
    lbu $v0, %lo(oneHitOfSeveral)($v0)
    nop
    bne $v0, $zero, .L800CAEF8
     sra $a0, $s5, 16
    lui $v0, %hi(deathTargets)
    lh $v0, %lo(deathTargets)($v0)
    nop
    srav $v0, $v0, $a0
    j .L800CAF24
     andi $v0, $v0, 0x1
.L800CAEF8:
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x10
.L800CAF24:
    beq $v0, $zero, .L800CD208
     nop
.L800CAF2C:
    jal StartActorDeathVanish
     ori $a1, $zero, 0x1
    j .L800CD208
     nop
.L800CAF3C:
    sra $a0, $s5, 16
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L800CD208
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a0, $v0, 2
    ori $a1, $zero, 0xCD
.L800CAF68:
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L800CAF68
     nop
    j .L800CD208
     nop
.L800CAFB4:
    sra $a0, $s5, 16
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800CD208
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a0, $v0, 2
    ori $a1, $zero, 0xB2
.L800CB008:
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L800CB008
     nop
    j .L800CD208
     nop
.L800CB054:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sw $v0, %lo(D_1F800000)($s6)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sw $v0, 0x0($s7)
    lw $v1, %lo(D_1F800000)($s6)
    lbu $v0, 0x0($s7)
    nop
    lui $at, %hi(script_switches)
    addiu $at, $at, %lo(script_switches)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    jal UpdateScriptGaugeHold
     nop
    j .L800CD208
     nop
.L800CB120:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    addu $a0, $v0, $zero
    ori $a1, $zero, 0xC9
.L800CB158:
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L800CB158
     nop
    j .L800CD208
     nop
.L800CB1A4:
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    nop
    beq $v0, $zero, .L800CD208
     sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    addu $a0, $v0, $zero
    ori $a1, $zero, 0xC9
.L800CB1EC:
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L800CB1EC
     nop
    j .L800CD208
     nop
.L800CB238:
    sra $v1, $s5, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v1
    sll $s0, $s0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    jal rsin
     sw $a0, %lo(D_1F800000)($s6)
    sll $v1, $v0, 7
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a0, %lo(D_1F800000)($s6)
    jal rcos
     nop
    sll $v1, $v0, 7
    addu $v1, $v1, $v0
    j .L800CB414
     sll $v1, $v1, 2
.L800CB2C0:
    sra $v1, $s5, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v1
    sll $s0, $s0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    nop
    addiu $a0, $a0, 0x800
    jal rsin
     sw $a0, %lo(D_1F800000)($s6)
    sll $v1, $v0, 7
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a0, %lo(D_1F800000)($s6)
    jal rcos
     nop
    sll $v1, $v0, 7
    addu $v1, $v1, $v0
    j .L800CB414
     sll $v1, $v1, 2
.L800CB350:
    sra $v1, $s5, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v1
    sll $s0, $s0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    j .L800CB3C0
     nop
.L800CB388:
    sra $v1, $s5, 16
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $v1
    sll $s0, $s0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    nop
    addiu $a0, $a0, 0x800
.L800CB3C0:
    jal rsin
     sw $a0, %lo(D_1F800000)($s6)
    sll $v1, $v0, 7
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a0, %lo(D_1F800000)($s6)
    jal rcos
     nop
    sll $v1, $v0, 7
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
.L800CB414:
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    j .L800CD208
     nop
.L800CB444:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sw $v0, %lo(D_1F800000)($s6)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(StartHitMarkAfterDelayTask)
    addiu $a0, $a0, %lo(StartHitMarkAfterDelayTask)
    jal StartDrawTask
     sw $v0, 0x0($s7)
    sh $v0, 0xA($s3)
    sll $v0, $v0, 16
    lhu $v1, %lo(D_1F800000)($s6)
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0xA($s3)
    lhu $v1, 0x0($s7)
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F6)
    addiu $at, $at, %lo(D_801621F6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0xA($s3)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $v0
    sh $fp, 0x0($at)
    j .L800CD208
     nop
.L800CB554:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    nop
    addiu $v1, $a2, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    lw $a1, 0x4($s3)
    addu $a2, $a2, $v0
    lbu $v0, 0x0($a2)
    jal ReadScriptWord
     sw $v0, %lo(D_1F800000)($s6)
    lui $a0, %hi(PlaySoundAfterDelayTask)
    addiu $a0, $a0, %lo(PlaySoundAfterDelayTask)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal StartDrawTask
     sw $v0, 0x0($s7)
    sh $v0, 0xA($s3)
    sll $v0, $v0, 16
    lhu $v1, %lo(D_1F800000)($s6)
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0xA($s3)
    lhu $v1, 0x0($s7)
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F6)
    addiu $at, $at, %lo(D_801621F6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800CB614:
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    lw $t2, 0x38($sp)
    nop
    bne $t2, $a0, .L800CB660
     sll $v1, $a0, 1
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    beq $v0, $zero, .L800CD360
     nop
    lw $t2, 0x40($sp)
    nop
    sll $v0, $t2, 5
    subu $v0, $v0, $t2
    lw $t2, 0x38($sp)
    sll $v0, $v0, 3
    j .L800CB6C0
     subu $v0, $v0, $t2
.L800CB660:
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800CB6A8
     sra $a0, $s5, 16
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    beq $v0, $zero, .L800CD35C
     nop
.L800CB6A8:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
.L800CB6C0:
    sll $v0, $v0, 2
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $t2
    addiu $v1, $v1, -0x1
    j .L800CD3CC
     sb $v1, 0x3C($v0)
.L800CB6EC:
    sra $a0, $s5, 16
    sll $a1, $a0, 3
    subu $a1, $a1, $a0
    sll $a1, $a1, 2
    addu $a1, $a1, $a0
    sll $a1, $a1, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFFFB
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFFF7
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    sll $v0, $a0, 4
    lui $at, %hi(D_801636B9)
    addiu $at, $at, %lo(D_801636B9)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(actorIdleAnimations)
    addiu $at, $at, %lo(actorIdleAnimations)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $at, %hi(actorIdleAnimations)
    addiu $at, $at, %lo(actorIdleAnimations)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800CB7D0:
    lw $t2, 0x18($sp)
    sll $v0, $v0, 2
    addu $v0, $v0, $t2
    lw $v0, 0x0($v0)
    jal RestartActorScript
     sw $v0, 0x4($s3)
    j .L800CD208
     nop
.L800CB7F0:
    sra $a1, $s5, 16
    sll $a0, $a1, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    addu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFFFB
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    andi $v0, $v0, 0xFFF7
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $t2
    addiu $v0, $v0, -0x1
    j .L800CD3CC
     sb $v0, 0x3C($v1)
.L800CB8AC:
    lui $v1, %hi(attackedActor)
    lbu $v1, %lo(attackedActor)($v1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    sra $a0, $s5, 16
    ori $v1, $v1, 0x1
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    nop
    addiu $v0, $a2, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    lui $t2, %hi(actor_part_nodes)
    addiu $t2, $t2, %lo(actor_part_nodes)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $a0
    sll $a1, $a1, 2
    addiu $v0, $t2, -0x34
    lw $a0, 0x4($s3)
    addu $a1, $a1, $v0
    addu $a2, $a2, $a0
    lbu $v0, 0x0($a2)
    addu $v1, $v1, $t2
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal SetMatrixParent
     addu $a0, $v1, $a0
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v0, $t2, $v1
    sh $zero, 0x162($v0)
    sh $zero, 0x160($v0)
    sh $zero, 0x16C($v0)
    sh $zero, 0x16A($v0)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    ori $a0, $a0, 0x10
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    j .L800CD208
     nop
.L800CBA30:
    lui $v1, %hi(attackedActor)
    lbu $v1, %lo(attackedActor)($v1)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    sra $a0, $s5, 16
    ori $v1, $v1, 0x1
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    nop
    addiu $v0, $a2, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    lui $t2, %hi(actor_part_nodes)
    addiu $t2, $t2, %lo(actor_part_nodes)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $a0
    sll $a1, $a1, 2
    addiu $v0, $t2, -0x34
    lw $a0, 0x4($s3)
    addu $a1, $a1, $v0
    addu $a2, $a2, $a0
    lbu $v0, 0x0($a2)
    addu $v1, $v1, $t2
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal SetMatrixParent
     addu $a0, $v1, $a0
    lui $a0, %hi(attackedActor)
    lbu $a0, %lo(attackedActor)($a0)
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v0, $t2, $v1
    sh $zero, 0x164($v0)
    sh $zero, 0x162($v0)
    sh $zero, 0x160($v0)
    sh $zero, 0x16C($v0)
    sh $zero, 0x16A($v0)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    ori $v0, $v0, 0x10
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800CD208
     nop
.L800CBBA4:
    lui $a2, %hi(attackedActor)
    lbu $a2, %lo(attackedActor)($a2)
    lui $a0, %hi(stagePartMatrices)
    addiu $a0, $a0, %lo(stagePartMatrices)
    sll $v1, $a2, 3
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $a1, $v0, 5
    subu $a1, $a1, $v0
    sll $a1, $a1, 3
    subu $a1, $a1, $a2
    sll $a1, $a1, 2
    lui $a2, %hi(D_80151A24)
    addiu $a2, $a2, %lo(D_80151A24)
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFFFE
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal SetMatrixParent
     addu $a1, $a1, $a2
    lui $v1, %hi(attackedActor)
    lbu $v1, %lo(attackedActor)($v1)
    nop
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v0, $a0, 5
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $a0, $a0, 1
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80163C82)
    addiu $at, $at, %lo(D_80163C82)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addu $v1, $t2, $v0
    sh $zero, 0x164($v1)
    sh $zero, 0x162($v1)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    andi $v1, $v1, 0xEF
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800CD208
     nop
.L800CBCFC:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v1, 0x0($a0)
    nop
    sltiu $v0, $v1, 0x7
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    beq $v0, $zero, .L800CD208
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0AC8)
    addiu $at, $at, %lo(D_800A0AC8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CBD88:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B00B0
     nop
    j .L800CD208
     nop
.L800CBDA8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B00D0
     nop
    j .L800CD208
     nop
.L800CBDC8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B00F0
     nop
    j .L800CD208
     nop
.L800CBDE8:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0110
     nop
    j .L800CD208
     nop
.L800CBE08:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0130
     nop
    j .L800CD208
     nop
.L800CBE28:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0150
     nop
    j .L800CD208
     nop
.L800CBE48:
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    jal func_801B0170
     nop
    j .L800CD208
     nop
.L800CBE68:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $a0, 0x0($a0)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_80151907)
    addiu $at, $at, %lo(D_80151907)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    j .L800CD208
     nop
.L800CBEEC:
    sra $s0, $s5, 16
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sh $v0, 0xA($s3)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    addu $a0, $s0, $zero
    jal GetMemberBattleRecord
     sh $v0, 0xC($s3)
    addu $a1, $s0, $zero
    sll $v1, $a1, 6
    lui $a2, %hi(actorWeapons)
    addiu $a2, $a2, %lo(actorWeapons)
    addu $a2, $v1, $a2
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    lbu $v0, 0x411($v0)
    lhu $v1, 0xA($s3)
    andi $v0, $v0, 0xF
    sll $v0, $v0, 1
    sll $v1, $v1, 16
    lui $at, %hi(gunFlashDistances)
    addiu $at, $at, %lo(gunFlashDistances)
    addu $at, $at, $v0
    lhu $t0, 0x0($at)
    lhu $v0, 0xC($s3)
    sra $v1, $v1, 16
    sw $v1, 0x10($sp)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a3, $t0, 16
    sra $a3, $a3, 16
    sw $v0, 0x14($sp)
    jal StartMachineGun
     sh $t0, 0xE($s3)
    j .L800CD208
     nop
.L800CC000:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lw $a1, 0x4($s3)
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    jal ReadScriptWord
     sh $v0, 0xA($s3)
    sll $v0, $v0, 16
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    sra $v0, $v0, 16
    mult $v0, $v1
    lui $v0, %hi(D_801518FE)
    addiu $v0, $v0, %lo(D_801518FE)
    lhu $v1, 0xA($s3)
    addu $s0, $s0, $v0
    sll $v1, $v1, 16
    sra $v1, $v1, 15
    addu $v1, $v1, $s0
    mflo $v0
    sra $v0, $v0, 12
    j .L800CD208
     sh $v0, 0x0($v1)
.L800CC0A8:
    sra $a1, $s5, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sh $v0, 0xA($s3)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    nop
    addiu $v0, $a3, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    lw $v0, 0x4($s3)
    lhu $a2, 0xA($s3)
    addu $a3, $a3, $v0
    sll $a2, $a2, 16
    lbu $v0, 0x0($a3)
    sra $a2, $a2, 16
    addu $a3, $v0, $zero
    jal StartFirstMachineGun
     sh $v0, 0xC($s3)
    j .L800CD208
     nop
.L800CC164:
    sra $a1, $s5, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sh $v0, 0xA($s3)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    nop
    addiu $v0, $a3, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    lw $v0, 0x4($s3)
    lhu $a2, 0xA($s3)
    addu $a3, $a3, $v0
    sll $a2, $a2, 16
    lbu $v0, 0x0($a3)
    sra $a2, $a2, 16
    addu $a3, $v0, $zero
    jal StartSecondMachineGun
     sh $v0, 0xC($s3)
    j .L800CD208
     nop
.L800CC220:
    sra $s1, $s5, 16
    sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lw $a1, 0x4($s3)
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    addu $a0, $s1, $zero
    jal ReadScriptWord
     sh $v0, 0x10($s3)
    sh $v0, 0xE($s3)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    addu $a1, $s1, $zero
    sh $v0, 0xA($s3)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    lui $t2, %hi(actor_part_numbers)
    addiu $t2, $t2, %lo(actor_part_numbers)
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    lw $v0, 0x4($s3)
    lhu $a3, 0xE($s3)
    lhu $a2, 0x10($s3)
    addu $v1, $v1, $v0
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lbu $v0, 0x0($v1)
    addu $v1, $s0, $t2
    addu $v1, $v1, $a2
    lui $t2, %hi(actor_part_nodes)
    addiu $t2, $t2, %lo(actor_part_nodes)
    addu $s0, $s0, $t2
    sh $v0, 0xC($s3)
    lhu $v0, 0xA($s3)
    lbu $v1, 0x0($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a2, $v1, 1
    addu $a2, $a2, $v1
    sll $a2, $a2, 2
    addu $a2, $a2, $v1
    sll $a2, $a2, 2
    sw $v0, 0x10($sp)
    lhu $v0, 0xC($s3)
    j .L800CC448
     addu $a2, $s0, $a2
.L800CC36C:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    sh $v0, 0xE($s3)
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    addu $a1, $s0, $zero
    sh $v0, 0xA($s3)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $t0, 0x0($at)
    lui $a2, %hi(actorWeapons)
    addiu $a2, $a2, %lo(actorWeapons)
    addiu $v0, $t0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    sll $v0, $a1, 6
    addu $a2, $v0, $a2
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    lw $v0, 0x4($s3)
    lhu $a3, 0xE($s3)
    lhu $v1, 0xA($s3)
    addu $t0, $t0, $v0
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    lbu $v0, 0x0($t0)
    sll $v1, $v1, 16
    sh $v0, 0xC($s3)
    lhu $v0, 0xC($s3)
    sra $v1, $v1, 16
    sw $v1, 0x10($sp)
.L800CC448:
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal StartMachineGun
     sw $v0, 0x14($sp)
    j .L800CD208
     nop
.L800CC460:
    jal StartFootDust
     sra $a0, $s5, 16
    j .L800CD208
     nop
.L800CC470:
    sra $s0, $s5, 16
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     addu $a0, $s0, $zero
    lw $a1, 0x4($s3)
    addu $a0, $s0, $zero
    jal ReadScriptWord
     sh $v0, 0x16($s3)
    lw $a1, 0x4($s3)
    addu $a0, $s0, $zero
    jal ReadScriptWord
     sh $v0, 0x18($s3)
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sh $v0, 0x1A($s3)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    lw $a1, 0x4($s3)
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    addu $a0, $s0, $zero
    jal ReadScriptWord
     sh $v0, 0xA($s3)
    lw $a1, 0x4($s3)
    addu $a0, $s0, $zero
    jal ReadScriptWord
     sh $v0, 0xC($s3)
    addu $a0, $s0, $zero
    addiu $a1, $s3, 0x16
    sh $v0, 0xE($s3)
    sll $v0, $v0, 16
    lhu $a2, 0xA($s3)
    sra $v0, $v0, 16
    sw $v0, 0x10($sp)
    lhu $a3, 0xC($s3)
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    sll $a3, $a3, 16
    jal StartActorDustPuff
     sra $a3, $a3, 16
    j .L800CD208
     nop
.L800CC550:
    lui $a0, %hi(StartCommandAuraTask)
    addiu $a0, $a0, %lo(StartCommandAuraTask)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    ori $v1, $zero, 0x2
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x1F0
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800CC594:
    lui $a0, %hi(StartCommandAuraTask)
    addiu $a0, $a0, %lo(StartCommandAuraTask)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    ori $v1, $zero, 0x3
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x1E9
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800CC5D8:
    lui $a0, %hi(StartCommandAuraTask)
    addiu $a0, $a0, %lo(StartCommandAuraTask)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    ori $v1, $zero, 0xD
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800CC618:
    lui $a0, %hi(StartCommandAuraTask)
    addiu $a0, $a0, %lo(StartCommandAuraTask)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    ori $v1, $zero, 0x1
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0x24
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800CC65C:
    sra $a1, $s5, 16
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x15($s3)
    ori $v0, $zero, 0x7
    beq $a1, $v0, .L800CC718
     slti $v0, $a1, 0x8
    beq $v0, $zero, .L800CC6E0
     ori $v0, $zero, 0x6
    beq $a1, $v0, .L800CC6FC
     nop
    j .L800CC768
     nop
.L800CC6E0:
    ori $v0, $zero, 0x8
    beq $a1, $v0, .L800CC738
     ori $v0, $zero, 0x9
    beq $a1, $v0, .L800CC750
     ori $v0, $zero, 0x1
    j .L800CC768
     nop
.L800CC6FC:
    lbu $v0, 0x15($s3)
    lui $at, %hi(D_1F800000)
    sw $zero, %lo(D_1F800000)($at)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    j .L800CC768
     nop
.L800CC718:
    lbu $v0, 0x15($s3)
    lui $at, %hi(D_1F800000)
    sw $zero, %lo(D_1F800000)($at)
    addiu $v0, $v0, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    j .L800CC768
     nop
.L800CC738:
    lbu $v1, 0x15($s3)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    j .L800CC760
     nop
.L800CC750:
    lbu $v1, 0x15($s3)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    addiu $v1, $v1, 0x8
.L800CC760:
    lui $at, %hi(D_1F800004)
    sw $v1, %lo(D_1F800004)($at)
.L800CC768:
    lw $a1, 0x4($s3)
    jal ReadScriptWord
     sra $a0, $s5, 16
    lui $a1, %hi(first_enemy_kept_palettes)
    addiu $a1, $a1, %lo(first_enemy_kept_palettes)
    lui $v1, %hi(D_1F800000)
    lw $v1, %lo(D_1F800000)($v1)
    lui $a0, %hi(D_1F800004)
    lw $a0, %lo(D_1F800004)($a0)
    sll $v1, $v1, 5
    addu $v1, $v1, $a1
    sll $a0, $a0, 1
    addu $a0, $a0, $v1
    j .L800CD208
     sh $v0, 0x0($a0)
.L800CC7A4:
    ori $v0, $zero, 0x1
    lui $at, %hi(keepAttackerTurned)
    sb $v0, %lo(keepAttackerTurned)($at)
    j .L800CD208
     nop
.L800CC7B8:
    lui $at, %hi(keepAttackerTurned)
    sb $zero, %lo(keepAttackerTurned)($at)
    j .L800CD208
     nop
.L800CC7C8:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(actorFadeFrames)
    sb $v0, %lo(actorFadeFrames)($at)
    j .L800CD208
     nop
.L800CC834:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x2
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800CD208
     nop
.L800CC884:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x4
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800CD208
     nop
.L800CC8D4:
    jal PreloadActionEffect
     andi $a0, $fp, 0xFF
    j .L800CD208
     nop
.L800CC8E4:
    sra $a1, $s5, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    sll $v1, $a1, 4
    ori $v0, $v0, 0x20
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    lui $at, %hi(D_801636C0)
    addiu $at, $at, %lo(D_801636C0)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    sll $v0, $v0, 2
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lui $at, %hi(D_801518FC)
    addiu $at, $at, %lo(D_801518FC)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    addu $v1, $v0, $zero
    sh $v0, 0xA($s3)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L800CCA48
     lui $a2, 0x801B
    jal GetMemberBattleRecord
     addu $a0, $a1, $zero
    lbu $v0, 0x411($v0)
    nop
    andi $v0, $v0, 0xF0
    andi $v0, $v0, 0xFF
    addu $v1, $v0, $zero
    sh $v0, 0xC($s3)
    ori $v0, $zero, 0x10
    beq $v1, $v0, .L800CCA14
     slti $v0, $v1, 0x11
    bne $v0, $zero, .L800CCA18
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0x20
    beq $v1, $v0, .L800CCA18
     ori $v0, $zero, 0x6
    j .L800CCA18
     ori $v0, $zero, 0x4
.L800CCA14:
    ori $v0, $zero, 0x5
.L800CCA18:
    sh $v0, 0xE($s3)
    lhu $v0, 0xE($s3)
    lui $a1, %hi(formFiles)
    addiu $a1, $a1, %lo(formFiles)
    sll $v0, $v0, 16
    sra $v0, $v0, 13
    addu $v1, $v0, $a1
    addu $a1, $a1, $v0
    lw $a0, 0x0($v1)
    lw $a1, 0x4($a1)
    j .L800CCA64
     lui $a2, 0x801B
.L800CCA48:
    lui $v0, %hi(formFiles)
    addiu $v0, $v0, %lo(formFiles)
    sll $a1, $v1, 3
    addu $v1, $a1, $v0
    addu $v0, $v0, $a1
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
.L800CCA64:
    jal DiscReadPacked
     addu $a3, $zero, $zero
    j .L800CD208
     nop
.L800CCA74:
    sra $s0, $s5, 16
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    sll $s1, $s0, 2
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    lui $v1, %hi(partyModelMemory)
    addiu $v1, $v1, %lo(partyModelMemory)
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    addu $a0, $s0, $zero
    sh $v0, 0xE($s3)
    lui $v0, %hi(loadedModels)
    addiu $v0, $v0, %lo(loadedModels)
    addu $s1, $s1, $v0
    sll $v0, $s0, 4
    subu $v0, $v0, $s0
    sll $v0, $v0, 12
    addu $v0, $v0, $v1
    jal FinishPartyModel
     sw $v0, 0x0($s1)
    jal ReadMemberWeaponModel
     addu $a0, $s0, $zero
    lw $v1, 0x0($s1)
    nop
    lw $v0, 0x8($v1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x8($v1)
    lw $v0, 0x0($s1)
    addu $s2, $zero, $zero
    lw $a0, 0x8($v0)
.L800CCB28:
    lw $v1, 0x0($s1)
    lw $v0, 0x68($a0)
    lw $v1, 0x8($v1)
    addiu $s2, $s2, 0x1
    addu $v0, $v0, $v1
    sw $v0, 0x68($a0)
    slti $v0, $s2, 0x4A
    bne $v0, $zero, .L800CCB28
     addiu $a0, $a0, 0x4
    jal LoadPlayerActorData
     andi $a0, $fp, 0xFF
    ori $a0, $zero, 0x2D9
    sra $a1, $s5, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    lhu $a3, 0xE($s3)
    addu $v0, $v1, $t2
    sh $a3, 0x2($v0)
    sll $v0, $a1, 4
    lui $at, %hi(D_801636B9)
    addiu $at, $at, %lo(D_801636B9)
    addu $at, $at, $v0
    sb $a3, 0x0($at)
    lui $at, %hi(actorIdleAnimations)
    addiu $at, $at, %lo(actorIdleAnimations)
    addu $at, $at, $a1
    sb $a3, 0x0($at)
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    lbu $a3, 0x0($at)
    ori $v0, $v0, 0x5
    andi $a3, $a3, 0xFD
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v1
    sb $a3, 0x0($at)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    j .L800CD3CC
     nop
.L800CCC08:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(StartActionEffectTask)
    addiu $a0, $a0, %lo(StartActionEffectTask)
    jal StartDrawTask
     sh $v0, 0xA($s3)
    sh $v0, 0xC($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F6)
    addiu $at, $at, %lo(D_801621F6)
    addu $at, $at, $v0
    sh $fp, 0x0($at)
    lhu $v0, 0xC($s3)
    lhu $v1, 0xA($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800CCCB4:
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    nop
    bne $v0, $zero, .L800CCCD8
     sra $a0, $s5, 16
    jal StartActionEffect
     andi $a0, $fp, 0xFF
    j .L800CD208
     nop
.L800CCCD8:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $t2
    addiu $v1, $v1, -0x1
    j .L800CD204
     sb $v1, 0x3C($v0)
.L800CCD1C:
    sra $a0, $s5, 16
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    nop
    addiu $v0, $a1, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a1, $a1, $v0
    lbu $v0, 0x0($a1)
    nop
    sw $v0, %lo(D_1F800000)($s6)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    nop
    addiu $v0, $a2, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    lbu $a1, %lo(D_1F800000)($s6)
    addu $a2, $a2, $v0
    lbu $v0, 0x0($a2)
    nop
    sw $v0, 0x0($s7)
    lbu $a2, 0x0($s7)
    jal StartActorVanish
     nop
    j .L800CD208
     nop
.L800CCDD0:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    addiu $v1, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $a0, %hi(ShowActionNameTask)
    addiu $a0, $a0, %lo(ShowActionNameTask)
    jal StartEffectTask
     sw $v0, %lo(D_1F800000)($s6)
    jal GetMessageFrames
     sb $v0, 0x14($s3)
    lbu $v1, 0x14($s3)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lbu $v0, 0x14($s3)
    lhu $v1, %lo(D_1F800000)($s6)
    sll $v0, $v0, 5
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CD208
     nop
.L800CCE80:
    lui $a0, %hi(ShowActionNameTask)
    addiu $a0, $a0, %lo(ShowActionNameTask)
    jal StartEffectTask
     nop
    jal GetMessageFrames
     sb $v0, 0x14($s3)
    lbu $v1, 0x14($s3)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lbu $v0, 0x14($s3)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    j .L800CD208
     nop
.L800CCED8:
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    nop
    bne $v0, $zero, .L800CCEFC
     sra $a0, $s5, 16
    jal StartItemEffect
     andi $a0, $fp, 0xFF
    j .L800CD208
     nop
.L800CCEFC:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $t2, %hi(battleModels)
    addiu $t2, $t2, %lo(battleModels)
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    addu $v0, $v0, $t2
    addiu $v1, $v1, -0x1
    j .L800CD204
     sb $v1, 0x3C($v0)
.L800CCF40:
    lui $at, %hi(camera_scripts_halted)
    sb $zero, %lo(camera_scripts_halted)($at)
    j .L800CD208
     nop
.L800CCF50:
    sra $a1, $s5, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $at, %hi(D_80151958)
    addiu $at, $at, %lo(D_80151958)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_801518F2)
    addiu $at, $at, %lo(D_801518F2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a1, 6
    lui $at, %hi(actor_weapons)
    addiu $at, $at, %lo(actor_weapons)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800CD204
     addu $s1, $s5, $zero
    beq $v0, $zero, .L800CD204
     addu $s2, $zero, $zero
    sra $s0, $s1, 16
.L800CD018:
    lw $a1, 0x20($sp)
    lw $a2, 0x28($sp)
    jal ActorMovementStep
     addu $a0, $s0, $zero
    sll $v0, $s0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800CD018
     sra $s0, $s1, 16
    j .L800CD208
     sb $zero, 0x0($s3)
.L800CD064:
    lui $a0, %hi(HoldCameraScriptsTask)
    addiu $a0, $a0, %lo(HoldCameraScriptsTask)
    jal StartDrawTask
     addu $s1, $s5, $zero
    sra $a1, $s5, 16
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151920)
    addiu $at, $at, %lo(D_80151920)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v0, 0x4($s3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    lui $at, %hi(D_80151958)
    addiu $at, $at, %lo(D_80151958)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    lui $at, %hi(D_801518F2)
    addiu $at, $at, %lo(D_801518F2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a1, 6
    lui $at, %hi(actor_weapons)
    addiu $at, $at, %lo(actor_weapons)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800CD204
     nop
    beq $v0, $zero, .L800CD204
     addu $s2, $zero, $zero
    sra $s0, $s1, 16
.L800CD13C:
    lw $a1, 0x20($sp)
    lw $a2, 0x28($sp)
    jal ActorMovementStep
     addu $a0, $s0, $zero
    sll $v0, $s0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L800CD13C
     sra $s0, $s1, 16
    j .L800CD208
     sb $zero, 0x0($s3)
.L800CD188:
    sra $a0, $s5, 16
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lbu $v1, 0x1($s3)
    sll $v0, $v0, 2
    lui $at, %hi(D_80151958)
    addiu $at, $at, %lo(D_80151958)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $at, %hi(D_801518F2)
    addiu $at, $at, %lo(D_801518F2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    sll $a0, $a0, 6
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(actor_weapons)
    addiu $at, $at, %lo(actor_weapons)
    addu $at, $at, $a0
    sw $zero, 0x0($at)
.L800CD204:
    sb $zero, 0x0($s3)
.L800CD208:
    lbu $v0, 0x0($s3)
    nop
    bne $v0, $zero, .L800C7F08
     nop
.L800CD218:
    sll $v0, $fp, 16
.L800CD21C:
    sra $s0, $v0, 16
    sll $v0, $s0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $a0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800CD3CC
     sll $v1, $s0, 1
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addu $v1, $v1, $s0
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80151236)
    addiu $at, $at, %lo(D_80151236)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $a3, $v0, 2
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    lui $at, %hi(actorIdleAnimations)
    addiu $at, $at, %lo(actorIdleAnimations)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v1, $v0, .L800CD2CC
     ori $v0, $zero, 0x1
    lw $a1, 0x20($sp)
    lw $a2, 0x28($sp)
    j .L800CD3C4
     addu $a0, $s0, $zero
.L800CD2CC:
    lui $at, %hi(D_80151233)
    addiu $at, $at, %lo(D_80151233)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800CD314
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L800CD304
     addu $a0, $s0, $zero
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800CD334
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800CD39C
     sll $v0, $a0, 6
.L800CD304:
    lw $a1, 0x20($sp)
    lw $a2, 0x28($sp)
    j .L800CD3C4
     nop
.L800CD314:
    lw $a1, 0x20($sp)
    lw $a2, 0x28($sp)
    jal ActorMovementStep
     addu $a0, $s0, $zero
    lw $a1, 0x20($sp)
    lw $a2, 0x28($sp)
    j .L800CD3C4
     addu $a0, $s0, $zero
.L800CD334:
    lui $v0, %hi(battleFrameCounter)
    lbu $v0, %lo(battleFrameCounter)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800CD3CC
     addu $a0, $s0, $zero
    lw $a1, 0x20($sp)
    lw $a2, 0x28($sp)
    j .L800CD3C4
     nop
.L800CD35C:
    lw $t2, 0x38($sp)
.L800CD360:
    nop
    sll $v0, $t2, 1
    addu $v0, $v0, $t2
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $t2
    sll $v1, $v1, 2
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800CD3CC
     nop
.L800CD39C:
    lw $a1, 0x20($sp)
    lw $a2, 0x28($sp)
    lui $at, %hi(D_80151958)
    addiu $at, $at, %lo(D_80151958)
    addu $at, $at, $a3
    sw $zero, 0x0($at)
    lui $at, %hi(actor_weapons)
    addiu $at, $at, %lo(actor_weapons)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
.L800CD3C4:
    jal ActorMovementStep
     nop
.L800CD3CC:
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @table battle 800A0888 D_800A0888
.section .rodata.D_800A0888, "a", @progbits
.globl D_800A0888
D_800A0888:
    .word .L800C7D30
    .word .L800C7D40
    .word .L800C7D50
    .word .L800C7D60
    .word .L800C7D70
    .word .L800C7E48
    .word .L800C7D80
    .word .L800C7D90
    .word .L800C7DA0
    .word .L800C7DB0
    .word .L800C7DC0
    .word .L800C7DD0
    .word .L800C7E2C
    .word .L800C7E3C

# @table battle 800A08C0 D_800A08C0
.section .rodata.D_800A08C0, "a", @progbits
.globl D_800A08C0
D_800A08C0:
    .word .L800C84B0
    .word .L800C84A0
    .word .L800CC65C
    .word .L800C80C0
    .word .L800C84DC
    .word .L800C84F0
    .word .L800C8684
    .word .L800C88EC
    .word .L800CBEEC
    .word .L800CCD1C
    .word .L800CCDD0
    .word .L800C9760
    .word .L800C93B4
    .word .L800CC7A4
    .word .L800C8150
    .word .L800CBCFC
    .word .L800CB614
    .word .L800CC7B8
    .word .L800CB8AC
    .word .L800CAD24
    .word .L800CCA74
    .word .L800CA270
    .word .L800CC550
    .word .L800CC594
    .word .L800C9E60
    .word .L800CCF50
    .word .L800C95BC
    .word .L800C8348
    .word .L800CCF40
    .word .L800C9EFC
    .word .L800CC8E4
    .word .L800CC220
    .word .L800CBBA4
    .word .L800CBA30
    .word .L800CB388
    .word .L800CB350
    .word .L800CD208
    .word .L800CAFB4
    .word .L800C8858
    .word .L800CC470
    .word .L800CD064
    .word .L800C9B98
    .word .L800C9B44
    .word .L800C8508
    .word .L800C87E0
    .word .L800CD188
    .word .L800C859C
    .word .L800C9E04
    .word .L800CADE0
    .word .L800CB054
    .word .L800CD188
    .word .L800CB120
    .word .L800CAB40
    .word .L800C9A98
    .word .L800C9BA0
    .word .L800CAAF0
    .word .L800CC7C8
    .word .L800C8B90
    .word .L800C9990
    .word .L800CD208
    .word .L800CB1A4
    .word .L800CA2F4
    .word .L800CA1B4
    .word .L800CD188
    .word .L800CAF3C
    .word .L800CA5D4
    .word .L800CA8AC
    .word .L800C9898
    .word .L800CD188
    .word .L800CD188
    .word .L800C8F24
    .word .L800CA524
    .word .L800CCC08
    .word .L800CB444
    .word .L800CB554
    .word .L800CD188
    .word .L800CBE68
    .word .L800CC36C
    .word .L800CC000
    .word .L800CC164
    .word .L800CC0A8
    .word .L800C9034
    .word .L800CC618
    .word .L800CC884
    .word .L800CC834
    .word .L800C8EAC
    .word .L800CB2C0
    .word .L800C8908
    .word .L800CC5D8
    .word .L800CA720
    .word .L800CC8D4
    .word .L800C9670
    .word .L800CCE80
    .word .L800CCED8
    .word .L800CCCB4
    .word .L800CB238
    .word .L800CB6EC
    .word .L800CD188
    .word .L800CC460
    .word .L800CB7F0
    .word .L800CD208
    .word .L800CAA0C
    .word .L800CAA7C
    .word .L800CA7EC
    .word .L800CAECC
    .word .L800CACA4
    .word .L800C8160
    .word .L800C8E60
    .word .L800CAB30
    .word .L800C93B4
    .word .L800C90C4
    .word .L800C8608
    .word .L800C7F9C
    .word .L800CB6EC

# @table battle 800A0A88 D_800A0A88
.section .rodata.D_800A0A88, "a", @progbits
.globl D_800A0A88
D_800A0A88:
    .word .L800C8B34
    .word .L800C8B4C
    .word .L800C8A44
    .word .L800C8940
    .word .L800C8A44
    .word .L800C8A44

# @table battle 800A0AA0 D_800A0AA0
.section .rodata.D_800A0AA0, "a", @progbits
.globl D_800A0AA0
D_800A0AA0:
    .word .L800C9D00
    .word .L800C9D00
    .word .L800C9D1C
    .word .L800C9CC4
    .word .L800C9D3C
    .word .L800C9CC4
    .word .L800C9CC4
    .word .L800C9CC4
    .word .L800C9D00

# @table battle 800A0AC8 D_800A0AC8
.section .rodata.D_800A0AC8, "a", @progbits
.globl D_800A0AC8
D_800A0AC8:
    .word .L800CBD88
    .word .L800CBDA8
    .word .L800CBDC8
    .word .L800CBDE8
    .word .L800CBE08
    .word .L800CBE28
    .word .L800CBE48
