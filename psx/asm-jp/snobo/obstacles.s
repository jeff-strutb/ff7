# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800ABEC8 UpdateStoryLog
# WHAT IT DOES: Waits until the rider hits the log. After that it stands for 61 frames, flickers for 31 and goes.
# HOW: Any hit starts the time; one at a speed above 256 also sounds, and the log cannot be hit again. The time goes
#      up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.UpdateStoryLog, "ax", @progbits
.globl UpdateStoryLog
UpdateStoryLog:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    lh $v1, 0x84($s0)
    nop
    beq $v1, $zero, .L800ABF24
     addu $v0, $v1, $zero
    addiu $v0, $v0, 0x1
    sh $v0, 0x84($s0)
    slti $v0, $v1, 0x3D
    bne $v0, $zero, .L800ABF60
     nop
    lhu $v0, 0x8A($s0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800ABF60
     sh $v1, 0x8A($s0)
    j .L800ABF60
     sb $zero, 0x0($s0)
.L800ABF24:
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800ABF60
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ABF58
     ori $a0, $zero, 0x2
    sh $zero, 0x14($s0)
    ori $a1, $zero, 0x10C
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800ABF58:
    ori $v0, $zero, 0x1
    sh $v0, 0x84($s0)
.L800ABF60:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800ABF74 BreakStoryDome
# WHAT IT DOES: Waits until the rider hits the dome of snow. A hard hit breaks it into three, a soft one lets it go.
# HOW: The pieces fly three ways. When the seconds of the race's time end in 7, a moogle flies out as well, turned
#      towards the rider. Without a free actor there are fewer pieces and no moogle.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.BreakStoryDome, "ax", @progbits
.globl BreakStoryDome
BreakStoryDome:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AC204
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AC1F8
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0xF0
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sh $zero, 0x14($s0)
    lui $v1, 0xFFFD
    ori $v1, $v1, 0xC000
    ori $a1, $zero, 0x1F
    lui $a3, %hi(story_actors)
    addiu $a3, $a3, %lo(story_actors)
    lui $a0, %hi(story_actor_slot)
    lh $a0, %lo(story_actor_slot)($a0)
    addiu $v0, $zero, -0x24C0
    sw $v0, 0x6C($s0)
    addiu $v0, $zero, -0x3480
    sw $v0, 0x74($s0)
    lhu $v0, 0x4($s0)
    addiu $a2, $zero, -0x1
    sw $v1, 0x70($s0)
    lui $v1, %hi(ThrowStoryDomePiece)
    addiu $v1, $v1, %lo(ThrowStoryDomePiece)
    sh $zero, 0x14($s0)
    sw $v1, 0x38($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x4($s0)
.L800AC008:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v1, $v0, $a3
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800AC1E4
     addiu $v0, $a0, 0x1
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AC008
     andi $a0, $v0, 0x1F
    addu $t0, $zero, $zero
.L800AC040:
    beq $t0, $zero, .L800AC204
     addu $a3, $t0, $zero
    addu $a2, $s0, $zero
    addiu $t1, $s0, 0x80
.L800AC050:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t1, .L800AC050
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    lui $v1, 0xFFFD
    ori $v1, $v1, 0xB800
    ori $a1, $zero, 0x1F
    lw $v0, 0x74($s0)
    lui $a3, %hi(story_actors)
    addiu $a3, $a3, %lo(story_actors)
    subu $v0, $zero, $v0
    sw $v0, 0x6C($t0)
    lw $v0, 0x6C($s0)
    addiu $a2, $zero, -0x1
    sw $v1, 0x70($s0)
    sw $v0, 0x74($t0)
    lhu $v0, 0x4($s0)
    lui $v1, %hi(story_actor_slot)
    lh $v1, %lo(story_actor_slot)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x4($t0)
.L800AC0D8:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $a3
    lbu $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L800AC1D0
     addiu $v0, $v1, 0x1
    addiu $a1, $a1, -0x1
    bne $a1, $a2, .L800AC0D8
     andi $v1, $v0, 0x1F
    addu $t0, $zero, $zero
.L800AC110:
    beq $t0, $zero, .L800AC204
     addu $a3, $t0, $zero
    addu $a2, $s0, $zero
    addiu $t1, $s0, 0x80
.L800AC120:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t1, .L800AC120
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    lw $v0, 0x74($s0)
    lui $v1, 0xFFFD
    sw $v0, 0x6C($t0)
    lw $v0, 0x6C($s0)
    ori $v1, $v1, 0xC800
    sw $v1, 0x70($s0)
    subu $v0, $zero, $v0
    sw $v0, 0x74($t0)
    lhu $v0, 0x4($s0)
    nop
    addiu $v0, $v0, 0x2
    sh $v0, 0x4($t0)
    lui $v0, %hi(race_time)
    lw $v0, %lo(race_time)($v0)
    lui $v1, 0xF
    and $v0, $v0, $v1
    lui $v1, 0x7
    bne $v0, $v1, .L800AC204
     addiu $a2, $s0, 0x28
    addiu $a3, $s0, 0x6C
    lui $a1, %hi(D_800DB24A)
    lh $a1, %lo(D_800DB24A)($a1)
    lh $a0, 0x2($s0)
    jal AddStoryDomeMoogle
     addiu $a1, $a1, 0x800
    j .L800AC204
     nop
.L800AC1D0:
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AC110
     addu $t0, $a0, $zero
.L800AC1E4:
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AC040
     addu $t0, $v1, $zero
.L800AC1F8:
    lui $v0, %hi(FadeStoryDome)
    addiu $v0, $v0, %lo(FadeStoryDome)
    sw $v0, 0x38($s0)
.L800AC204:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800AC218 ThrowStoryDomePiece
# WHAT IT DOES: Lets a piece of a dome, or what else was thrown up, fly for 41 frames, then flicker and go.
# HOW: It falls faster by the same amount every frame. It goes on flying while it flickers.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowStoryDomePiece, "ax", @progbits
.globl ThrowStoryDomePiece
ThrowStoryDomePiece:
    addu $a2, $a0, $zero
    lhu $v0, 0x84($a2)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x29
    bne $v0, $zero, .L800AC264
     sh $v1, 0x84($a2)
    lhu $v0, 0x8A($a2)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AC264
     sh $v1, 0x8A($a2)
    j .L800AC2A0
     sb $zero, 0x0($a2)
.L800AC264:
    lw $v0, 0x28($a2)
    lw $a0, 0x6C($a2)
    lw $v1, 0x2C($a2)
    lw $a1, 0x70($a2)
    addu $v0, $v0, $a0
    sw $v0, 0x28($a2)
    lw $v0, 0x30($a2)
    lw $a0, 0x74($a2)
    addu $v1, $v1, $a1
    sw $v1, 0x2C($a2)
    lw $v1, 0x70($a2)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1000
    sw $v0, 0x30($a2)
    sw $v1, 0x70($a2)
.L800AC2A0:
    jr $ra
     nop

# @routine snobo 800AC2F4 UpdateStoryCrystalGroup
# WHAT IT DOES: Lets a group of crystals glow until the rider hits it. A hard hit breaks it into three crystals.
# HOW: The group's own actor becomes the first one. The others are made from a copy in the fast RAM and fly off at 67
#      degrees to either side.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateStoryCrystalGroup, "ax", @progbits
.globl UpdateStoryCrystalGroup
UpdateStoryCrystalGroup:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lhu $v0, 0x86($s0)
    nop
    andi $a0, $v0, 0x1F
    addiu $v0, $v0, 0x1
    sh $v0, 0x86($s0)
    slti $v0, $a0, 0x11
    bne $v0, $zero, .L800AC32C
     ori $v0, $zero, 0x20
    subu $a0, $v0, $a0
.L800AC32C:
    lbu $v1, 0x1($s0)
    sll $v0, $a0, 7
    beq $v1, $zero, .L800AC440
     sw $v0, 0x10($s0)
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AC434
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0x189
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sh $zero, 0x14($s0)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x98
    lui $a3, 0x1F80
    ori $a3, $a3, 0x98
    addu $a2, $s0, $zero
    addiu $t0, $a2, 0x80
    lhu $a0, 0x4($a2)
    lui $v0, 0xFFFE
    sw $v0, 0x70($a2)
    lui $v0, %hi(ThrowStoryCrystal)
    addiu $v0, $v0, %lo(ThrowStoryCrystal)
    sw $v0, 0x38($a2)
    lw $v0, 0x7C($a2)
    lw $v1, 0x80($a2)
    addiu $a0, $a0, 0x1
    sra $v0, $v0, 1
    sra $v1, $v1, 1
    sw $v0, 0x6C($a2)
    sw $v1, 0x74($a2)
    sh $a0, 0x4($a2)
.L800AC3B0:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800AC3B0
     addiu $a3, $a3, 0x10
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x300
    addiu $s0, $s1, 0x8C
    lhu $v0, 0x4($s1)
    addu $a3, $s0, $zero
    addiu $v0, $v0, 0x1
    jal AddStoryCrystalShard
     sh $v0, 0x4($s1)
    addu $a0, $s1, $zero
    ori $a1, $zero, 0x800
    ori $a2, $zero, 0x300
    jal AddStoryCrystalShard
     addu $a3, $s0, $zero
    j .L800AC440
     nop
.L800AC434:
    lui $v0, %hi(FadeStoryCrystal)
    addiu $v0, $v0, %lo(FadeStoryCrystal)
    sw $v0, 0x38($s0)
.L800AC440:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800AC458 ThrowStoryCrystal
# WHAT IT DOES: Lets a crystal fly that was hit, until it is below the ground.
# HOW: It turns over, and flickers when it falls fast.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowStoryCrystal, "ax", @progbits
.globl ThrowStoryCrystal
ThrowStoryCrystal:
    addu $a1, $a0, $zero
    lhu $v0, 0x86($a1)
    nop
    andi $v1, $v0, 0x1F
    addiu $v0, $v0, 0x1
    sh $v0, 0x86($a1)
    slti $v0, $v1, 0x11
    bne $v0, $zero, .L800AC488
     sll $v0, $v1, 7
    ori $v0, $zero, 0x20
    subu $v1, $v0, $v1
    sll $v0, $v1, 7
.L800AC488:
    sw $v0, 0x10($a1)
    lw $v0, 0x2C($a1)
    lw $a0, 0x70($a1)
    lw $v1, 0x34($a1)
    addu $v0, $v0, $a0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800AC4B0
     sw $v0, 0x2C($a1)
    j .L800AC510
     sb $zero, 0x0($a1)
.L800AC4B0:
    lw $v0, 0x70($a1)
    lw $v1, 0x28($a1)
    lw $a0, 0x6C($a1)
    sh $zero, 0x24($a1)
    addiu $v0, $v0, 0x1000
    sw $v0, 0x70($a1)
    lw $v0, 0x30($a1)
    addu $v1, $v1, $a0
    sw $v1, 0x28($a1)
    lhu $v1, 0x1E($a1)
    lw $a0, 0x74($a1)
    addiu $v1, $v1, 0x20
    sh $v1, 0x1E($a1)
    lw $v1, 0x70($a1)
    addu $v0, $v0, $a0
    sw $v0, 0x30($a1)
    ori $v0, $zero, 0x8000
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AC510
     nop
    lhu $v0, 0x8A($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x8A($a1)
.L800AC510:
    jr $ra
     nop

# @routine snobo 800AC518 FadeStoryCrystal
# WHAT IT DOES: Lets a crystal glow for 61 more frames, flicker for 31 and go.
# HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30. The
#      glow goes on until the end.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeStoryCrystal, "ax", @progbits
.globl FadeStoryCrystal
FadeStoryCrystal:
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800AC560
     sh $v1, 0x84($a0)
    lhu $v0, 0x8A($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AC560
     sh $v1, 0x8A($a0)
    j .L800AC590
     sb $zero, 0x0($a0)
.L800AC560:
    lhu $v0, 0x86($a0)
    nop
    andi $v1, $v0, 0x1F
    addiu $v0, $v0, 0x1
    sh $v0, 0x86($a0)
    slti $v0, $v1, 0x11
    bne $v0, $zero, .L800AC58C
     sll $v0, $v1, 7
    ori $v0, $zero, 0x20
    subu $v1, $v0, $v1
    sll $v0, $v1, 7
.L800AC58C:
    sw $v0, 0x10($a0)
.L800AC590:
    jr $ra
     nop

# @routine snobo 800AC598 AddStoryCrystalShard
# WHAT IT DOES: Makes one more crystal that flies off from a broken group.
# HOW: Takes the next free of the 32 actors and copies the given one into it. The movement is turned about the
#      upright axis by the angle, so its speed upwards stays that of the copy.
# Entry: the actor it is a copy of, how far it is turned, the angle between their ways, the fast RAM. Exit: a new
#        actor, if one is free.
.section .text.AddStoryCrystalShard, "ax", @progbits
.globl AddStoryCrystalShard
AddStoryCrystalShard:
    addiu $sp, $sp, -0x20
    addu $t2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a3, $zero
    addu $t3, $a1, $zero
    ori $a1, $zero, 0x1F
    lui $t0, %hi(story_actors)
    addiu $t0, $t0, %lo(story_actors)
    lui $v1, %hi(story_actor_slot)
    lh $v1, %lo(story_actor_slot)($v1)
    addiu $a3, $zero, -0x1
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
.L800AC5CC:
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $a0, $v0, $t0
    lbu $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800AC608
     addiu $v0, $v1, 0x1
    andi $v0, $v0, 0x1F
    lui $at, %hi(story_actor_slot)
    sh $v0, %lo(story_actor_slot)($at)
    j .L800AC618
     addu $s0, $a0, $zero
.L800AC608:
    addiu $a1, $a1, -0x1
    bne $a1, $a3, .L800AC5CC
     andi $v1, $v0, 0x1F
    addu $s0, $zero, $zero
.L800AC618:
    beq $s0, $zero, .L800AC6EC
     addu $t0, $s0, $zero
    addu $a3, $t2, $zero
    addiu $t1, $t2, 0x80
.L800AC628:
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    lw $a1, 0xC($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    sw $a1, 0xC($t0)
    addiu $a3, $a3, 0x10
    bne $a3, $t1, .L800AC628
     addiu $t0, $t0, 0x10
    lw $v0, 0x0($a3)
    lw $v1, 0x4($a3)
    lw $a0, 0x8($a3)
    sw $v0, 0x0($t0)
    sw $v1, 0x4($t0)
    sw $a0, 0x8($t0)
    lui $v1, %hi(sin_cos_rows)
    addiu $v1, $v1, %lo(sin_cos_rows)
    lhu $v0, 0x20($s0)
    addiu $a1, $t2, 0x6C
    sh $zero, 0x24($s0)
    addu $v0, $t3, $v0
    sh $v0, 0x20($s0)
    andi $v0, $a2, 0xFFF
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    lhu $a0, 0x2($v0)
    ori $v0, $zero, 0x1000
    addiu $a2, $s1, 0x20
    sh $zero, 0x42($s1)
    sh $zero, 0x46($s1)
    sh $v0, 0x48($s1)
    sh $zero, 0x4A($s1)
    sh $zero, 0x4E($s1)
    sh $v1, 0x44($s1)
    subu $v1, $zero, $v1
    sh $a0, 0x40($s1)
    sh $a0, 0x50($s1)
    addiu $a0, $s1, 0x40
    jal ApplyMatrixLV
     sh $v1, 0x4C($s1)
    lw $v0, 0x20($s1)
    nop
    sw $v0, 0x6C($s0)
    lw $v0, 0x28($s1)
    nop
    sw $v0, 0x74($s0)
.L800AC6EC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine snobo 800AC704 UpdateStoryCrystal
# WHAT IT DOES: Lets a single crystal glow until the rider hits it. A hard hit throws it, a soft one lets it go.
# HOW: The glow gets stronger for 16 frames and weaker for 16. A hit at a speed above 256 sounds and gives it half of
#      the rider's movement and 32 pixels a frame upwards; it cannot be hit again.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateStoryCrystal, "ax", @progbits
.globl UpdateStoryCrystal
UpdateStoryCrystal:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v0, 0x86($s0)
    nop
    andi $a0, $v0, 0x1F
    addiu $v0, $v0, 0x1
    sh $v0, 0x86($s0)
    slti $v0, $a0, 0x11
    bne $v0, $zero, .L800AC738
     ori $v0, $zero, 0x20
    subu $a0, $v0, $a0
.L800AC738:
    lbu $v1, 0x1($s0)
    sll $v0, $a0, 7
    beq $v1, $zero, .L800AC7A8
     sw $v0, 0x10($s0)
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AC79C
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0x189
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sh $zero, 0x14($s0)
    lui $v0, 0xFFFE
    sw $v0, 0x70($s0)
    lui $v0, %hi(ThrowStoryCrystal)
    addiu $v0, $v0, %lo(ThrowStoryCrystal)
    sw $v0, 0x38($s0)
    lw $v0, 0x7C($s0)
    lw $v1, 0x80($s0)
    sra $v0, $v0, 1
    sra $v1, $v1, 1
    sw $v0, 0x6C($s0)
    j .L800AC7A8
     sw $v1, 0x74($s0)
.L800AC79C:
    lui $v0, %hi(FadeStoryCrystal)
    addiu $v0, $v0, %lo(FadeStoryCrystal)
    sw $v0, 0x38($s0)
.L800AC7A8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800AC7BC UpdateStoryRock
# WHAT IT DOES: Waits until the rider hits the rock, then lets it go. After a hard hit it cannot be hit again.
# HOW: A hard hit is one at a speed above 256, and only that one sounds. The next routine is the same after both.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateStoryRock, "ax", @progbits
.globl UpdateStoryRock
UpdateStoryRock:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AC80C
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800AC800
     ori $a0, $zero, 0x2
    sh $zero, 0x14($s0)
    ori $a1, $zero, 0x10C
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800AC800:
    lui $v0, %hi(FadeStoryRock)
    addiu $v0, $v0, %lo(FadeStoryRock)
    sw $v0, 0x38($s0)
.L800AC80C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800AC86C UpdateStoryBalloon
# WHAT IT DOES: Lets a balloon float up and down until the rider touches it, and gives him its points.
# HOW: Its four models follow each other, eight frames each. When a snowman was hit on its piece or on one beside it,
#      the balloon flies away.
# Entry: the actor. Exit: balloon_count has the points and the actor is free.
.section .text.UpdateStoryBalloon, "ax", @progbits
.globl UpdateStoryBalloon
UpdateStoryBalloon:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800AC8D0
     ori $a0, $zero, 0x3
    ori $a1, $zero, 0xF9
    addu $a2, $zero, $zero
    jal PlaySnowboardSound
     sb $zero, 0x0($s0)
    lw $v0, 0x3C($s0)
    lui $v1, %hi(balloon_count)
    lhu $v1, %lo(balloon_count)($v1)
    sll $v0, $v0, 1
    lui $at, %hi(balloon_values)
    addu $at, $at, $v0
    lhu $v0, %lo(balloon_values)($at)
    nop
    addu $v1, $v1, $v0
    lui $at, %hi(balloon_count)
    sh $v1, %lo(balloon_count)($at)
    j .L800AC93C
     nop
.L800AC8D0:
    lhu $v1, 0x84($s0)
    nop
    sll $v0, $v1, 16
    sra $a0, $v0, 11
    addiu $v1, $v1, 0x1
    sra $v0, $v0, 19
    andi $v0, $v0, 0x3
    addiu $v0, $v0, 0xF0
    sh $v1, 0x84($s0)
    jal rsin
     sh $v0, 0x4($s0)
    sll $v0, $v0, 1
    lw $a0, 0x2C($s0)
    lui $v1, %hi(story_hit_piece)
    lh $v1, %lo(story_hit_piece)($v1)
    lh $a1, 0x2($s0)
    addu $v0, $v0, $a0
    subu $v1, $v1, $a1
    bgez $v1, .L800AC924
     nop
    subu $v1, $zero, $v1
.L800AC924:
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L800AC93C
     sw $v0, 0x2C($s0)
    lui $v0, %hi(ReleaseStoryBalloon)
    addiu $v0, $v0, %lo(ReleaseStoryBalloon)
    sw $v0, 0x38($s0)
.L800AC93C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800AC950 ReleaseStoryBalloon
# WHAT IT DOES: Lets a balloon rise faster and faster for 121 frames, then flicker and go.
# HOW: It begins at rest and gets half a pixel a frame faster. The four models go on, eight frames each. When the
#      count of frames is above 120, a second one hides it in every other frame until that is above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ReleaseStoryBalloon, "ax", @progbits
.globl ReleaseStoryBalloon
ReleaseStoryBalloon:
    addu $a1, $a0, $zero
    lhu $v0, 0x88($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x79
    bne $v0, $zero, .L800AC99C
     sh $v1, 0x88($a1)
    lhu $v0, 0x8A($a1)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AC99C
     sh $v1, 0x8A($a1)
    j .L800AC9D4
     sb $zero, 0x0($a1)
.L800AC99C:
    lhu $v0, 0x84($a1)
    lw $a0, 0x70($a1)
    addiu $v1, $v0, 0x1
    srl $v0, $v0, 3
    andi $v0, $v0, 0x3
    addiu $v0, $v0, 0xF0
    sh $v0, 0x4($a1)
    lw $v0, 0x2C($a1)
    sh $v1, 0x84($a1)
    lw $v1, 0x70($a1)
    addu $v0, $v0, $a0
    addiu $v1, $v1, -0x800
    sw $v0, 0x2C($a1)
    sw $v1, 0x70($a1)
.L800AC9D4:
    jr $ra
     nop

# @routine snobo 800AC9DC UpdateStoryTree
# WHAT IT DOES: Waits until the rider hits the tree. A hard hit fells it, a soft one lets it go.
# HOW: A hard hit is one at a speed above 256: it cannot be hit again, a sound comes at full volume and the next
#      routine tips it over. A soft one goes straight to the routine that takes it away.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateStoryTree, "ax", @progbits
.globl UpdateStoryTree
UpdateStoryTree:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a0)
    nop
    beq $v0, $zero, .L800ACA38
     nop
    lbu $v0, 0x1($a0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ACA2C
     ori $a1, $zero, 0x10C
    lui $v0, %hi(FellStoryTree)
    addiu $v0, $v0, %lo(FellStoryTree)
    sh $zero, 0x14($a0)
    sw $v0, 0x38($a0)
    ori $a0, $zero, 0x1
    jal PlaySnowboardSound
     ori $a2, $zero, 0x7F
    j .L800ACA38
     nop
.L800ACA2C:
    lui $v0, %hi(FadeStoryTree)
    addiu $v0, $v0, %lo(FadeStoryTree)
    sw $v0, 0x38($a0)
.L800ACA38:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800ACA48 FellStoryTree
# WHAT IT DOES: Lets a tree fall over, faster and faster, to a little more than a right angle.
# HOW: Each frame adds a quarter of a sine to its turn, and the sine's angle grows by 1 in every second frame. It
#      lies when the turn is above 0x480, where 0x400 is a right angle.
# Entry: the actor. Exit: its turn, and its next routine when it lies.
.section .text.FellStoryTree, "ax", @progbits
.globl FellStoryTree
FellStoryTree:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $a0, 0x84($s0)
    nop
    addiu $v0, $a0, 0x1
    sll $a0, $a0, 16
    sra $a0, $a0, 17
    jal rsin
     sh $v0, 0x84($s0)
    lhu $v1, 0x1E($s0)
    sra $v0, $v0, 2
    addu $v1, $v1, $v0
    sh $v1, 0x1E($s0)
    lh $v0, 0x1E($s0)
    nop
    slti $v0, $v0, 0x481
    bne $v0, $zero, .L800ACAA4
     sh $zero, 0x24($s0)
    lui $v0, %hi(FadeStoryTree)
    addiu $v0, $v0, %lo(FadeStoryTree)
    sw $v0, 0x38($s0)
.L800ACAA4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo 800ACAB8 FadeStoryTree
# WHAT IT DOES: Leaves a tree there for 61 more frames, lets it flicker for 31 and go.
# HOW: It has a count of its own, so the frames it took to fall do not matter. Above 60 the flicker count begins,
#      which hides it in every other frame until it is above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeStoryTree, "ax", @progbits
.globl FadeStoryTree
FadeStoryTree:
    lhu $v0, 0x86($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800ACAFC
     sh $v1, 0x86($a0)
    lhu $v0, 0x8A($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800ACAFC
     sh $v1, 0x8A($a0)
    sb $zero, 0x0($a0)
.L800ACAFC:
    jr $ra
     nop
