# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C2FD4 PlayVanishSound
# WHAT IT DOES: Plays the sound of a unit that vanishes, from the side where it stands.
# HOW: The place on the screen, 0 to 320, becomes a side from 0 to 126.
# Entry: the unit, the sound, 0 for no sound. Exit: nothing.
.section .text.PlayVanishSound, "ax", @progbits
.globl PlayVanishSound
PlayVanishSound:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    andi $a2, $a2, 0xFF
    beq $a2, $zero, .L800C3058
     addu $v1, $a0, $zero
    lui $a0, 0x6666
    ori $v0, $zero, 0x2A
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    andi $v0, $v1, 0xFF
    sll $v0, $v0, 3
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sll $v0, $a1, 16
    sra $v0, $v0, 16
    sra $v1, $v1, 31
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    andi $v0, $v0, 0x7E
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800C3058:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C3068 StepVanishTurning
# WHAT IT DOES: Fades a unit that turns to pieces on by one picture.
# HOW: The red goes, the unit gets clearer and every part turns by a sixty-fourth of a turn. At the end the unit is free
#      again and its speed is the usual one.
# Entry: the task. Exit: nothing.
.section .text.StepVanishTurning, "ax", @progbits
.globl StepVanishTurning
StepVanishTurning:
    addiu $sp, $sp, -0x20
    addu $t1, $a0, $zero
    andi $v0, $t1, 0xFF
    sll $v1, $v0, 5
    sw $ra, 0x18($sp)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $a3, 0x0($at)
    bne $v0, $zero, .L800C3168
     sll $t0, $a3, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a3
    sll $a0, $a0, 2
    sll $v1, $a3, 3
    subu $v1, $v1, $a3
    sll $v1, $v1, 2
    addu $v1, $v1, $a3
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    sll $v1, $v1, 2
    andi $v0, $v0, 0x7F
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFFDF
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151233)
    addiu $at, $at, %lo(D_80151233)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    jal ResetActorPlace
     andi $a0, $a3, 0xFF
    j .L800C327C
     nop
.L800C3168:
    addu $v1, $t0, $a3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    addiu $v1, $v1, 0x80
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    addiu $v1, $v1, 0xF0
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    blez $a0, .L800C324C
     addu $a1, $zero, $zero
    addu $a2, $zero, $zero
.L800C31E8:
    addu $v1, $t0, $a3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    addu $a0, $a2, $v0
    lui $at, %hi(D_80151A7A)
    addiu $at, $at, %lo(D_80151A7A)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    nop
    addiu $v1, $v1, 0x40
    lui $at, %hi(D_80151A7A)
    addiu $at, $at, %lo(D_80151A7A)
    addu $at, $at, $a0
    sh $v1, 0x0($at)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800C31E8
     addiu $a2, $a2, 0x34
.L800C324C:
    andi $v1, $t1, 0xFF
    sll $v1, $v1, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800C327C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C328C VanishTurningTask
# WHAT IT DOES: Task: a unit goes in red while its parts turn, over 14 pictures.
# HOW: Its movement stops first. The first picture prepares it and is already one of them.
# Entry: nothing. Exit: nothing.
.section .text.VanishTurningTask, "ax", @progbits
.globl VanishTurningTask
VanishTurningTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    beq $a0, $zero, .L800C32D0
     ori $v0, $zero, 0x1
    beq $a0, $v0, .L800C33CC
     nop
    j .L800C33DC
     nop
.L800C32D0:
    ori $v0, $zero, 0xE
    ori $a1, $zero, 0x16
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal PlayVanishSound
     andi $a0, $s0, 0xFF
    addu $a0, $s0, $zero
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x3
    lui $at, %hi(D_80151233)
    addiu $at, $at, %lo(D_80151233)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0xF8
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    ori $v1, $zero, 0x800
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal MakeActorTransparent
     nop
.L800C33CC:
    lui $a0, %hi(current_effect_task)
    lbu $a0, %lo(current_effect_task)($a0)
    jal StepVanishTurning
     nop
.L800C33DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C33F0 StepVanishFade
# WHAT IT DOES: Fades a unit on by one picture.
# HOW: The red goes and the unit gets clearer. At the end it is free again.
# Entry: the task. Exit: nothing.
.section .text.StepVanishFade, "ax", @progbits
.globl StepVanishFade
StepVanishFade:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    sll $a2, $a0, 5
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a2
    lh $a1, 0x0($at)
    bne $v0, $zero, .L800C34E0
     sll $v1, $a1, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x7F
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFFDF
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    jal ResetActorPlace
     andi $a0, $a1, 0xFF
    j .L800C3568
     nop
.L800C34E0:
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    addiu $v1, $v1, 0x80
    addiu $a0, $a0, 0xF0
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
.L800C3568:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C3578 VanishFadeTask
# WHAT IT DOES: Task: a unit fades away in red over 14 pictures.
# HOW: The first picture prepares it and is already one of them.
# Entry: nothing. Exit: nothing.
.section .text.VanishFadeTask, "ax", @progbits
.globl VanishFadeTask
VanishFadeTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    beq $a0, $zero, .L800C35BC
     ori $v0, $zero, 0x1
    beq $a0, $v0, .L800C3690
     nop
    j .L800C36A0
     nop
.L800C35BC:
    ori $v0, $zero, 0xE
    ori $a1, $zero, 0x16
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal PlayVanishSound
     andi $a0, $s0, 0xFF
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0xF8
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    ori $v1, $zero, 0x800
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal MakeActorTransparent
     nop
.L800C3690:
    lui $a0, %hi(current_effect_task)
    lbu $a0, %lo(current_effect_task)($a0)
    jal StepVanishFade
     nop
.L800C36A0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C36B4 StepVanishScatter
# WHAT IT DOES: Lets a unit that falls apart go on by one picture.
# HOW: The red goes until none is left, the unit gets clearer, every part turns on all axes by a sixteenth of a turn and
#      falls off by the table of steps. At the end the unit is free again.
# Entry: the task. Exit: nothing.
.section .text.StepVanishScatter, "ax", @progbits
.globl StepVanishScatter
StepVanishScatter:
    addiu $sp, $sp, -0x20
    addu $t1, $a0, $zero
    andi $v0, $t1, 0xFF
    sll $a3, $v0, 5
    sw $ra, 0x18($sp)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a3
    lh $a1, 0x0($at)
    bne $v0, $zero, .L800C37A8
     sll $v0, $a1, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x7F
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFFDF
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    jal ResetActorPlace
     andi $a0, $a1, 0xFF
    j .L800C3940
     nop
.L800C37A8:
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    beq $a0, $zero, .L800C3810
     addu $a2, $zero, $zero
    addiu $v0, $a0, 0xF0
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800C3810:
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800C3910
     nop
    addu $t0, $a3, $zero
    lui $t2, %hi(vanishScatterSteps)
    addiu $t2, $t2, %lo(vanishScatterSteps)
    addu $a3, $v1, $zero
    addu $a1, $v1, $zero
.L800C3840:
    addiu $a2, $a2, 0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $t0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151A7A)
    addiu $at, $at, %lo(D_80151A7A)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    sll $v0, $v0, 1
    addu $v0, $v0, $t2
    lhu $a0, 0x0($v0)
    lui $at, %hi(D_80151A78)
    addiu $at, $at, %lo(D_80151A78)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    addiu $v1, $v1, 0x100
    lui $at, %hi(D_80151A7A)
    addiu $at, $at, %lo(D_80151A7A)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    lui $at, %hi(D_80151A82)
    addiu $at, $at, %lo(D_80151A82)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_80151A78)
    addiu $at, $at, %lo(D_80151A78)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A7C)
    addiu $at, $at, %lo(D_80151A7C)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A82)
    addiu $at, $at, %lo(D_80151A82)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_80151A7C)
    addiu $at, $at, %lo(D_80151A7C)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $a3
    lh $v0, 0x0($at)
    nop
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800C3840
     addiu $a1, $a1, 0x34
.L800C3910:
    andi $v1, $t1, 0xFF
    sll $v1, $v1, 5
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800C3940:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C3950 VanishScatterTask
# WHAT IT DOES: Task: a unit falls apart over 14 pictures.
# HOW: The task says how red it starts. The first picture prepares it and is already one of them.
# Entry: nothing. Exit: nothing.
.section .text.VanishScatterTask, "ax", @progbits
.globl VanishScatterTask
VanishScatterTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    beq $a0, $zero, .L800C3994
     ori $v0, $zero, 0x1
    beq $a0, $v0, .L800C3A7C
     nop
    j .L800C3A8C
     nop
.L800C3994:
    ori $v0, $zero, 0xE
    ori $a1, $zero, 0x16
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal PlayVanishSound
     andi $a0, $s0, 0xFF
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    ori $a0, $zero, 0x800
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    jal MakeActorTransparent
     addu $a0, $s0, $zero
.L800C3A7C:
    lui $a0, %hi(currentActorTask)
    lbu $a0, %lo(currentActorTask)($a0)
    jal StepVanishScatter
     nop
.L800C3A8C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C3AA0 StepVanishFlatten
# WHAT IT DOES: Presses a unit flat on by one picture.
# HOW: The red goes, the unit gets clearer, wider and lower by a sixteenth. At the end it is free again.
# Entry: the task. Exit: nothing.
.section .text.StepVanishFlatten, "ax", @progbits
.globl StepVanishFlatten
StepVanishFlatten:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    sll $a2, $a0, 5
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a2
    lh $a1, 0x0($at)
    bne $v0, $zero, .L800C3B90
     sll $v1, $a1, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x7F
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFFDF
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    jal ResetActorPlace
     andi $a0, $a1, 0xFF
    j .L800C3C98
     nop
.L800C3B90:
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    addiu $v1, $v1, 0x80
    addiu $a0, $a0, 0xF0
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $at, %hi(D_80151238)
    addiu $at, $at, %lo(D_80151238)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_8015123C)
    addiu $at, $at, %lo(D_8015123C)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_80151238)
    addiu $at, $at, %lo(D_80151238)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8015123A)
    addiu $at, $at, %lo(D_8015123A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    addiu $a0, $a0, 0x100
    lui $at, %hi(D_8015123C)
    addiu $at, $at, %lo(D_8015123C)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    addiu $v0, $v0, -0x100
    lui $at, %hi(D_8015123A)
    addiu $at, $at, %lo(D_8015123A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
.L800C3C98:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C3CA8 VanishFlattenTask
# WHAT IT DOES: Task: a unit is pressed flat on the ground over 14 pictures.
# HOW: The first picture prepares it and is already one of them.
# Entry: nothing. Exit: nothing.
.section .text.VanishFlattenTask, "ax", @progbits
.globl VanishFlattenTask
VanishFlattenTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    beq $a0, $zero, .L800C3CEC
     ori $v0, $zero, 0x1
    beq $a0, $v0, .L800C3DC0
     nop
    j .L800C3DD0
     nop
.L800C3CEC:
    ori $v0, $zero, 0xE
    ori $a1, $zero, 0x16
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal PlayVanishSound
     andi $a0, $s0, 0xFF
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0xF8
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    ori $v1, $zero, 0x800
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal MakeActorTransparent
     nop
.L800C3DC0:
    lui $a0, %hi(current_effect_task)
    lbu $a0, %lo(current_effect_task)($a0)
    jal StepVanishFlatten
     nop
.L800C3DD0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C3DE4 ShakeVanishingBossTask
# WHAT IT DOES: Drawing task: shakes a unit of the great enemies while it vanishes.
# HOW: It stands 64 before and behind its place in turn. The first picture and the one six later are lit up in white.
# Entry: nothing. Exit: nothing.
.section .text.ShakeVanishingBossTask, "ax", @progbits
.globl ShakeVanishingBossTask
ShakeVanishingBossTask:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    bne $a0, $zero, .L800C3E44
     addu $s1, $v0, $zero
    addiu $v0, $zero, -0x1
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800C3F2C
     nop
.L800C3E44:
    ori $v0, $zero, 0x3A
    beq $a0, $v0, .L800C3E5C
     ori $a1, $zero, 0xFA
    ori $v0, $zero, 0x40
    bne $a0, $v0, .L800C3E74
     sll $a0, $s1, 5
.L800C3E5C:
    ori $a0, $zero, 0xFA
    jal AddScreenColour
     ori $a2, $zero, 0xFA
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    sll $a0, $s1, 5
.L800C3E74:
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800C3EC4
     sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sll $v1, $v1, 2
    j .L800C3EF0
     addiu $v0, $v0, 0x40
.L800C3EC4:
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sll $v1, $v1, 2
    addiu $v0, $v0, -0x40
.L800C3EF0:
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v1, $s1, 5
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
.L800C3F2C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C3F44 StepVanishBoss
# WHAT IT DOES: Fades a great enemy on by one picture.
# HOW: The red goes and the unit gets clearer, both slowly. The last picture leaves it invisible and free again.
# Entry: the task. Exit: nothing.
.section .text.StepVanishBoss, "ax", @progbits
.globl StepVanishBoss
StepVanishBoss:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    sll $a2, $a0, 5
    ori $v1, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a2
    lh $a1, 0x0($at)
    bne $v0, $v1, .L800C405C
     sll $v1, $a1, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x7F
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFFDF
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    jal ResetActorPlace
     andi $a0, $a1, 0xFF
    j .L800C40E4
     nop
.L800C405C:
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    addiu $v1, $v1, 0x20
    addiu $a0, $a0, 0xFC
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
.L800C40E4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C40F4 VanishBossTask
# WHAT IT DOES: Task: a great enemy shakes and fades away in red over 64 pictures.
# HOW: A drawing task shakes it. The first picture prepares both and is already one of them.
# Entry: nothing. Exit: nothing.
.section .text.VanishBossTask, "ax", @progbits
.globl VanishBossTask
VanishBossTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    beq $a0, $zero, .L800C413C
     ori $v0, $zero, 0x1
    beq $a0, $v0, .L800C4264
     nop
    j .L800C4274
     nop
.L800C413C:
    ori $s1, $zero, 0x40
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    ori $a1, $zero, 0x1C0
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $s1, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal PlayVanishSound
     andi $a0, $s0, 0xFF
    lui $a0, %hi(ShakeVanishingBossTask)
    addiu $a0, $a0, %lo(ShakeVanishingBossTask)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $a1, $v1, 5
    subu $a1, $a1, $v1
    sll $a1, $a1, 3
    subu $a1, $a1, $s0
    sll $a1, $a1, 2
    lui $at, %hi(D_801621F8)
    addiu $at, $at, %lo(D_801621F8)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lui $at, %hi(D_801621F4)
    addiu $at, $at, %lo(D_801621F4)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a1
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801621FA)
    addiu $at, $at, %lo(D_801621FA)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x800
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $a1
    sb $zero, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    jal MakeActorTransparent
     addu $a0, $s0, $zero
.L800C4264:
    lui $a0, %hi(current_effect_task)
    lbu $a0, %lo(current_effect_task)($a0)
    jal StepVanishBoss
     nop
.L800C4274:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C428C StepVanishThin
# WHAT IT DOES: Fades a unit without width on by one picture.
# HOW: White goes to nothing, the unit gets clearer and turns by a sixteenth of a turn. At the end it is free again.
# Entry: the task. Exit: nothing.
.section .text.StepVanishThin, "ax", @progbits
.globl StepVanishThin
StepVanishThin:
    andi $a0, $a0, 0xFF
    sll $a2, $a0, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a2
    lh $a1, 0x0($at)
    bne $v0, $zero, .L800C436C
     sll $v0, $a1, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x7F
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFFDF
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L800C44AC
     nop
.L800C436C:
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addiu $a0, $a0, 0xF8
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addiu $v0, $v0, 0xF8
    addiu $a0, $a0, 0xF8
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    ori $a0, $zero, 0x1000
    lui $at, %hi(D_80151238)
    addiu $at, $at, %lo(D_80151238)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8015123A)
    addiu $at, $at, %lo(D_8015123A)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_8015123C)
    addiu $at, $at, %lo(D_8015123C)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
.L800C44AC:
    jr $ra
     nop

# @routine battle 800C44B4 VanishThinTask
# WHAT IT DOES: Task: a unit becomes a turning sheet of light and fades over 16 pictures.
# HOW: The first picture prepares it and is already one of them.
# Entry: nothing. Exit: nothing.
.section .text.VanishThinTask, "ax", @progbits
.globl VanishThinTask
VanishThinTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    beq $a0, $zero, .L800C44F8
     ori $v0, $zero, 0x1
    beq $a0, $v0, .L800C45C8
     nop
    j .L800C45D8
     nop
.L800C44F8:
    ori $v0, $zero, 0x10
    ori $a1, $zero, 0x16
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal PlayVanishSound
     andi $a0, $s0, 0xFF
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x80
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal MakeActorTransparent
     nop
.L800C45C8:
    lui $a0, %hi(current_effect_task)
    lbu $a0, %lo(current_effect_task)($a0)
    jal StepVanishThin
     nop
.L800C45D8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C45EC StepVanishRise
# WHAT IT DOES: Fades a unit without depth on by one picture.
# HOW: White goes to nothing, the unit gets clearer and rises by 128. At the end it is free again.
# Entry: the task. Exit: nothing.
.section .text.StepVanishRise, "ax", @progbits
.globl StepVanishRise
StepVanishRise:
    andi $a0, $a0, 0xFF
    sll $a2, $a0, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $a2
    lh $a1, 0x0($at)
    bne $v0, $zero, .L800C46CC
     sll $v0, $a1, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x7F
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFFDF
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L800C480C
     nop
.L800C46CC:
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addiu $a0, $a0, 0xF8
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    lbu $a0, 0x0($at)
    addiu $v0, $v0, 0xF8
    addiu $a0, $a0, 0xF8
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    sb $a0, 0x0($at)
    ori $a0, $zero, 0x1000
    lui $at, %hi(D_80151238)
    addiu $at, $at, %lo(D_80151238)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_8015123A)
    addiu $at, $at, %lo(D_8015123A)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_8015123C)
    addiu $at, $at, %lo(D_8015123C)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
.L800C480C:
    jr $ra
     nop

# @routine battle 800C4814 VanishRiseTask
# WHAT IT DOES: Task: a unit becomes a sheet of light and rises while it fades over 16 pictures.
# HOW: The first picture prepares it and is already one of them.
# Entry: nothing. Exit: nothing.
.section .text.VanishRiseTask, "ax", @progbits
.globl VanishRiseTask
VanishRiseTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    nop
    beq $a0, $zero, .L800C4858
     ori $v0, $zero, 0x1
    beq $a0, $v0, .L800C4928
     nop
    j .L800C4938
     nop
.L800C4858:
    ori $v0, $zero, 0x10
    ori $a1, $zero, 0x16
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    lh $s0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $v1
    lbu $a2, 0x0($at)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8016297A)
    addiu $at, $at, %lo(D_8016297A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal PlayVanishSound
     andi $a0, $s0, 0xFF
    addu $a0, $s0, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x80
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal MakeActorTransparent
     nop
.L800C4928:
    lui $a0, %hi(current_effect_task)
    lbu $a0, %lo(current_effect_task)($a0)
    jal StepVanishRise
     nop
.L800C4938:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
