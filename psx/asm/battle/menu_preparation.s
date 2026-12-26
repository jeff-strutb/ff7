# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A4BA4 SetupAttackCommand
# WHAT IT DOES: Keeps a party member's first command, and makes the plain attack that can replace it.
# HOW: The second copy has the attack's number, the weapon's targets, and no choice of targets for a unit
#      with bit 1 of its flags.
# Entry: the party member. Exit: nothing.
.section .text.SetupAttackCommand, "ax", @progbits
.globl SetupAttackCommand
SetupAttackCommand:
    lui $a1, %hi(firstCommands)
    addiu $a1, $a1, %lo(firstCommands)
    sll $a2, $a0, 1
    addu $a2, $a2, $a0
    sll $a3, $a2, 1
    addu $a1, $a3, $a1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v0, $v1, 6
    lui $at, %hi(D_8009D89B)
    addu $at, $at, $v0
    lwl $a0, %lo(D_8009D89B)($at)
    lui $at, %hi(D_8009D898)
    addu $at, $at, $v0
    lwr $a0, %lo(D_8009D898)($at)
    lui $at, %hi(D_8009D89C)
    addu $at, $at, $v0
    lb $t0, %lo(D_8009D89C)($at)
    lui $at, %hi(D_8009D89D)
    addu $at, $at, $v0
    lb $t1, %lo(D_8009D89D)($at)
    swl $a0, 0x3($a1)
    swr $a0, 0x0($a1)
    sb $t0, 0x4($a1)
    sb $t1, 0x5($a1)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lb $a0, 0x4($a1)
    lb $t0, 0x5($a1)
    lui $at, %hi(D_800F3A07)
    addu $at, $at, $a3
    swl $v0, %lo(D_800F3A07)($at)
    lui $at, %hi(attackCommands)
    addu $at, $at, $a3
    swr $v0, %lo(attackCommands)($at)
    lui $at, %hi(D_800F3A08)
    addu $at, $at, $a3
    sb $a0, %lo(D_800F3A08)($at)
    lui $at, %hi(D_800F3A09)
    addu $at, $at, $a3
    sb $t0, %lo(D_800F3A09)($at)
    ori $v0, $zero, 0x1
    sll $v1, $v1, 2
    lui $at, %hi(attackCommands)
    addu $at, $at, $a3
    sb $v0, %lo(attackCommands)($at)
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F5BE1)($at)
    sll $a2, $a2, 3
    andi $v0, $v0, 0x2
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
    andi $v0, $v0, 0x7
    lui $at, %hi(D_800F3A05)
    addu $at, $at, $a3
    sb $v0, %lo(D_800F3A05)($at)
    lui $at, %hi(D_800F5EFC)
    addu $at, $at, $a2
    lbu $v0, %lo(D_800F5EFC)($at)
    lui $at, %hi(D_800F3A06)
    addu $at, $at, $a3
    sb $v0, %lo(D_800F3A06)($at)
    jr $ra
     nop

# @routine battle 800A4CA8 GetFirstCommand
# WHAT IT DOES: Gives a party member's first command.
# HOW: Reads the copy that was kept.
# Entry: the party member. Exit: the command.
.section .text.GetFirstCommand, "ax", @progbits
.globl GetFirstCommand
GetFirstCommand:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(firstCommands)
    addu $at, $at, $v0
    lbu $v0, %lo(firstCommands)($at)
    jr $ra
     nop

# @routine battle 800A4CC8 GetCommandedActor
# WHAT IT DOES: Gives the unit a party member chooses for.
# HOW: The enemy under its control while that control holds, else itself.
# Entry: the unit. Exit: the unit that acts.
.section .text.GetCommandedActor, "ax", @progbits
.globl GetCommandedActor
GetCommandedActor:
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800A4D24
     nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E66)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F5E66)($at)
    nop
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L800A4D24
     nop
    lui $v0, %hi(D_800F7DCA)
    lhu $v0, %lo(D_800F7DCA)($v0)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A4D24
     nop
    addu $a0, $v1, $zero
.L800A4D24:
    jr $ra
     addu $v0, $a0, $zero

# @routine battle 800A4D2C AddReadyActor
# WHAT IT DOES: Puts a unit at the end of the line for the menu.
# HOW: Nothing happens when it stands there already or when the battle is over.
# Entry: the unit. Exit: nothing.
.section .text.AddReadyActor, "ax", @progbits
.globl AddReadyActor
AddReadyActor:
    lui $v0, %hi(D_800F83C6)
    lhu $v0, %lo(D_800F83C6)($v0)
    nop
    bne $v0, $zero, .L800A4D80
     nop
    ori $a2, $zero, 0xFF
    lui $v1, %hi(readyActors)
    addiu $v1, $v1, %lo(readyActors)
    addiu $a1, $v1, 0x10
.L800A4D50:
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $a0, .L800A4D80
     nop
    bne $v0, $a2, .L800A4D70
     nop
    j .L800A4D80
     sb $a0, 0x0($v1)
.L800A4D70:
    addiu $v1, $v1, 0x1
    sltu $v0, $v1, $a1
    bne $v0, $zero, .L800A4D50
     nop
.L800A4D80:
    jr $ra
     nop

# @routine battle 800A4D88 RemoveReadyActor
# WHAT IT DOES: Takes a unit out of the line for the menu.
# HOW: Those behind it move up by one.
# Entry: the unit. Exit: nothing.
.section .text.RemoveReadyActor, "ax", @progbits
.globl RemoveReadyActor
RemoveReadyActor:
    addu $v1, $zero, $zero
    ori $a1, $zero, 0xFF
.L800A4D90:
    lui $at, %hi(readyActors)
    addu $at, $at, $v1
    lbu $v0, %lo(readyActors)($at)
    nop
    bne $v0, $a0, .L800A4DE8
     sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800A4DF8
     nop
.L800A4DB0:
    lui $at, %hi(D_800E7A49)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800E7A49)($at)
    lui $at, %hi(readyActors)
    addu $at, $at, $v1
    sb $v0, %lo(readyActors)($at)
    beq $v0, $a1, .L800A4DF8
     nop
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0xF
    beq $v0, $zero, .L800A4DF8
     nop
    j .L800A4DB0
     nop
.L800A4DE8:
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x10
    bne $v0, $zero, .L800A4D90
     nop
.L800A4DF8:
    jr $ra
     nop

# @routine battle 800A4E00 GetFirstReadyActor
# WHAT IT DOES: Gives the unit the menu is open for.
# HOW: The first in the line, or the enemy it controls.
# Entry: nothing. Exit: the unit, or -1.
.section .text.GetFirstReadyActor, "ax", @progbits
.globl GetFirstReadyActor
GetFirstReadyActor:
    addiu $sp, $sp, -0x18
    addiu $a1, $zero, -0x1
    lui $a0, %hi(readyActors)
    lbu $a0, %lo(readyActors)($a0)
    ori $v0, $zero, 0xFF
    andi $v1, $a0, 0xFF
    beq $v1, $v0, .L800A4E2C
     sw $ra, 0x10($sp)
    jal GetCommandedActor
     nop
    addu $a1, $v0, $zero
.L800A4E2C:
    sll $v0, $a1, 16
    lw $ra, 0x10($sp)
    sra $v0, $v0, 16
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800A4E40 MoveReadyActorToEnd
# WHAT IT DOES: Lets the first unit of the line go to its end.
# HOW: Takes it out and puts it in again.
# Entry: nothing. Exit: nothing.
.section .text.MoveReadyActorToEnd, "ax", @progbits
.globl MoveReadyActorToEnd
MoveReadyActorToEnd:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(readyActors)
    lbu $s0, %lo(readyActors)($s0)
    ori $v0, $zero, 0xFF
    beq $s0, $v0, .L800A4E6C
     sw $ra, 0x14($sp)
    jal RemoveReadyActor
     addu $a0, $s0, $zero
    jal AddReadyActor
     addu $a0, $s0, $zero
.L800A4E6C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A4E80 ReadyLimitCommand
# WHAT IT DOES: Makes a party member's limit ready.
# HOW: Marks it for the menu, lets its gauge run fast and has its command list made again. A member that
#      has no limit is left alone.
# Entry: the party member. Exit: nothing.
.section .text.ReadyLimitCommand, "ax", @progbits
.globl ReadyLimitCommand
ReadyLimitCommand:
    addu $a1, $a0, $zero
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E65)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F5E65)($at)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A4F0C
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_80163762)
    addiu $a0, $a0, %lo(D_80163762)
    lhu $v1, 0x0($a0)
    sllv $v0, $v0, $a1
    or $v1, $v1, $v0
    sll $v0, $a1, 4
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    sh $v1, 0x0($a0)
    lui $at, %hi(D_800F5BC0)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800F5BC0)($at)
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $v0
    lbu $a0, %lo(D_800F5BC6)($at)
    ori $v1, $v1, 0x1
    ori $a0, $a0, 0x1
    lui $at, %hi(D_800F5BC0)
    addu $at, $at, $v0
    sh $v1, %lo(D_800F5BC0)($at)
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $v0
    sb $a0, %lo(D_800F5BC6)($at)
.L800A4F0C:
    jr $ra
     nop

# @routine battle 800A4F14 ClearLimitCommand
# WHAT IT DOES: Lets a unit's gauge run at its own speed again after its limit.
# HOW: Clears the mark and has the command list made again.
# Entry: the unit. Exit: nothing.
.section .text.ClearLimitCommand, "ax", @progbits
.globl ClearLimitCommand
ClearLimitCommand:
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BC0)
    addu $at, $at, $v0
    lhu $v1, %lo(D_800F5BC0)($at)
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $v0
    lbu $a0, %lo(D_800F5BC6)($at)
    andi $v1, $v1, 0xFFFE
    ori $a0, $a0, 0x1
    lui $at, %hi(D_800F5BC0)
    addu $at, $at, $v0
    sh $v1, %lo(D_800F5BC0)($at)
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $v0
    sb $a0, %lo(D_800F5BC6)($at)
    jr $ra
     nop

# @routine battle 800A4F60 RefreshActorMenu
# WHAT IT DOES: Makes one of a party member's lists again when something in it has changed.
# HOW: List 0 is the commands; 1 to 3 are magic, summons and enemy skills, three parts of one list. A part
#      in which nothing can be used gets a mark, so that its command is locked.
# Entry: the unit, the list. Exit: nothing.
.section .text.RefreshActorMenu, "ax", @progbits
.globl RefreshActorMenu
RefreshActorMenu:
    addiu $sp, $sp, -0x18
    slti $v0, $a0, 0x3
    sw $ra, 0x14($sp)
    beq $v0, $zero, .L800A50CC
     sw $s0, 0x10($sp)
    sll $a3, $a0, 4
    addu $v0, $a3, $a0
    sll $s0, $v0, 2
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    lbu $a2, %lo(D_800F5BC6)($at)
    nop
    srav $v0, $a2, $a1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A50CC
     ori $v1, $zero, 0x1
    sllv $v0, $v1, $a1
    nor $v0, $zero, $v0
    lui $at, %hi(D_801636C0)
    addu $at, $at, $a3
    lw $a3, %lo(D_801636C0)($at)
    and $a2, $a2, $v0
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    sb $a2, %lo(D_800F5BC6)($at)
    beq $a1, $v1, .L800A5010
     slti $v0, $a1, 0x2
    beq $v0, $zero, .L800A4FE4
     nop
    beq $a1, $zero, .L800A5000
     nop
    j .L800A50CC
     nop
.L800A4FE4:
    ori $v0, $zero, 0x2
    beq $a1, $v0, .L800A504C
     ori $v0, $zero, 0x3
    beq $a1, $v0, .L800A5088
     andi $v0, $a2, 0x7F
    j .L800A50CC
     nop
.L800A5000:
    jal RefreshCommandMenu
     addu $a1, $a3, $zero
    j .L800A50CC
     nop
.L800A5010:
    andi $v0, $a2, 0xDF
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    sb $v0, %lo(D_800F5BC6)($at)
    addu $a1, $a3, $zero
    addu $a2, $zero, $zero
    jal RefreshMagicList
     ori $a3, $zero, 0x38
    beq $v0, $zero, .L800A50CC
     nop
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800F5BC6)($at)
    j .L800A50C0
     ori $v0, $v0, 0x20
.L800A504C:
    andi $v0, $a2, 0xBF
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    sb $v0, %lo(D_800F5BC6)($at)
    addu $a1, $a3, $zero
    ori $a2, $zero, 0x38
    jal RefreshMagicList
     ori $a3, $zero, 0x10
    beq $v0, $zero, .L800A50CC
     nop
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800F5BC6)($at)
    j .L800A50C0
     ori $v0, $v0, 0x40
.L800A5088:
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    sb $v0, %lo(D_800F5BC6)($at)
    addu $a1, $a3, $zero
    ori $a2, $zero, 0x48
    jal RefreshMagicList
     ori $a3, $zero, 0x18
    beq $v0, $zero, .L800A50CC
     nop
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    lbu $v0, %lo(D_800F5BC6)($at)
    nop
    ori $v0, $v0, 0x80
.L800A50C0:
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s0
    sb $v0, %lo(D_800F5BC6)($at)
.L800A50CC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800A50E0 RefreshMagicList
# WHAT IT DOES: Locks the spells of one part of the list that cannot be used now.
# HOW: A spell needs its MP, and no silence. A frog can use spell 10 alone. A summon needs a use left. The
#      targets of a spell joined to a materia for all depend on the uses that are left.
# Entry: the party member, its status, the first line, the number of lines. Exit: 1 when all are locked.
.section .text.RefreshMagicList, "ax", @progbits
.globl RefreshMagicList
RefreshMagicList:
    ori $t5, $zero, 0x1
    srl $t3, $a1, 7
    xori $t3, $t3, 0x1
    andi $t3, $t3, 0x1
    srl $a1, $a1, 11
    xori $a1, $a1, 0x1
    andi $a1, $a1, 0x1
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v1, $v0, 2
    lui $at, %hi(D_800F5BF6)
    addu $at, $at, $v1
    lhu $t6, %lo(D_800F5BF6)($at)
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D954)
    addiu $v1, $v1, %lo(D_8009D954)
    addu $v0, $v0, $v1
    sll $v1, $a2, 3
    blez $a3, .L800A5248
     addu $t4, $v0, $v1
    addu $a0, $t4, $zero
.L800A5134:
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L800A522C
     ori $t0, $zero, 0x2
    addu $t1, $v1, $a2
    sll $v0, $t1, 3
    subu $v0, $v0, $t1
    sll $v0, $v0, 2
    lui $at, %hi(D_800708D0)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800708D0)($at)
    slti $v0, $t1, 0x38
    beq $v0, $zero, .L800A51CC
     addu $t2, $zero, $zero
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800A51AC
     nop
    lbu $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L800A51A0
     andi $v0, $v1, 0x8
    lbu $v0, 0x4($a0)
    nop
    bne $v0, $zero, .L800A51A0
     andi $v0, $v1, 0x8
    andi $v1, $v1, 0xF3
    andi $v0, $v1, 0x8
.L800A51A0:
    beq $v0, $zero, .L800A51AC
     nop
    ori $t0, $t0, 0x10
.L800A51AC:
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L800A51EC
     addiu $v0, $zero, -0x9
    ori $t0, $t0, 0x10
    and $v1, $v1, $v0
    j .L800A51EC
     ori $v1, $v1, 0x4
.L800A51CC:
    slti $v0, $t1, 0x48
    beq $v0, $zero, .L800A51EC
     nop
    lbu $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L800A51EC
     nop
    ori $t2, $zero, 0x1
.L800A51EC:
    lbu $v0, 0x1($a0)
    nop
    slt $v0, $t6, $v0
    bne $v0, $zero, .L800A522C
     sb $v1, 0x5($a0)
    bne $t2, $zero, .L800A522C
     nop
    beq $t3, $zero, .L800A522C
     nop
    bne $a1, $zero, .L800A5224
     addiu $v0, $zero, -0x3
    ori $v0, $zero, 0xA
    bne $t1, $v0, .L800A522C
     addiu $v0, $zero, -0x3
.L800A5224:
    and $t0, $t0, $v0
    addu $t5, $zero, $zero
.L800A522C:
    sb $t0, 0x6($a0)
    addiu $a0, $a0, 0x8
    sll $v0, $a3, 3
    addu $v0, $v0, $t4
    slt $v0, $a0, $v0
    bne $v0, $zero, .L800A5134
     nop
.L800A5248:
    jr $ra
     addu $v0, $t5, $zero

# @routine battle 800A5250 RefreshCommandMenu
# WHAT IT DOES: Makes a party member's list of commands again.
# HOW: The first line is the limit when it is ready, else the member's own first command, or the plain
#      attack for one that is a frog or whose line has no uses. The others are locked when their list is
#      empty, and a frog keeps only magic, items and their doubled forms. A line with a full choice of
#      targets loses it when its uses are spent.
# Entry: the party member, its status. Exit: nothing.
.section .text.RefreshCommandMenu, "ax", @progbits
.globl RefreshCommandMenu
RefreshCommandMenu:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s6, 0x28($sp)
    srl $s6, $a1, 11
    sll $v0, $s4, 4
    addu $v0, $v0, $s4
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D898)
    addiu $v1, $v1, %lo(D_8009D898)
    sw $s3, 0x1C($sp)
    addu $s3, $v0, $v1
    sw $ra, 0x2C($sp)
    sw $s5, 0x24($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sb $zero, 0x3($s3)
    lui $v0, %hi(D_80163762)
    lhu $v0, %lo(D_80163762)($v0)
    nop
    srav $v0, $v0, $s4
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A52BC
     andi $s6, $s6, 0x1
    beq $s6, $zero, .L800A52D4
     ori $v0, $zero, 0x14
.L800A52BC:
    lui $v0, %hi(D_800F83D0)
    lhu $v0, %lo(D_800F83D0)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L800A52FC
     ori $v0, $zero, 0x14
.L800A52D4:
    sb $v0, 0x0($s3)
    lui $v0, %hi(D_80070864)
    lbu $v0, %lo(D_80070864)($v0)
    nop
    sb $v0, 0x1($s3)
    lui $v0, %hi(D_80070865)
    lbu $v0, %lo(D_80070865)($v0)
    sb $zero, 0x5($s3)
    j .L800A53C8
     sb $v0, 0x2($s3)
.L800A52FC:
    lbu $v0, 0x4($s3)
    nop
    beq $v0, $zero, .L800A536C
     nop
    bne $s6, $zero, .L800A5370
     sll $v0, $s4, 1
    addu $v0, $v0, $s4
    sll $v0, $v0, 1
    lui $at, %hi(firstCommands)
    addu $at, $at, $v0
    lbu $v1, %lo(firstCommands)($at)
    nop
    sb $v1, 0x0($s3)
    lui $at, %hi(D_800F39F1)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F39F1)($at)
    nop
    sb $v1, 0x1($s3)
    lui $at, %hi(D_800F39F2)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F39F2)($at)
    nop
    sb $v1, 0x2($s3)
    lui $at, %hi(D_800F39F5)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F39F5)($at)
    j .L800A53C8
     sb $v0, 0x5($s3)
.L800A536C:
    sll $v0, $s4, 1
.L800A5370:
    addu $v0, $v0, $s4
    sll $v0, $v0, 1
    lui $at, %hi(attackCommands)
    addu $at, $at, $v0
    lbu $v1, %lo(attackCommands)($at)
    nop
    sb $v1, 0x0($s3)
    lui $at, %hi(D_800F3A05)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F3A05)($at)
    nop
    sb $v1, 0x1($s3)
    lui $at, %hi(D_800F3A06)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F3A06)($at)
    nop
    sb $v1, 0x2($s3)
    lui $at, %hi(D_800F3A09)
    addu $at, $at, $v0
    lbu $v0, %lo(D_800F3A09)($at)
    nop
    sb $v0, 0x5($s3)
.L800A53C8:
    sll $v0, $s4, 4
    addu $v0, $v0, $s4
    sll $s5, $v0, 2
    addiu $s1, $s3, 0x6
.L800A53D8:
    lbu $s2, 0x0($s1)
    ori $v0, $zero, 0xFF
    beq $s2, $v0, .L800A551C
     addiu $v1, $s2, -0x2
    lbu $s0, 0x3($s1)
    sltiu $v0, $v1, 0x16
    beq $v0, $zero, .L800A54A8
     andi $s0, $s0, 0xED
    sll $v0, $v1, 2
    lui $at, %hi(D_800A0220)
    addu $at, $at, $v0
    lw $v0, %lo(D_800A0220)($at)
    nop
    jr $v0
     nop
.L800A5414:
    addu $a0, $s4, $zero
    jal RefreshActorMenu
     ori $a1, $zero, 0x1
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s5
    lbu $v0, %lo(D_800F5BC6)($at)
    j .L800A5484
     andi $v0, $v0, 0x20
.L800A5434:
    addu $a0, $s4, $zero
    jal RefreshActorMenu
     ori $a1, $zero, 0x2
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s5
    lbu $v0, %lo(D_800F5BC6)($at)
    j .L800A5484
     andi $v0, $v0, 0x40
.L800A5454:
    addu $a0, $s4, $zero
    jal RefreshActorMenu
     ori $a1, $zero, 0x3
    lui $at, %hi(D_800F5BC6)
    addu $at, $at, $s5
    lbu $v0, %lo(D_800F5BC6)($at)
    j .L800A5484
     andi $v0, $v0, 0x80
.L800A5474:
    lui $v0, %hi(arenaHandicaps)
    lbu $v0, %lo(arenaHandicaps)($v0)
    nop
    andi $v0, $v0, 0x20
.L800A5484:
    beq $v0, $zero, .L800A54A8
     nop
    j .L800A54A8
     ori $s0, $s0, 0x2
.L800A5494:
    lbu $v0, 0x4($s1)
    nop
    bne $v0, $zero, .L800A54A8
     ori $v0, $zero, 0x7
    sb $v0, 0x1($s1)
.L800A54A8:
    beq $s6, $zero, .L800A54D8
     ori $v0, $zero, 0x4
    beq $s2, $v0, .L800A54D8
     slti $v0, $s2, 0x5
    bne $v0, $zero, .L800A54CC
     ori $v0, $zero, 0x2
    ori $v0, $zero, 0x15
    beq $s2, $v0, .L800A54D8
     ori $v0, $zero, 0x17
.L800A54CC:
    beq $s2, $v0, .L800A54D8
     nop
    ori $s0, $s0, 0x2
.L800A54D8:
    lbu $v1, 0x2($s1)
    nop
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800A5500
     nop
    lbu $v0, 0x4($s1)
    nop
    bne $v0, $zero, .L800A5500
     andi $v0, $v1, 0xF3
    sb $v0, 0x2($s1)
.L800A5500:
    lbu $v0, 0x2($s1)
    ori $v1, $zero, 0xC
    andi $v0, $v0, 0xC
    bne $v0, $v1, .L800A5518
     nop
    ori $s0, $s0, 0x10
.L800A5518:
    sb $s0, 0x3($s1)
.L800A551C:
    addiu $s1, $s1, 0x6
    addiu $v0, $s3, 0x60
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800A53D8
     nop
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table battle 800A0220 D_800A0220
.section .rodata.D_800A0220, "a", @progbits
.globl D_800A0220
D_800A0220:
    .word .L800A5414
    .word .L800A5434
    .word .L800A5474
    .word .L800A5494
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A5454
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A5494
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A54A8
    .word .L800A5414
    .word .L800A5434
    .word .L800A5474

# @routine battle 800A555C AddEnemySkillToMenu
# WHAT IT DOES: Writes an enemy skill into a party member's list.
# HOW: The line takes the number, the cost and the targets of the spell; it is locked until the list is
#      made again.
# Entry: the party member, the spell. Exit: nothing.
.section .text.AddEnemySkillToMenu, "ax", @progbits
.globl AddEnemySkillToMenu
AddEnemySkillToMenu:
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lui $v0, %hi(D_8009D954)
    addiu $v0, $v0, %lo(D_8009D954)
    addu $v1, $v1, $v0
    sll $v0, $a1, 3
    addu $v1, $v1, $v0
    ori $a0, $zero, 0x2
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    sb $a0, 0x6($v1)
    lui $at, %hi(D_800708D0)
    addu $at, $at, $v0
    lbu $a0, %lo(D_800708D0)($at)
    nop
    sb $a0, 0x5($v1)
    lui $at, %hi(D_800708C8)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800708C8)($at)
    addiu $a1, $a1, -0x48
    sb $a1, 0x0($v1)
    jr $ra
     sb $v0, 0x1($v1)
