# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C1394 DrawActorTurningMark
# WHAT IT DOES: Draws the mark that turns over a unit.
# HOW: The mark is the unit's last part. It stands at the unit's height and turns by a thirty-second of a turn each
#      picture.
# Entry: the unit. Exit: nothing.
.section .text.DrawActorTurningMark, "ax", @progbits
.globl DrawActorTurningMark
DrawActorTurningMark:
    addiu $sp, $sp, -0x18
    andi $a1, $a0, 0xFF
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    sw $s0, 0x10($sp)
    lui $s0, %hi(actor_part_nodes)
    addiu $s0, $s0, %lo(actor_part_nodes)
    addu $s0, $v1, $s0
    addiu $a0, $s0, 0xA14
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addiu $s0, $s0, 0x9F4
    sw $ra, 0x14($sp)
    lui $at, %hi(D_80151622)
    addiu $at, $at, %lo(D_80151622)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    lui $at, %hi(D_8015286A)
    addiu $at, $at, %lo(D_8015286A)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x80
    lui $at, %hi(D_80152872)
    addiu $at, $at, %lo(D_80152872)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_8015286A)
    addiu $at, $at, %lo(D_8015286A)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    jal ApplyChildMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a0, $a0, 0x20
    lui $v0, %hi(turnMarkModel)
    addiu $v0, $v0, %lo(turnMarkModel)
    lui $at, %hi(D_1F800020)
    sw $v0, %lo(D_1F800020)($at)
    ori $v0, $zero, 0x90
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    ori $v0, $zero, 0x20
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    lui $at, %hi(D_1F80002E)
    sh $zero, %lo(D_1F80002E)($at)
    lui $at, %hi(D_1F80002A)
    sh $zero, %lo(D_1F80002A)($at)
    lui $at, %hi(D_1F800028)
    sh $zero, %lo(D_1F800028)($at)
    lui $at, %hi(D_1F80002C)
    sh $v0, %lo(D_1F80002C)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C14C0 DrawActorStatusMarks
# WHAT IT DOES: Draws what stands over a unit: a countdown, the picture of its state, the mark of a unit that is chosen
#      for.
# HOW: A death sentence comes before slow numbness, both before sleep, and that before silence. The mark shows over the
#      member whose commands are open and over the enemy it controls.
# Entry: the unit; nothing is done for the place of the summons. Exit: nothing.
.section .text.DrawActorStatusMarks, "ax", @progbits
.globl DrawActorStatusMarks
DrawActorStatusMarks:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    andi $a0, $s1, 0xFF
    ori $v0, $zero, 0x3
    sw $ra, 0x18($sp)
    beq $a0, $v0, .L800C1684
     sw $s0, 0x10($sp)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800C15D0
     andi $s0, $s1, 0xFF
    sll $v1, $a0, 4
    lui $at, %hi(D_80163AC0)
    addiu $at, $at, %lo(D_80163AC0)
    addu $at, $at, $v1
    lw $a1, 0x0($at)
    lui $v0, 0x20
    and $v0, $a1, $v0
    beq $v0, $zero, .L800C1560
     andi $v0, $a1, 0x2000
    lui $at, %hi(D_80163AB6)
    addiu $at, $at, %lo(D_80163AB6)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal DrawActorCountdown
     nop
    j .L800C15D4
     sll $v0, $s0, 1
.L800C1560:
    beq $v0, $zero, .L800C1588
     sll $v0, $a0, 3
    lui $at, %hi(D_80163AB7)
    addiu $at, $at, %lo(D_80163AB7)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal DrawActorCountdown
     andi $s0, $s1, 0xFF
    j .L800C15D4
     sll $v0, $s0, 1
.L800C1588:
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x4
    bne $v0, $zero, .L800C15C4
     ori $a1, $zero, 0xE0
    andi $v0, $v1, 0x80
    beq $v0, $zero, .L800C15CC
     ori $a1, $zero, 0xEF
.L800C15C4:
    jal DrawActorStatusPicture
     nop
.L800C15CC:
    andi $s0, $s1, 0xFF
.L800C15D0:
    sll $v0, $s0, 1
.L800C15D4:
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800C1684
     nop
    jal GetBattleWindowState
     ori $a0, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800C1644
     nop
    lui $a0, %hi(commandMember)
    lbu $a0, %lo(commandMember)($a0)
    nop
    bne $a0, $s0, .L800C1644
     nop
    jal DrawActorTurningMark
     nop
.L800C1644:
    jal GetBattleWindowState
     ori $a0, $zero, 0x13
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800C1684
     nop
    lui $v0, %hi(manipulatedEnemy)
    lbu $v0, %lo(manipulatedEnemy)($v0)
    nop
    addiu $a0, $v0, 0x4
    andi $v0, $s1, 0xFF
    bne $a0, $v0, .L800C1684
     nop
    jal DrawActorTurningMark
     nop
.L800C1684:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C169C ChooseStatusColour
# WHAT IT DOES: Chooses the colour a unit has by its states.
# HOW: The first state that has a colour counts. With one the unit also pulses, without one it stops to.
# Entry: the unit. Exit: the line of statusColours[], 0 for none.
.section .text.ChooseStatusColour, "ax", @progbits
.globl ChooseStatusColour
ChooseStatusColour:
    andi $a0, $a0, 0xFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a1, $v0, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    ori $a2, $v0, 0x8
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a1
    sb $a2, 0x0($at)
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x2000
    bne $v0, $zero, .L800C1798
     ori $v0, $zero, 0xA
    andi $v0, $v1, 0x4000
    bne $v0, $zero, .L800C1798
     ori $v0, $zero, 0x5
    andi $v0, $v1, 0x8
    bne $v0, $zero, .L800C1798
     ori $v0, $zero, 0x1
    lui $v0, 0x80
    and $v0, $v1, $v0
    bne $v0, $zero, .L800C1798
     ori $v0, $zero, 0x3
    lui $v0, 0x100
    and $v0, $v1, $v0
    bne $v0, $zero, .L800C1798
     ori $v0, $zero, 0x6
    lui $v0, 0x400
    and $v0, $v1, $v0
    bne $v0, $zero, .L800C1798
     ori $v0, $zero, 0x8
    andi $v0, $v1, 0x8000
    bne $v0, $zero, .L800C1798
     ori $v0, $zero, 0x9
    lui $v0, 0x40
    and $v0, $v1, $v0
    bne $v0, $zero, .L800C1794
     andi $v0, $a2, 0xF7
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    j .L800C1798
     addu $v0, $zero, $zero
.L800C1794:
    ori $v0, $zero, 0x7
.L800C1798:
    jr $ra
     nop

# @routine battle 800C17A0 SetStatusColour
# WHAT IT DOES: Gives a unit a colour of the table.
# HOW: The line's kind says how clear the unit is; the pulse starts again.
# Entry: the unit, the line of statusColours[]. Exit: nothing.
.section .text.SetStatusColour, "ax", @progbits
.globl SetStatusColour
SetStatusColour:
    sll $v0, $a1, 2
    lui $at, %hi(statusColours)
    addiu $at, $at, %lo(statusColours)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C1820
     sll $v0, $a0, 1
    slti $v0, $v1, 0x2
    beq $v0, $zero, .L800C17DC
     nop
    beq $v1, $zero, .L800C17F0
     sll $v1, $a0, 1
    j .L800C1870
     sll $v0, $a0, 1
.L800C17DC:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C1840
     sll $v0, $a0, 1
    j .L800C1874
     addu $v0, $v0, $a0
.L800C17F0:
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF4)
    addiu $at, $at, %lo(D_80151CF4)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    j .L800C1870
     sll $v0, $a0, 1
.L800C1820:
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    j .L800C185C
     ori $v0, $zero, 0x800
.L800C1840:
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    ori $v0, $zero, 0xC00
.L800C185C:
    lui $at, %hi(D_80151CF4)
    addiu $at, $at, %lo(D_80151CF4)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    sll $v0, $a0, 1
.L800C1870:
    addu $v0, $v0, $a0
.L800C1874:
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $a1, 2
    lui $at, %hi(D_800EA725)
    addiu $at, $at, %lo(D_800EA725)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D08)
    addiu $at, $at, %lo(D_80151D08)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_800EA726)
    addiu $at, $at, %lo(D_800EA726)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151D09)
    addiu $at, $at, %lo(D_80151D09)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_800EA727)
    addiu $at, $at, %lo(D_800EA727)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    lui $at, %hi(D_80151D04)
    addiu $at, $at, %lo(D_80151D04)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_80151D0A)
    addiu $at, $at, %lo(D_80151D0A)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    jr $ra
     nop

# @routine battle 800C1908 UpdateActorStatusLook
# WHAT IT DOES: Makes a unit look and move as its states ask.
# HOW: Colour, frog and small forms change only when the rules have asked for it. A unit of stone stops; else haste, slow,
#      stop and paralysis set the speed. A confused unit turns round and round and a controlled one turns its back, both
#      only while they stand idle. A coloured unit pulses over 32 pictures.
# Entry: the unit. Exit: nothing.
.section .text.UpdateActorStatusLook, "ax", @progbits
.globl UpdateActorStatusLook
UpdateActorStatusLook:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x10($sp)
    andi $s0, $s2, 0xFF
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $s0
    sw $s1, 0x14($sp)
    sll $s1, $v1, 2
    sw $ra, 0x1C($sp)
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800C19D8
     sltiu $v0, $s0, 0x4
    beq $v0, $zero, .L800C198C
     sll $v0, $s0, 4
    lui $at, %hi(D_80163ABC)
    addiu $at, $at, %lo(D_80163ABC)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    sll $v0, $s0, 2
    lui $at, %hi(memberStatusShown)
    addiu $at, $at, %lo(memberStatusShown)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
.L800C198C:
    jal UpdateActorFrogForm
     addu $a0, $s0, $zero
    jal UpdateActorSmallForm
     addu $a0, $s0, $zero
    jal ChooseStatusColour
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetStatusColour
     addu $a1, $v0, $zero
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xDF
    lui $at, %hi(D_80151D1E)
    addiu $at, $at, %lo(D_80151D1E)
    addu $at, $at, $s1
    sb $v0, 0x0($at)
.L800C19D8:
    andi $a1, $s2, 0xFF
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $a0, $v0, 2
    lui $at, %hi(D_80151631)
    addiu $at, $at, %lo(D_80151631)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C1D70
     nop
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4000
    beq $v0, $zero, .L800C1A44
     ori $v0, $zero, 0x3
    lui $at, %hi(D_8015162F)
    addiu $at, $at, %lo(D_8015162F)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    j .L800C1D70
     nop
.L800C1A44:
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    lui $at, %hi(D_8015162F)
    addiu $at, $at, %lo(D_8015162F)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800C1A80
     ori $v0, $zero, 0x1
    lui $at, %hi(D_8015162F)
    addiu $at, $at, %lo(D_8015162F)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800C1A80:
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x200
    beq $v0, $zero, .L800C1AB0
     ori $v0, $zero, 0x2
    lui $at, %hi(D_8015162F)
    addiu $at, $at, %lo(D_8015162F)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800C1AB0:
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L800C1AE4
     lui $v1, 0x200
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8015162F)
    addiu $at, $at, %lo(D_8015162F)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800C1AE4:
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800C1B14
     ori $v0, $zero, 0x3
    lui $at, %hi(D_8015162F)
    addiu $at, $at, %lo(D_8015162F)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800C1B14:
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800C1BA0
     sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $a0, $v0, 2
    lui $at, %hi(D_80151CE2)
    addiu $at, $at, %lo(D_80151CE2)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(actorIdleAnimations)
    addiu $at, $at, %lo(actorIdleAnimations)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800C1BA0
     nop
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x100
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800C1BA0:
    andi $a0, $s2, 0xFF
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $v1, 0x40
    and $v0, $v0, $v1
    beq $v0, $zero, .L800C1C64
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a1, $v0, 2
    lui $at, %hi(D_80151CE2)
    addiu $at, $at, %lo(D_80151CE2)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    lui $at, %hi(actorIdleAnimations)
    addiu $at, $at, %lo(actorIdleAnimations)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    bne $v1, $v0, .L800C1C64
     nop
    lui $at, %hi(D_80151CF8)
    addiu $at, $at, %lo(D_80151CF8)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800C1C50
     ori $v0, $zero, 0x800
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800C1C68
     sll $v1, $a0, 1
.L800C1C50:
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    andi $a0, $s2, 0xFF
.L800C1C64:
    sll $v1, $a0, 1
.L800C1C68:
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v1, $v0, 2
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800C1D70
     nop
    lui $at, %hi(D_80151D04)
    addiu $at, $at, %lo(D_80151D04)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x10
    beq $v0, $zero, .L800C1CD8
     nop
    lui $at, %hi(D_80151CF4)
    addiu $at, $at, %lo(D_80151CF4)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    j .L800C1CF0
     addiu $v0, $v0, 0x80
.L800C1CD8:
    lui $at, %hi(D_80151CF4)
    addiu $at, $at, %lo(D_80151CF4)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x80
.L800C1CF0:
    lui $at, %hi(D_80151CF4)
    addiu $at, $at, %lo(D_80151CF4)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    andi $a0, $s2, 0xFF
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151D04)
    addiu $at, $at, %lo(D_80151D04)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80151D04)
    addiu $at, $at, %lo(D_80151D04)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $at, %hi(D_80151D04)
    addiu $at, $at, %lo(D_80151D04)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1F
    lui $at, %hi(D_80151D04)
    addiu $at, $at, %lo(D_80151D04)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
.L800C1D70:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800C1D8C DrawStatusPicture
# WHAT IT DOES: Draws a small picture of the battle texture at a place on the stage.
# HOW: The corners are projected. One that would come out smaller than 16 pixels is made 16 wide or high, and the texture
#      then goes one row further when both were too small.
# Entry: the list by depth, the place, the picture's corner in the texture. Exit: the end of the packets.
.section .text.DrawStatusPicture, "ax", @progbits
.globl DrawStatusPicture
DrawStatusPicture:
    addiu $sp, $sp, -0x48
    sw $s6, 0x40($sp)
    addu $s6, $a0, $zero
    sw $s0, 0x28($sp)
    addu $s0, $a1, $zero
    sw $s4, 0x38($sp)
    lui $s4, 0x1F80
    ori $s4, $s4, 0x10
    sw $s5, 0x3C($sp)
    lui $s5, 0x1F80
    sw $s1, 0x2C($sp)
    lui $s1, %hi(battle_packet_pointer)
    lw $s1, %lo(battle_packet_pointer)($s1)
    ori $s5, $s5, 0x14
    sw $s3, 0x34($sp)
    addu $s3, $a2, $zero
    sw $s2, 0x30($sp)
    addu $s2, $a3, $zero
    sw $ra, 0x44($sp)
    jal SetPolyFT4
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x100
    ori $a1, $zero, 0x1E1
    ori $v0, $zero, 0x3F
    jal GetClut
     sh $v0, 0x16($s1)
    addu $a0, $s0, $zero
    lui $s0, %hi(D_800E82CC)
    addiu $s0, $s0, %lo(D_800E82CC)
    addu $a1, $s0, $zero
    lui $a2, 0x1F80
    ori $a2, $a2, 0x8
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s1)
    sb $v0, 0x5($s1)
    jal RotTrans
     sb $v0, 0x6($s1)
    addiu $s0, $s0, -0x14
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, 0x1F80
    ori $v1, $v1, 0x8
    lui $a0, %hi(statusPictureCorners)
    addiu $a0, $a0, %lo(statusPictureCorners)
    addiu $a1, $a0, 0x8
    addiu $a2, $a0, 0x10
    addiu $v0, $s1, 0x8
    sw $zero, 0x0($s5)
    sw $zero, 0x0($s4)
    sw $v0, 0x10($sp)
    addiu $v0, $s1, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s1, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s1, 0x20
    lui $s0, %hi(D_1F800000)
    addiu $a3, $a0, 0x18
    sw $v0, 0x1C($sp)
    sw $s0, 0x20($sp)
    jal RotAverage4
     sw $v1, 0x24($sp)
    lh $v1, 0x10($s1)
    lh $a0, 0x8($s1)
    nop
    subu $v1, $v1, $a0
    sw $v1, %lo(D_1F800000)($s0)
    slti $v1, $v1, 0x10
    beq $v1, $zero, .L800C1ECC
     addu $a1, $v0, $zero
    lhu $v0, 0x10($s1)
    lhu $v1, 0x20($s1)
    addiu $v0, $v0, -0xF
    addiu $v1, $v1, -0xF
    sh $v0, 0x8($s1)
    ori $v0, $zero, 0x1
    sh $v1, 0x18($s1)
    sw $v0, 0x0($s4)
.L800C1ECC:
    lh $v0, 0x1A($s1)
    lh $v1, 0xA($s1)
    nop
    subu $v0, $v0, $v1
    sw $v0, %lo(D_1F800000)($s0)
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L800C1F08
     nop
    lhu $v0, 0x1A($s1)
    nop
    addiu $v0, $v0, -0x10
    sh $v0, 0x12($s1)
    sh $v0, 0xA($s1)
    ori $v0, $zero, 0x1
    sw $v0, 0x0($s5)
.L800C1F08:
    lw $v1, 0x0($s4)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800C1F38
     addu $v0, $s3, $zero
    lw $v0, 0x0($s5)
    nop
    bne $v0, $v1, .L800C1F38
     addu $v0, $s3, $zero
    addiu $v1, $v0, 0xF
    sb $v0, 0x1C($s1)
    j .L800C1F44
     addiu $v0, $s2, 0x10
.L800C1F38:
    addiu $v1, $v0, 0xF
    sb $v0, 0x1C($s1)
    addiu $v0, $s2, 0xF
.L800C1F44:
    sb $s3, 0xC($s1)
    sb $s2, 0xD($s1)
    sb $v1, 0x14($s1)
    sb $s2, 0x15($s1)
    sb $v0, 0x1D($s1)
    sb $v1, 0x24($s1)
    sb $v0, 0x25($s1)
    sra $a1, $a1, 2
    slti $v0, $a1, 0x2
    bne $v0, $zero, .L800C1F88
     ori $a0, $zero, 0x2
    addu $a0, $a1, $zero
    slti $v0, $a0, 0x1001
    bne $v0, $zero, .L800C1F8C
     lui $a1, 0xFF
    j .L800C1F8C
     ori $a0, $zero, 0x1000
.L800C1F88:
    lui $a1, 0xFF
.L800C1F8C:
    ori $a1, $a1, 0xFFFF
    sll $a0, $a0, 2
    addu $a0, $a0, $s6
    lui $a2, 0xFF00
    lw $v0, 0x0($a0)
    lw $v1, 0x0($s1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    lw $a0, 0x0($a0)
    addiu $v0, $s1, 0x28
    lw $v1, 0x0($a0)
    and $a1, $s1, $a1
    and $v1, $v1, $a2
    or $v1, $v1, $a1
    sw $v1, 0x0($a0)
    lw $ra, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine battle 800C2000 DrawActorStatusPicture
# WHAT IT DOES: Draws the picture of a state over a unit.
# HOW: It stands over the unit's first part. Four pictures lie side by side; the next one comes every eight drawings,
#      counted for all units together.
# Entry: the unit, the row of the pictures in the texture. Exit: nothing.
.section .text.DrawActorStatusPicture, "ax", @progbits
.globl DrawActorStatusPicture
DrawActorStatusPicture:
    addiu $sp, $sp, -0x18
    andi $a0, $a0, 0xFF
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $a2, %hi(statusPicturePlace)
    lw $a2, %lo(statusPicturePlace)($a2)
    sll $a3, $a1, 16
    sw $ra, 0x10($sp)
    lui $at, %hi(D_80151E7C)
    addiu $at, $at, %lo(D_80151E7C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    sra $a3, $a3, 16
    sh $v0, 0x0($a2)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151626)
    addiu $at, $at, %lo(D_80151626)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a1, $a2, $zero
    sh $v0, 0x2($a2)
    lui $v0, %hi(statusPictureCounter)
    lhu $v0, %lo(statusPictureCounter)($v0)
    lui $at, %hi(D_80151E80)
    addiu $at, $at, %lo(D_80151E80)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    srl $v0, $v0, 3
    andi $v0, $v0, 0x3
    sh $v1, 0x4($a2)
    lui $at, %hi(statusPictureU)
    addiu $at, $at, %lo(statusPictureU)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    jal DrawStatusPicture
     addiu $a0, $a0, 0x70
    lui $v1, %hi(statusPictureCounter)
    lhu $v1, %lo(statusPictureCounter)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    addiu $v1, $v1, 0x1
    lui $at, %hi(statusPictureCounter)
    sh $v1, %lo(statusPictureCounter)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C20E8 SplitCountdownDigits
# WHAT IT DOES: Takes a number apart into four digits.
# HOW: From the last digit to the first.
# Entry: the number, the four digits. Exit: nothing.
.section .text.SplitCountdownDigits, "ax", @progbits
.globl SplitCountdownDigits
SplitCountdownDigits:
    addu $t0, $a1, $zero
    addu $a2, $zero, $zero
    ori $t1, $zero, 0x3
    lui $a3, 0x6666
    ori $a3, $a3, 0x6667
.L800C20FC:
    sll $v0, $a0, 16
    sra $a1, $v0, 16
    mult $a1, $a3
    subu $a0, $t1, $a2
    addiu $a2, $a2, 0x1
    sll $a0, $a0, 1
    addu $a0, $a0, $t0
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a1, $a1, $v0
    sh $a1, 0x0($a0)
    slti $v0, $a2, 0x4
    bne $v0, $zero, .L800C20FC
     addu $a0, $v1, $zero
    jr $ra
     nop

# @routine battle 800C2150 DrawActorCountdown
# WHAT IT DOES: Draws the countdown over a unit.
# HOW: It stands over the unit's first part and shows the last two digits.
# Entry: the unit, the number; 255 draws nothing. Exit: nothing.
.section .text.DrawActorCountdown, "ax", @progbits
.globl DrawActorCountdown
DrawActorCountdown:
    addiu $sp, $sp, -0x18
    addu $a2, $a1, $zero
    andi $a0, $a0, 0xFF
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    lui $a1, %hi(countdownPlace)
    lw $a1, %lo(countdownPlace)($a1)
    sll $v1, $v1, 2
    sw $ra, 0x10($sp)
    lui $at, %hi(D_80151E7C)
    addiu $at, $at, %lo(D_80151E7C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x0($a1)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151626)
    addiu $at, $at, %lo(D_80151626)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0x2($a1)
    lui $at, %hi(D_80151E80)
    addiu $at, $at, %lo(D_80151E80)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    andi $v1, $a2, 0xFF
    sh $v0, 0x4($a1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800C222C
     nop
    lui $a1, %hi(countdownDigits)
    addiu $a1, $a1, %lo(countdownDigits)
    jal SplitCountdownDigits
     andi $a0, $a2, 0xFF
    lui $a1, %hi(countdownPlace)
    lw $a1, %lo(countdownPlace)($a1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a2, %hi(D_800F4F0C)
    lbu $a2, %lo(D_800F4F0C)($a2)
    lui $a3, %hi(D_800F4F0E)
    lbu $a3, %lo(D_800F4F0E)($a3)
    jal DrawCountdownDigits
     addiu $a0, $a0, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800C222C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C223C DrawCountdownDigits
# WHAT IT DOES: Draws a number of two digits at a place on the stage.
# HOW: Each digit is a polygon of its own; one that would come out smaller than 8 pixels is made larger, away from the
#      other. The second packet starts 40 packets after the first, not one: the size in bytes is added to a typed pointer.
# Entry: the list by depth, the place, the two digits. Exit: the end of the packets.
.section .text.DrawCountdownDigits, "ax", @progbits
.globl DrawCountdownDigits
DrawCountdownDigits:
    lui $v0, %hi(battle_packet_pointer)
    lw $v0, %lo(battle_packet_pointer)($v0)
    addiu $sp, $sp, -0x60
    sw $s3, 0x44($sp)
    addu $s3, $a1, $zero
    sw $s7, 0x54($sp)
    addu $s7, $a2, $zero
    sw $fp, 0x58($sp)
    addu $fp, $a3, $zero
    sw $s1, 0x3C($sp)
    addu $s1, $zero, $zero
    sw $s2, 0x40($sp)
    ori $s2, $zero, 0x80
    sw $s0, 0x38($sp)
    addiu $s0, $sp, 0x28
    sw $ra, 0x5C($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $a0, 0x30($sp)
    sw $v0, 0x28($sp)
    addiu $v0, $v0, 0x640
    sw $v0, 0x2C($sp)
.L800C2298:
    lw $a0, 0x0($s0)
    jal SetPolyFT4
     addiu $s1, $s1, 0x1
    ori $a0, $zero, 0x100
    ori $a1, $zero, 0x1E7
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x3F
    jal GetClut
     sh $v0, 0x16($v1)
    lw $v1, 0x0($s0)
    nop
    sh $v0, 0xE($v1)
    lw $v0, 0x0($s0)
    nop
    sb $s2, 0x4($v0)
    lw $v0, 0x0($s0)
    nop
    sb $s2, 0x5($v0)
    lw $v0, 0x0($s0)
    nop
    sb $s2, 0x6($v0)
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800C2298
     addiu $s0, $s0, 0x4
    addu $a0, $s3, $zero
    lui $s0, %hi(D_800E82CC)
    addiu $s0, $s0, %lo(D_800E82CC)
    addu $a1, $s0, $zero
    lui $a2, 0x1F80
    jal RotTrans
     ori $a2, $a2, 0x8
    addiu $s0, $s0, -0x14
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s1, $zero, $zero
    lui $s6, %hi(D_1F800000)
    addu $s2, $zero, $zero
    lui $s5, %hi(countdownDigitCorners)
    addiu $s5, $s5, %lo(countdownDigitCorners)
    addiu $s4, $s5, 0x18
    addu $s3, $s5, $zero
    lui $at, %hi(D_1F800014)
    sw $zero, %lo(D_1F800014)($at)
    lui $at, %hi(D_1F800010)
    sw $zero, %lo(D_1F800010)($at)
.L800C2354:
    lui $a3, 0x1F80
    addiu $v0, $sp, 0x28
    addu $s0, $s2, $v0
    ori $a3, $a3, 0x8
    addu $a0, $s3, $zero
    sll $v1, $s1, 5
    lw $v0, 0x0($s0)
    addiu $a1, $s5, 0x8
    addiu $v0, $v0, 0x8
    sw $v0, 0x10($sp)
    lw $v0, 0x0($s0)
    addu $a1, $v1, $a1
    addiu $v0, $v0, 0x10
    sw $v0, 0x14($sp)
    lw $v0, 0x0($s0)
    addiu $a2, $s5, 0x10
    addiu $v0, $v0, 0x18
    sw $v0, 0x18($sp)
    lw $v0, 0x0($s0)
    addu $a2, $v1, $a2
    sw $a3, 0x24($sp)
    addu $a3, $s4, $zero
    sw $s6, 0x20($sp)
    addiu $v0, $v0, 0x20
    jal RotAverage4
     sw $v0, 0x1C($sp)
    lw $a0, 0x0($s0)
    nop
    lh $v1, 0x10($a0)
    lh $a0, 0x8($a0)
    nop
    subu $v1, $v1, $a0
    sw $v1, %lo(D_1F800000)($s6)
    slti $v1, $v1, 0x8
    beq $v1, $zero, .L800C245C
     addu $a2, $v0, $zero
    bne $s1, $zero, .L800C2420
     nop
    lw $v1, 0x28($sp)
    nop
    lhu $v0, 0x10($v1)
    nop
    addiu $v0, $v0, -0x7
    sh $v0, 0x8($v1)
    lw $v1, 0x28($sp)
    nop
    lhu $v0, 0x20($v1)
    nop
    addiu $v0, $v0, -0x7
    j .L800C2450
     sh $v0, 0x18($v1)
.L800C2420:
    lw $v1, 0x0($s0)
    nop
    lhu $v0, 0x8($v1)
    nop
    addiu $v0, $v0, 0x7
    sh $v0, 0x10($v1)
    lw $v1, 0x0($s0)
    nop
    lhu $v0, 0x18($v1)
    nop
    addiu $v0, $v0, 0x7
    sh $v0, 0x20($v1)
.L800C2450:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_1F800010)
    sw $v0, %lo(D_1F800010)($at)
.L800C245C:
    addiu $v0, $sp, 0x28
    addu $a0, $s2, $v0
    lw $v1, 0x0($a0)
    nop
    lh $v0, 0x1A($v1)
    lh $v1, 0xA($v1)
    nop
    subu $v0, $v0, $v1
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L800C24B4
     addiu $s2, $s2, 0x4
    lw $a0, 0x0($a0)
    nop
    lhu $v1, 0x1A($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    addiu $v1, $v1, -0x8
    sh $v1, 0x12($a0)
    sh $v1, 0xA($a0)
.L800C24B4:
    addiu $s4, $s4, 0x20
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L800C2354
     addiu $s3, $s3, 0x20
    lui $v1, %hi(D_1F800010)
    lw $v1, %lo(D_1F800010)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800C253C
     andi $v0, $s7, 0xFF
    lui $v0, %hi(D_1F800014)
    lw $v0, %lo(D_1F800014)($v0)
    nop
    bne $v0, $v1, .L800C253C
     andi $v0, $s7, 0xFF
    addiu $v0, $v0, 0x11
    lw $v1, 0x28($sp)
    sll $a1, $v0, 3
    sb $a1, 0xC($v1)
    lw $v0, 0x28($sp)
    nop
    sb $zero, 0xD($v0)
    lw $v0, 0x28($sp)
    addiu $v1, $a1, 0x7
    sb $v1, 0x14($v0)
    lw $v0, 0x28($sp)
    nop
    sb $zero, 0x15($v0)
    lw $v0, 0x28($sp)
    nop
    sb $a1, 0x1C($v0)
    lw $v0, 0x28($sp)
    j .L800C2584
     ori $a0, $zero, 0x8
.L800C253C:
    addiu $v0, $v0, 0x11
    lw $v1, 0x28($sp)
    sll $a1, $v0, 3
    sb $a1, 0xC($v1)
    lw $v0, 0x28($sp)
    nop
    sb $zero, 0xD($v0)
    lw $v0, 0x28($sp)
    addiu $v1, $a1, 0x7
    sb $v1, 0x14($v0)
    lw $v0, 0x28($sp)
    nop
    sb $zero, 0x15($v0)
    lw $v0, 0x28($sp)
    nop
    sb $a1, 0x1C($v0)
    lw $v0, 0x28($sp)
    ori $a0, $zero, 0x7
.L800C2584:
    sb $a0, 0x1D($v0)
    lw $v0, 0x28($sp)
    nop
    sb $v1, 0x24($v0)
    lw $v0, 0x28($sp)
    nop
    sb $a0, 0x25($v0)
    andi $v0, $fp, 0xFF
    addiu $v0, $v0, 0x11
    lw $v1, 0x2C($sp)
    sll $a1, $v0, 3
    sb $a1, 0xC($v1)
    lw $v0, 0x2C($sp)
    nop
    sb $zero, 0xD($v0)
    lw $v0, 0x2C($sp)
    addiu $v1, $a1, 0x7
    sb $v1, 0x14($v0)
    lw $v0, 0x2C($sp)
    nop
    sb $zero, 0x15($v0)
    lw $v0, 0x2C($sp)
    nop
    sb $a1, 0x1C($v0)
    lw $v0, 0x2C($sp)
    nop
    sb $a0, 0x1D($v0)
    lw $v0, 0x2C($sp)
    nop
    sb $v1, 0x24($v0)
    lw $v0, 0x2C($sp)
    nop
    sb $a0, 0x25($v0)
    sra $a2, $a2, 2
    slti $v0, $a2, 0x2
    bne $v0, $zero, .L800C2630
     ori $a0, $zero, 0x2
    addu $a0, $a2, $zero
    slti $v0, $a0, 0x1001
    bne $v0, $zero, .L800C2634
     lui $a2, 0xFF
    j .L800C2634
     ori $a0, $zero, 0x1000
.L800C2630:
    lui $a2, 0xFF
.L800C2634:
    ori $a2, $a2, 0xFFFF
    sll $a0, $a0, 2
    lui $a3, 0xFF00
    lw $t0, 0x30($sp)
    lw $a1, 0x2C($sp)
    addu $a0, $a0, $t0
    lw $v0, 0x0($a0)
    lw $v1, 0x0($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $a1, 0x0($a0)
    lw $v0, 0x2C($sp)
    lw $v1, 0x0($a1)
    and $v0, $v0, $a2
    and $v1, $v1, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $a1, 0x28($sp)
    lw $v0, 0x0($a0)
    lw $v1, 0x0($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $a0, 0x0($a0)
    lw $v0, 0x28($sp)
    lw $v1, 0x0($a0)
    and $v0, $v0, $a2
    and $v1, $v1, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lw $v0, 0x2C($sp)
    nop
    addiu $v0, $v0, 0x28
    sw $v0, 0x2C($sp)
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

# @routine battle 800C2704 DrawBattleTexturePiece
# WHAT IT DOES: Draws a flat piece of the battle texture on the screen.
# HOW: Sets the texture page and a sprite. The sprite lies 20 packets behind the page's packet, not one: the size in
#      bytes is added to a typed pointer.
# Entry: the layer, the place, the corner in the texture, width and height, bit 0 for the other palette. Exit: the end
#      of the   packets.
.section .text.DrawBattleTexturePiece, "ax", @progbits
.globl DrawBattleTexturePiece
DrawBattleTexturePiece:
    addiu $sp, $sp, -0x48
    sw $s0, 0x20($sp)
    lw $s0, 0x64($sp)
    sw $s6, 0x38($sp)
    lhu $s6, 0x58($sp)
    sw $s7, 0x3C($sp)
    lhu $s7, 0x5C($sp)
    sw $s3, 0x2C($sp)
    addu $s3, $a0, $zero
    sh $a1, 0x18($sp)
    ori $a1, $zero, 0x1
    sw $s5, 0x34($sp)
    addu $s5, $a2, $zero
    sw $s4, 0x30($sp)
    addu $s4, $a3, $zero
    sw $fp, 0x40($sp)
    lhu $fp, 0x60($sp)
    addu $a2, $zero, $zero
    sw $s2, 0x28($sp)
    lui $s2, %hi(battle_packet_pointer)
    lw $s2, %lo(battle_packet_pointer)($s2)
    ori $a3, $zero, 0x1F
    sw $ra, 0x44($sp)
    sw $s1, 0x24($sp)
    sw $zero, 0x10($sp)
    addiu $s1, $s2, 0xF0
    jal SetDrawMode
     addu $a0, $s2, $zero
    jal SetSprt
     addu $a0, $s1, $zero
    andi $s0, $s0, 0x1
    bne $s0, $zero, .L800C2790
     ori $a0, $zero, 0x100
    j .L800C2794
     ori $a1, $zero, 0x1E7
.L800C2790:
    ori $a1, $zero, 0x1E4
.L800C2794:
    jal GetClut
     nop
    sh $v0, 0xFE($s2)
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    ori $v0, $zero, 0x80
    sb $v0, 0x4($s1)
    sb $v0, 0x5($s1)
    sb $v0, 0x6($s1)
    sb $s4, 0xC($s1)
    sb $s6, 0xD($s1)
    sh $s7, 0x10($s1)
    sh $fp, 0x12($s1)
    lhu $t0, 0x18($sp)
    lw $v1, 0x0($s1)
    lui $a1, 0xFF00
    sh $t0, 0x8($s1)
    sh $s5, 0xA($s1)
    lw $v0, 0x0($s3)
    and $v1, $v1, $a1
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($s1)
    lw $v0, 0x0($s3)
    and $v1, $s1, $a0
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    sw $v0, 0x0($s3)
    and $v0, $v0, $a0
    lw $v1, 0x0($s2)
    and $a0, $s2, $a0
    and $v1, $v1, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    lw $v1, 0x0($s3)
    addiu $v0, $s1, 0x14
    and $v1, $v1, $a1
    or $v1, $v1, $a0
    sw $v1, 0x0($s3)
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

# @routine battle 800C2864 DrawActorTurnMarker
# WHAT IT DOES: Draws the mark over the unit whose turn it is.
# HOW: Only while the battle runs, no summon is shown and no script has hidden the mark. It stands at the unit's place
#      on the screen.
# Entry: the unit. Exit: nothing.
.section .text.DrawActorTurnMarker, "ax", @progbits
.globl DrawActorTurnMarker
DrawActorTurnMarker:
    addiu $sp, $sp, -0x28
    lui $v1, %hi(battleShowState)
    lbu $v1, %lo(battleShowState)($v1)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L800C2918
     sw $ra, 0x20($sp)
    lui $v0, %hi(cinematicEffectActive)
    lbu $v0, %lo(cinematicEffectActive)($v0)
    nop
    bne $v0, $zero, .L800C2918
     nop
    lui $v0, %hi(turnMarkerHidden)
    lbu $v0, %lo(turnMarkerHidden)($v0)
    nop
    bne $v0, $zero, .L800C2918
     andi $v0, $a0, 0xFF
    sll $v0, $v0, 3
    lui $at, %hi(D_80151AFC)
    addiu $at, $at, %lo(D_80151AFC)
    addu $at, $at, $v0
    lhu $a1, 0x0($at)
    lui $at, %hi(D_80151AFE)
    addiu $at, $at, %lo(D_80151AFE)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    ori $v0, $zero, 0xD0
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x30
    sw $v0, 0x14($sp)
    ori $v0, $zero, 0x10
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a3, $zero, $zero
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    addiu $a1, $a1, 0x3
    sll $a1, $a1, 16
    addiu $a2, $a2, -0xE
    sll $a2, $a2, 16
    addiu $a0, $a0, 0x4084
    sra $a1, $a1, 16
    jal DrawBattleTexturePiece
     sra $a2, $a2, 16
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800C2918:
    lw $ra, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
