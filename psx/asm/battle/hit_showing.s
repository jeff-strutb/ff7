# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800CDE78 StartHitMarkTask
# WHAT IT DOES: A task that puts the mark of a blow on the unit that is hit.
# HOW: When the attacker stands to the left of it on the screen, the mark is mirrored.
# Entry: nothing; the task holds the unit and the mark. Exit: nothing. The list of draw tasks calls it.
.section .text.StartHitMarkTask, "ax", @progbits
.globl StartHitMarkTask
StartHitMarkTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a0, $v0, 5
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    sll $v0, $v0, 3
    sll $v1, $v1, 3
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800CDF04
     nop
    lui $at, %hi(D_80162204)
    addiu $at, $at, %lo(D_80162204)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x100
    lui $at, %hi(D_80162204)
    addiu $at, $at, %lo(D_80162204)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
.L800CDF04:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    lui $at, %hi(D_80162204)
    addiu $at, $at, %lo(D_80162204)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal StartHitMark
     nop
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800CDF6C StartPlainHit
# WHAT IT DOES: Shows a plain hit on the one target of an action.
# HOW: Plays its sound, sends the message of the hit and starts the mark.
# Entry: the mask of the targets for the message, the unit the sound comes from. Exit: nothing. Nothing calls it.
.section .text.StartPlainHit, "ax", @progbits
.globl StartPlainHit
StartPlainHit:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x14
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sw $ra, 0x14($sp)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1
    jal StartHitMessages
     ori $a2, $zero, 0x1
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    jal StartHitMark
     ori $a1, $zero, 0x2C
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800CDFC4 FlashScreenTask
# WHAT IT DOES: A task that lets the screen flash white after a wait.
# HOW: Counts down, lays a bright cover over one picture and ends.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.FlashScreenTask, "ax", @progbits
.globl FlashScreenTask
FlashScreenTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $a0, $v0, 5
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CE034
     addu $v1, $v0, $zero
    ori $a0, $zero, 0xFA
    ori $a1, $zero, 0xFA
    jal AddScreenColour
     ori $a2, $zero, 0xFA
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v0, $zero, -0x1
    sll $v1, $v1, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CE048
     nop
.L800CE034:
    addiu $v0, $v1, -0x1
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800CE048:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800CE058 ResetActorOwnScale
# WHAT IT DOES: Gives a unit a scale of its own in each direction, beginning at 1.
# HOW: Sets the three values and the flag that lets them count.
# Entry: the unit. Exit: nothing.
.section .text.ResetActorOwnScale, "ax", @progbits
.globl ResetActorOwnScale
ResetActorOwnScale:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(actorLooks)
    addiu $v1, $v1, %lo(actorLooks)
    addu $v1, $v0, $v1
    ori $a0, $zero, 0x1000
    sh $a0, 0x3C($v1)
    sh $a0, 0x3A($v1)
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_80151238)
    addiu $at, $at, %lo(D_80151238)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    ori $v1, $v1, 0x20
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jr $ra
     nop

# @routine battle 800CE0C8 StartActorVanish
# WHAT IT DOES: Lets a unit vanish in a given way.
# HOW: Each way is a task of its own. They change the unit's scale, colour or height.
# Entry: the unit, the way, a value for the task. Exit: nothing.
.section .text.StartActorVanish, "ax", @progbits
.globl StartActorVanish
StartActorVanish:
    addiu $sp, $sp, -0x20
    addu $v0, $a0, $zero
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    sw $s1, 0x14($sp)
    addu $s1, $v0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s2, 0x18($sp)
    sw $ra, 0x1C($sp)
    jal ResetActorOwnScale
     addu $s2, $a2, $zero
    andi $s0, $s0, 0xFF
    sltiu $v0, $s0, 0x13
    beq $v0, $zero, .L800CE200
     sll $v0, $s0, 2
    lui $at, %hi(D_800A0AE8)
    addiu $at, $at, %lo(D_800A0AE8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CE124:
    lui $a0, %hi(VanishFadeTask)
    addiu $a0, $a0, %lo(VanishFadeTask)
    j .L800CE1D0
     nop
.L800CE134:
    lui $a0, %hi(VanishRiseTask)
    addiu $a0, $a0, %lo(VanishRiseTask)
    j .L800CE1D0
     nop
.L800CE144:
    lui $a0, %hi(VanishScatterTask)
    addiu $a0, $a0, %lo(VanishScatterTask)
    jal StartActorTask
     nop
    sll $v0, $v0, 5
    andi $v1, $s2, 0xFF
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0xF8
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CE200
     nop
.L800CE198:
    lui $a0, %hi(VanishFlattenTask)
    addiu $a0, $a0, %lo(VanishFlattenTask)
    j .L800CE1D0
     nop
.L800CE1A8:
    lui $a0, %hi(VanishTurningTask)
    addiu $a0, $a0, %lo(VanishTurningTask)
    j .L800CE1D0
     nop
.L800CE1B8:
    lui $a0, %hi(VanishBossTask)
    addiu $a0, $a0, %lo(VanishBossTask)
    j .L800CE1D0
     nop
.L800CE1C8:
    lui $a0, %hi(VanishThinTask)
    addiu $a0, $a0, %lo(VanishThinTask)
.L800CE1D0:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    andi $v1, $s2, 0xFF
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800CE200:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table battle 800A0AE8 D_800A0AE8
.section .rodata.D_800A0AE8, "a", @progbits
.globl D_800A0AE8
D_800A0AE8:
    .word .L800CE124
    .word .L800CE144
    .word .L800CE198
    .word .L800CE1A8
    .word .L800CE200
    .word .L800CE200
    .word .L800CE200
    .word .L800CE1C8
    .word .L800CE134
    .word .L800CE200
    .word .L800CE144
    .word .L800CE200
    .word .L800CE200
    .word .L800CE200
    .word .L800CE200
    .word .L800CE200
    .word .L800CE200
    .word .L800CE1B8
    .word .L800CE1B8

# @routine battle 800CE21C StartActorDeathVanish
# WHAT IT DOES: Lets a unit that has died vanish in its own way.
# HOW: As StartActorVanish, but the way is the one kept for the unit.
# Entry: the unit, a value for the task. Exit: nothing.
.section .text.StartActorDeathVanish, "ax", @progbits
.globl StartActorDeathVanish
StartActorDeathVanish:
    addiu $sp, $sp, -0x20
    addu $v0, $a0, $zero
    sw $s0, 0x10($sp)
    sll $s0, $v0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $v0, $zero
    sw $s2, 0x18($sp)
    sw $ra, 0x1C($sp)
    jal ResetActorOwnScale
     addu $s2, $a1, $zero
    sll $s0, $s0, 4
    lui $at, %hi(D_801636BC)
    addiu $at, $at, %lo(D_801636BC)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x13
    beq $v0, $zero, .L800CE368
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0B38)
    addiu $at, $at, %lo(D_800A0B38)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800CE28C:
    lui $a0, %hi(VanishFadeTask)
    addiu $a0, $a0, %lo(VanishFadeTask)
    j .L800CE338
     nop
.L800CE29C:
    lui $a0, %hi(VanishRiseTask)
    addiu $a0, $a0, %lo(VanishRiseTask)
    j .L800CE338
     nop
.L800CE2AC:
    lui $a0, %hi(VanishScatterTask)
    addiu $a0, $a0, %lo(VanishScatterTask)
    jal StartActorTask
     nop
    sll $v0, $v0, 5
    andi $v1, $s2, 0xFF
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v1, $zero, 0xF8
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CE368
     nop
.L800CE300:
    lui $a0, %hi(VanishFlattenTask)
    addiu $a0, $a0, %lo(VanishFlattenTask)
    j .L800CE338
     nop
.L800CE310:
    lui $a0, %hi(VanishTurningTask)
    addiu $a0, $a0, %lo(VanishTurningTask)
    j .L800CE338
     nop
.L800CE320:
    lui $a0, %hi(VanishBossTask)
    addiu $a0, $a0, %lo(VanishBossTask)
    j .L800CE338
     nop
.L800CE330:
    lui $a0, %hi(VanishThinTask)
    addiu $a0, $a0, %lo(VanishThinTask)
.L800CE338:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    andi $v1, $s2, 0xFF
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800CE368:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table battle 800A0B38 D_800A0B38
.section .rodata.D_800A0B38, "a", @progbits
.globl D_800A0B38
D_800A0B38:
    .word .L800CE28C
    .word .L800CE2AC
    .word .L800CE300
    .word .L800CE310
    .word .L800CE368
    .word .L800CE368
    .word .L800CE368
    .word .L800CE330
    .word .L800CE29C
    .word .L800CE368
    .word .L800CE2AC
    .word .L800CE368
    .word .L800CE368
    .word .L800CE368
    .word .L800CE368
    .word .L800CE368
    .word .L800CE368
    .word .L800CE320
    .word .L800CE320

# @routine battle 800CE384 ScrollActorTextureTask
# WHAT IT DOES: A task that moves the picture on a unit's model, for faces that change and lights that blink.
# HOW: Follows a small script: 253 takes how far, in two bytes, and how long; 254 starts again; 255 or anything else
#      ends the reading. The task ends when the unit has been given another script.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.ScrollActorTextureTask, "ax", @progbits
.globl ScrollActorTextureTask
ScrollActorTextureTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    nop
    sll $a0, $v0, 5
    lui $at, %hi(D_801621F6)
    addiu $at, $at, %lo(D_801621F6)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151234)
    addiu $at, $at, %lo(D_80151234)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v1, $v0, .L800CE404
     addiu $sp, $sp, -0x8
    addiu $v0, $zero, -0x1
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    j .L800CE62C
     nop
.L800CE404:
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800CE43C
     addu $v1, $v0, $zero
    addiu $v0, $v1, -0x1
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    j .L800CE62C
     nop
.L800CE43C:
    ori $t0, $zero, 0x1
.L800CE440:
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    lui $at, %hi(D_80162200)
    addiu $at, $at, %lo(D_80162200)
    addu $at, $at, $v1
    lw $a3, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $a0, $a3
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFE
    beq $v1, $v0, .L800CE5D4
     slti $v0, $v1, 0xFF
    beq $v0, $zero, .L800CE4B0
     ori $v0, $zero, 0xFD
    beq $v1, $v0, .L800CE4C4
     addu $t0, $zero, $zero
    j .L800CE620
     nop
.L800CE4B0:
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800CE5FC
     addiu $v0, $zero, -0x1
    j .L800CE620
     addu $t0, $zero, $zero
.L800CE4C4:
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    nop
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    addu $a0, $a0, $a3
    sll $v1, $v1, 5
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lbu $a2, 0x0($a0)
    addiu $v0, $a1, 0x1
    addu $a1, $a1, $a3
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(currentDrawTask)
    lh $a0, %lo(currentDrawTask)($a0)
    lbu $a1, 0x0($a1)
    sll $a0, $a0, 5
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    sll $a1, $a1, 8
    addiu $v0, $v1, 0x1
    addu $v1, $v1, $a3
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lbu $v1, 0x0($v1)
    sll $v0, $v0, 5
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801621F6)
    addiu $at, $at, %lo(D_801621F6)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    or $a2, $a2, $a1
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(actor_texture_scrolls)
    addiu $at, $at, %lo(actor_texture_scrolls)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    j .L800CE620
     nop
.L800CE5D4:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162208)
    addiu $at, $at, %lo(D_80162208)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800CE624
     andi $v0, $t0, 0xFF
.L800CE5FC:
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    addu $t0, $zero, $zero
.L800CE620:
    andi $v0, $t0, 0xFF
.L800CE624:
    bne $v0, $zero, .L800CE440
     nop
.L800CE62C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine battle 800CE638 UpdateGaugesTask
# WHAT IT DOES: A task that lets the menu show the HP and MP a hit leaves, a little after the hit.
# HOW: Waits three pictures, hands on the damage record and ends.
# Entry: nothing. Exit: nothing. The list of draw tasks calls it.
.section .text.UpdateGaugesTask, "ax", @progbits
.globl UpdateGaugesTask
UpdateGaugesTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a0, $v0, 5
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    beq $v1, $zero, .L800CE678
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800CE6B0
     nop
    j .L800CE74C
     nop
.L800CE678:
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x3
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801621F2)
    addiu $at, $at, %lo(D_801621F2)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800CE6B0:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    nop
    sll $v1, $v0, 5
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CE714
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $v1
    lh $a1, 0x0($at)
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal ShowDamageOnGauges
     nop
.L800CE714:
    lui $v1, %hi(currentDrawTask)
    lh $v1, %lo(currentDrawTask)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800CE74C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800CE75C StartTargetGuardEffect
# WHAT IT DOES: Shows that a barrier or a guard takes a part of a hit.
# HOW: Two masks say which targets have one; each has its own effect.
# Entry: nothing; the current effect task holds the target. Exit: nothing.
.section .text.StartTargetGuardEffect, "ax", @progbits
.globl StartTargetGuardEffect
StartTargetGuardEffect:
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(magicBarrierTargets)
    lh $v0, %lo(magicBarrierTargets)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v1, $v1, 5
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800CE7AC
     nop
    jal StartMagicBarrierFlash
     nop
    j .L800CE7D0
     nop
.L800CE7AC:
    lui $v0, %hi(barrierHalvedTargets)
    lh $v0, %lo(barrierHalvedTargets)($v0)
    nop
    srav $v0, $v0, $a0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800CE7D0
     nop
    jal StartBarrierFlash
     nop
.L800CE7D0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800CE7E0 ShowHitNumberTask
# WHAT IT DOES: A task that shows the number of a hit after a wait, and nothing else of it.
# HOW: Starts the task that draws the number and the one that brings the menu up to date. A damage record of -1
#      means there is nothing to show.
# Entry: nothing. Exit: nothing. The list of effect tasks calls it.
.section .text.ShowHitNumberTask, "ax", @progbits
.globl ShowHitNumberTask
ShowHitNumberTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CE94C
     addu $a0, $v0, $zero
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800CE924
     nop
    jal StartTargetGuardEffect
     nop
    lui $a0, %hi(HitNumberTask)
    addiu $a0, $a0, %lo(HitNumberTask)
    jal StartDrawTask
     nop
    lui $a0, %hi(current_effect_task)
    lh $a0, %lo(current_effect_task)($a0)
    nop
    sll $a0, $a0, 5
    lui $at, %hi(D_80162986)
    addiu $at, $at, %lo(D_80162986)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    sll $v0, $v0, 5
    lui $at, %hi(D_80162204)
    addiu $at, $at, %lo(D_80162204)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lui $at, %hi(D_80162982)
    addiu $at, $at, %lo(D_80162982)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801621FE)
    addiu $at, $at, %lo(D_801621FE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $a0, %hi(UpdateGaugesTask)
    addiu $a0, $a0, %lo(UpdateGaugesTask)
    lui $at, %hi(D_80162200)
    addiu $at, $at, %lo(D_80162200)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    jal StartDrawTask
     nop
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_80162991)
    addiu $at, $at, %lo(D_80162991)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    sll $v0, $v0, 5
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800CE924:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800CE960
     nop
.L800CE94C:
    addiu $v0, $a0, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800CE960:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800CE970 ShowHitTask
# WHAT IT DOES: A task that shows a hit after a wait: a flash if it was critical, the number, and how the target
#               takes it.
# HOW: As ShowHitNumberTask; the task that is asked to be silent shows no number.
# Entry: nothing. Exit: nothing. The list of effect tasks calls it.
.section .text.ShowHitTask, "ax", @progbits
.globl ShowHitTask
ShowHitTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CEB24
     addu $a0, $v0, $zero
    lui $at, %hi(D_80162986)
    addiu $at, $at, %lo(D_80162986)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800CE9D4
     ori $a0, $zero, 0xFA
    ori $a1, $zero, 0xFA
    jal AddScreenColour
     ori $a2, $zero, 0xFA
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800CE9D4:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $a0, $v0, 5
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800CEB14
     ori $v0, $zero, 0x1
    lui $at, %hi(D_80162990)
    addiu $at, $at, %lo(D_80162990)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800CEB14
     nop
    jal StartTargetGuardEffect
     nop
    lui $a0, %hi(HitNumberTask)
    addiu $a0, $a0, %lo(HitNumberTask)
    jal StartDrawTask
     nop
    lui $a0, %hi(current_effect_task)
    lh $a0, %lo(current_effect_task)($a0)
    nop
    sll $a0, $a0, 5
    lui $at, %hi(D_80162986)
    addiu $at, $at, %lo(D_80162986)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    sll $v0, $v0, 5
    lui $at, %hi(D_80162204)
    addiu $at, $at, %lo(D_80162204)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    lui $at, %hi(D_80162982)
    addiu $at, $at, %lo(D_80162982)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801621FE)
    addiu $at, $at, %lo(D_801621FE)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $a0, %hi(UpdateGaugesTask)
    addiu $a0, $a0, %lo(UpdateGaugesTask)
    lui $at, %hi(D_80162200)
    addiu $at, $at, %lo(D_80162200)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    jal StartDrawTask
     nop
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_80162991)
    addiu $at, $at, %lo(D_80162991)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    sll $v0, $v0, 5
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800CEB14:
    jal StartHitReaction
     nop
    j .L800CEB38
     nop
.L800CEB24:
    addiu $v0, $a0, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800CEB38:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800CEB48 StartHitReaction
# WHAT IT DOES: Lets a unit take a hit: the sound, the mark of the blow, and its hurt movement or its death.
# HOW: A miss by an enemy has a sound of its own. A unit whose hurt script is 51 does not move: an enemy vanishes if
#      this hit kills it. Others start their hurt script, but in stage 78 the unit in the first enemy's place may play
#      another. A single attacker who had turned is turned back. A unit that hits itself shows the hit only when it
#      dies of it.
# Entry: nothing; the current effect task holds the hit. Exit: nothing; the task ends.
.section .text.StartHitReaction, "ax", @progbits
.globl StartHitReaction
StartHitReaction:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_80162988)
    addiu $at, $at, %lo(D_80162988)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    addiu $a0, $zero, -0x1
    beq $v0, $a0, .L800CEC04
     nop
    lui $at, %hi(D_80162982)
    addiu $at, $at, %lo(D_80162982)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $a0, .L800CEBCC
     nop
    lui $at, %hi(D_80162984)
    addiu $at, $at, %lo(D_80162984)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L800CEBCC
     ori $a0, $zero, 0x5
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $a1, 0x0($at)
    j .L800CEBFC
     nop
.L800CEBCC:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162988)
    addiu $at, $at, %lo(D_80162988)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
.L800CEBFC:
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L800CEC04:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_8016298C)
    addiu $at, $at, %lo(D_8016298C)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800CEC9C
     nop
    lui $a0, %hi(StartHitMarkTask)
    addiu $a0, $a0, %lo(StartHitMarkTask)
    jal StartDrawTask
     nop
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    sll $a1, $v0, 5
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $a1
    sh $a0, 0x0($at)
    lui $at, %hi(D_8016298C)
    addiu $at, $at, %lo(D_8016298C)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_80162204)
    addiu $at, $at, %lo(D_80162204)
    addu $at, $at, $a1
    sw $v1, 0x0($at)
.L800CEC9C:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $a2, $v0, 5
    lui $at, %hi(D_80162984)
    addiu $at, $at, %lo(D_80162984)
    addu $at, $at, $a2
    lh $a1, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a2
    lh $a0, 0x0($at)
    nop
    beq $a1, $a0, .L800CF124
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a1, $v0, 2
    lui $at, %hi(D_801518E8)
    addiu $at, $at, %lo(D_801518E8)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x33
    bne $v1, $v0, .L800CEDA0
     ori $v0, $zero, 0x4E
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L800CED88
     ori $v0, $zero, 0x1
    lui $v0, %hi(oneHitOfSeveral)
    lbu $v0, %lo(oneHitOfSeveral)($v0)
    nop
    bne $v0, $zero, .L800CED44
     nop
    lui $v0, %hi(deathTargets)
    lh $v0, %lo(deathTargets)($v0)
    nop
    srav $v0, $v0, $a0
    j .L800CED70
     andi $v0, $v0, 0x1
.L800CED44:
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
.L800CED70:
    beq $v0, $zero, .L800CF2C0
     nop
    jal StartActorDeathVanish
     ori $a1, $zero, 0x1
    j .L800CF2C0
     nop
.L800CED88:
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    j .L800CF2C0
     nop
.L800CEDA0:
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    nop
    bne $v1, $v0, .L800CEEB4
     ori $v0, $zero, 0xF
    lui $v1, %hi(hitsShown)
    lbu $v1, %lo(hitsShown)($v1)
    nop
    bne $v1, $v0, .L800CEE38
     nop
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L800CEE38
     ori $v0, $zero, 0x14
    lui $at, %hi(D_80151907)
    addiu $at, $at, %lo(D_80151907)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800CEE4C
     nop
.L800CEE38:
    lui $v1, %hi(singleTargetActor)
    lbu $v1, %lo(singleTargetActor)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800CEEB4
     nop
.L800CEE4C:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x5
    lui $at, %hi(D_801636F9)
    sb $v0, %lo(D_801636F9)($at)
    j .L800CEF18
     nop
.L800CEEB4:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518E8)
    addiu $at, $at, %lo(D_801518E8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800CEF18:
    lui $a0, %hi(current_effect_task)
    lh $a0, %lo(current_effect_task)($a0)
    nop
    sll $a0, $a0, 5
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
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
    nop
    ori $v1, $v1, 0x8
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    nop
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
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    sll $v0, $v0, 5
    sll $v1, $a0, 1
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a0
    lui $at, %hi(fallen_actor)
    sb $v0, %lo(fallen_actor)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a0, $v0, 2
    lui $at, %hi(D_80151906)
    addiu $at, $at, %lo(D_80151906)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x15
    bne $v1, $v0, .L800CF050
     ori $v0, $zero, 0xD
    lui $at, %hi(D_80151907)
    addiu $at, $at, %lo(D_80151907)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v1, $v0, .L800CF2C0
     nop
.L800CF050:
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_8015190B)
    addiu $at, $at, %lo(D_8015190B)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800CF2C0
     nop
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    bne $v0, $zero, .L800CF2C0
     sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $a1, $v0, 2
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a1
    lw $a0, 0x0($at)
    nop
    andi $v0, $a0, 0x4000
    bne $v0, $zero, .L800CF2C0
     andi $v0, $a0, 0x400
    bne $v0, $zero, .L800CF2C0
     nop
    lui $v0, %hi(keepAttackerTurned)
    lbu $v0, %lo(keepAttackerTurned)($v0)
    nop
    bne $v0, $zero, .L800CF2C0
     nop
    lui $at, %hi(D_8015122C)
    addiu $at, $at, %lo(D_8015122C)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800CF2C0
     nop
.L800CF124:
    lui $v0, %hi(deathTargets)
    lh $v0, %lo(deathTargets)($v0)
    nop
    srav $v0, $v0, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800CF260
     slti $v0, $a1, 0x4
    bne $v0, $zero, .L800CF2C0
     sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_801518E8)
    addiu $at, $at, %lo(D_801518E8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a2
    lh $a0, 0x0($at)
    nop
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
    lui $a0, %hi(current_effect_task)
    lh $a0, %lo(current_effect_task)($a0)
    nop
    sll $a0, $a0, 5
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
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
    nop
    ori $v1, $v1, 0x8
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(fallen_actor)
    sb $v0, %lo(fallen_actor)($at)
    j .L800CF2C0
     nop
.L800CF260:
    lui $v1, %hi(animRecordPlace)
    lbu $v1, %lo(animRecordPlace)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163799)
    addiu $at, $at, %lo(D_80163799)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800CF2C0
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
.L800CF2C0:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
