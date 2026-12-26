# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8002DA30 CommandQueueEntry
# WHAT IT DOES: Gives out the next free entry of the queue.
# HOW: Counts one more command. There is no check for a full queue.
# Entry: where the entry's address goes. Exit: the entry; sound_queue_count.
.section .text.CommandQueueEntry, "ax", @progbits
.globl CommandQueueEntry
CommandQueueEntry:
    lui $a1, %hi(sound_queue)
    addiu $a1, $a1, %lo(sound_queue)
    sw $a1, 0x0($a0)
    lui $v1, %hi(sound_queue_count)
    lw $v1, %lo(sound_queue_count)($v1)
    nop
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a1
    sw $v0, 0x0($a0)
    lui $v0, %hi(sound_queue_count)
    lw $v0, %lo(sound_queue_count)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(sound_queue_count)
    sw $v0, %lo(sound_queue_count)($at)
    jr $ra
     nop

# @routine main 8002DA7C RunSoundCommand
# WHAT IT DOES: Carries out one numbered command for music and sound effects.
# HOW: The queue is locked while it is filled. A song must begin with "AKAO"; its number, its size and its
#      kind of reverb follow, and the driver's data at 0x10. A song that plays already is left alone. An
#      effect over several channels takes the effects with the next numbers. Numbers for both players or
#      for tempo and pitch become two commands.
# Entry: sound_command. Exit: 0, 1 if the song plays already, -1 if it is no song.
.section .text.RunSoundCommand, "ax", @progbits
.globl RunSoundCommand
RunSoundCommand:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    lui $v1, %hi(sound_command)
    lhu $v1, %lo(sound_command)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(sound_queue_locked)
    sw $v0, %lo(sound_queue_locked)($at)
    ori $v0, $zero, 0x25
    sw $ra, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    beq $v1, $v0, .L8002DC68
     sw $s0, 0x18($sp)
    slti $v0, $v1, 0x26
    beq $v0, $zero, .L8002DB04
     slti $v0, $v1, 0x16
    beq $v0, $zero, .L8002DAE0
     slti $v0, $v1, 0x14
    beq $v0, $zero, .L8002DB74
     ori $v0, $zero, 0x10
    beq $v1, $v0, .L8002DB74
     nop
    j .L8002DEF0
     nop
.L8002DAE0:
    slti $v0, $v1, 0x18
    bne $v0, $zero, .L8002DEF0
     slti $v0, $v1, 0x1A
    bne $v0, $zero, .L8002DB74
     ori $v0, $zero, 0x24
    beq $v1, $v0, .L8002DC3C
     nop
    j .L8002DEF0
     nop
.L8002DB04:
    ori $v0, $zero, 0x99
    beq $v1, $v0, .L8002DEA0
     nop
    slti $v0, $v1, 0x9A
    beq $v0, $zero, .L8002DB3C
     ori $v0, $zero, 0x27
    beq $v1, $v0, .L8002DD0C
     slti $v0, $v1, 0x27
    bne $v0, $zero, .L8002DCB0
     ori $v0, $zero, 0x98
    beq $v1, $v0, .L8002DEC8
     nop
    j .L8002DEF0
     nop
.L8002DB3C:
    ori $v0, $zero, 0xD9
    beq $v1, $v0, .L8002DDC0
     slti $v0, $v1, 0xDA
    beq $v0, $zero, .L8002DB60
     ori $v0, $zero, 0xD8
    beq $v1, $v0, .L8002DD7C
     nop
    j .L8002DEF0
     nop
.L8002DB60:
    ori $v0, $zero, 0xDA
    beq $v1, $v0, .L8002DE20
     nop
    j .L8002DEF0
     nop
.L8002DB74:
    lui $s0, %hi(sound_first_value)
    lw $s0, %lo(sound_first_value)($s0)
    nop
    lbu $a0, 0x0($s0)
    ori $v0, $zero, 0x41
    bne $a0, $v0, .L8002DC34
     ori $v0, $zero, 0x4B
    lbu $v1, 0x1($s0)
    nop
    bne $v1, $v0, .L8002DC34
     nop
    lbu $v0, 0x2($s0)
    nop
    bne $v0, $a0, .L8002DC34
     ori $v0, $zero, 0x4F
    lbu $v1, 0x3($s0)
    nop
    bne $v1, $v0, .L8002DC34
     addiu $s0, $s0, 0x4
    lhu $v1, 0x0($s0)
    addiu $s0, $s0, 0x2
    lhu $s2, 0x0($s0)
    addiu $s0, $s0, 0x2
    lhu $a0, 0x0($s0)
    lui $v0, %hi(D_8009A14E)
    lhu $v0, %lo(D_8009A14E)($v0)
    andi $s1, $v1, 0xFFFF
    beq $v0, $s1, .L8002DC2C
     addiu $s0, $s0, 0x8
    jal ReverbTypeSet
     nop
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $v0, 0x10($sp)
    nop
    sw $s0, 0x4($v0)
    sw $s2, 0x8($v0)
    sw $s1, 0xC($v0)
    lui $v1, %hi(sound_second_value)
    lw $v1, %lo(sound_second_value)($v1)
    nop
    sw $v1, 0x10($v0)
    lui $v1, %hi(sound_command)
    lhu $v1, %lo(sound_command)($v1)
    j .L8002DF5C
     sh $v1, 0x0($v0)
.L8002DC2C:
    j .L8002DF5C
     ori $s3, $zero, 0x1
.L8002DC34:
    j .L8002DF5C
     addiu $s3, $zero, -0x1
.L8002DC3C:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $v1, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($v1)
    lui $a0, %hi(sound_second_value)
    lw $a0, %lo(sound_second_value)($a0)
    j .L8002DE14
     ori $v0, $zero, 0x20
.L8002DC68:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $a0, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    nop
    sw $v0, 0x8($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    ori $v1, $zero, 0x21
    sh $v1, 0x0($a0)
    addiu $v0, $v0, 0x1
    j .L8002DF5C
     sw $v0, 0xC($a0)
.L8002DCB0:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $a0, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    nop
    sw $v0, 0x8($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0xC($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    ori $v1, $zero, 0x22
    sh $v1, 0x0($a0)
    addiu $v0, $v0, 0x2
    j .L8002DF5C
     sw $v0, 0x10($a0)
.L8002DD0C:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $a0, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    nop
    sw $v0, 0x8($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0xC($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    nop
    addiu $v0, $v0, 0x2
    sw $v0, 0x10($a0)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    ori $v1, $zero, 0x23
    sh $v1, 0x0($a0)
    addiu $v0, $v0, 0x3
    j .L8002DF5C
     sw $v0, 0x14($a0)
.L8002DD7C:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $v1, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    addiu $a0, $sp, 0x10
    sw $v0, 0x4($v1)
    ori $v0, $zero, 0xD0
    jal CommandQueueEntry
     sh $v0, 0x0($v1)
    lw $v1, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($v1)
    j .L8002DF54
     ori $v0, $zero, 0xD4
.L8002DDC0:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $v1, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    addiu $a0, $sp, 0x10
    sw $v0, 0x4($v1)
    lui $a1, %hi(sound_second_value)
    lw $a1, %lo(sound_second_value)($a1)
    ori $v0, $zero, 0xD1
    sh $v0, 0x0($v1)
    jal CommandQueueEntry
     sw $a1, 0x8($v1)
    lw $v1, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($v1)
    lui $a0, %hi(sound_second_value)
    lw $a0, %lo(sound_second_value)($a0)
    ori $v0, $zero, 0xD5
.L8002DE14:
    sh $v0, 0x0($v1)
    j .L8002DF5C
     sw $a0, 0x8($v1)
.L8002DE20:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $v1, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($v1)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    addiu $a0, $sp, 0x10
    sw $v0, 0x8($v1)
    lui $a1, %hi(sound_third_value)
    lw $a1, %lo(sound_third_value)($a1)
    ori $v0, $zero, 0xD2
    sh $v0, 0x0($v1)
    jal CommandQueueEntry
     sw $a1, 0xC($v1)
    lw $v1, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($v1)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    nop
    sw $v0, 0x8($v1)
    lui $a0, %hi(sound_third_value)
    lw $a0, %lo(sound_third_value)($a0)
    ori $v0, $zero, 0xD6
    sh $v0, 0x0($v1)
    j .L8002DF5C
     sw $a0, 0xC($v1)
.L8002DEA0:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x10
    lw $v1, 0x10($sp)
    ori $v0, $zero, 0x9B
    jal CommandQueueEntry
     sh $v0, 0x0($v1)
    lw $v1, 0x10($sp)
    j .L8002DF54
     ori $v0, $zero, 0x9D
.L8002DEC8:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x10
    lw $v1, 0x10($sp)
    ori $v0, $zero, 0x9A
    jal CommandQueueEntry
     sh $v0, 0x0($v1)
    lw $v1, 0x10($sp)
    j .L8002DF54
     ori $v0, $zero, 0x9C
.L8002DEF0:
    jal CommandQueueEntry
     addiu $a0, $sp, 0x10
    lw $v1, 0x10($sp)
    lui $v0, %hi(sound_first_value)
    lw $v0, %lo(sound_first_value)($v0)
    nop
    sw $v0, 0x4($v1)
    lui $v0, %hi(sound_second_value)
    lw $v0, %lo(sound_second_value)($v0)
    nop
    sw $v0, 0x8($v1)
    lui $v0, %hi(sound_third_value)
    lw $v0, %lo(sound_third_value)($v0)
    nop
    sw $v0, 0xC($v1)
    lui $v0, %hi(sound_fourth_value)
    lw $v0, %lo(sound_fourth_value)($v0)
    nop
    sw $v0, 0x10($v1)
    lui $v0, %hi(sound_fifth_value)
    lw $v0, %lo(sound_fifth_value)($v0)
    nop
    sw $v0, 0x14($v1)
    lui $v0, %hi(sound_command)
    lhu $v0, %lo(sound_command)($v0)
.L8002DF54:
    nop
    sh $v0, 0x0($v1)
.L8002DF5C:
    lui $at, %hi(sound_queue_locked)
    sw $zero, %lo(sound_queue_locked)($at)
    addu $v0, $s3, $zero
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 8002DF88 RunSoundCommandAtOnce
# WHAT IT DOES: Carries out a command at once, past the queue. The battle uses it.
# HOW: Changes the number as RunSoundCommand does. Of two commands the first runs from inside the choice.
#      Songs are not allowed here: they become command 0.
# Entry: the command's record, which is changed. Exit: 0.
.section .text.RunSoundCommandAtOnce, "ax", @progbits
.globl RunSoundCommandAtOnce
RunSoundCommandAtOnce:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lhu $v1, 0x0($s0)
    ori $v0, $zero, 0x25
    beq $v1, $v0, .L8002E074
     slti $v0, $v1, 0x26
    beq $v0, $zero, .L8002DFF4
     slti $v0, $v1, 0x16
    beq $v0, $zero, .L8002DFD0
     slti $v0, $v1, 0x14
    beq $v0, $zero, .L8002E06C
     ori $v0, $zero, 0x10
    beq $v1, $v0, .L8002E06C
     nop
    j .L8002E168
     nop
.L8002DFD0:
    slti $v0, $v1, 0x18
    bne $v0, $zero, .L8002E168
     slti $v0, $v1, 0x1A
    bne $v0, $zero, .L8002E06C
     ori $v0, $zero, 0x24
    beq $v1, $v0, .L8002E164
     ori $v0, $zero, 0x20
    j .L8002E168
     nop
.L8002DFF4:
    ori $v0, $zero, 0x99
    beq $v1, $v0, .L8002E130
     nop
    slti $v0, $v1, 0x9A
    beq $v0, $zero, .L8002E030
     ori $v0, $zero, 0x27
    beq $v1, $v0, .L8002E0AC
     slti $v0, $v1, 0x27
    bne $v0, $zero, .L8002E08C
     ori $v0, $zero, 0x22
    ori $v0, $zero, 0x98
    beq $v1, $v0, .L8002E14C
     nop
    j .L8002E168
     nop
.L8002E030:
    ori $v0, $zero, 0xD9
    beq $v1, $v0, .L8002E0F8
     nop
    slti $v0, $v1, 0xDA
    beq $v0, $zero, .L8002E058
     ori $v0, $zero, 0xD8
    beq $v1, $v0, .L8002E0DC
     nop
    j .L8002E168
     nop
.L8002E058:
    ori $v0, $zero, 0xDA
    beq $v1, $v0, .L8002E114
     nop
    j .L8002E168
     nop
.L8002E06C:
    j .L8002E168
     sh $zero, 0x0($s0)
.L8002E074:
    lw $v0, 0x8($s0)
    ori $v1, $zero, 0x21
    sh $v1, 0x0($s0)
    addiu $v0, $v0, 0x1
    j .L8002E168
     sw $v0, 0xC($s0)
.L8002E08C:
    sh $v0, 0x0($s0)
    lw $v0, 0x8($s0)
    lw $v1, 0x8($s0)
    addiu $v0, $v0, 0x1
    addiu $v1, $v1, 0x2
    sw $v0, 0xC($s0)
    j .L8002E168
     sw $v1, 0x10($s0)
.L8002E0AC:
    lw $v0, 0x8($s0)
    ori $v1, $zero, 0x23
    sh $v1, 0x0($s0)
    lw $v1, 0x8($s0)
    addiu $v0, $v0, 0x1
    sw $v0, 0xC($s0)
    lw $v0, 0x8($s0)
    addiu $v1, $v1, 0x3
    sw $v1, 0x14($s0)
    addiu $v0, $v0, 0x2
    j .L8002E168
     sw $v0, 0x10($s0)
.L8002E0DC:
    lui $v0, %hi(D_80049888)
    lw $v0, %lo(D_80049888)($v0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    j .L8002E164
     ori $v0, $zero, 0xD4
.L8002E0F8:
    lui $v0, %hi(D_8004988C)
    lw $v0, %lo(D_8004988C)($v0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    j .L8002E164
     ori $v0, $zero, 0xD5
.L8002E114:
    lui $v0, %hi(D_80049890)
    lw $v0, %lo(D_80049890)($v0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    j .L8002E164
     ori $v0, $zero, 0xD6
.L8002E130:
    lui $v0, %hi(D_800497B4)
    lw $v0, %lo(D_800497B4)($v0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    j .L8002E164
     ori $v0, $zero, 0x9D
.L8002E14C:
    lui $v0, %hi(D_800497B0)
    lw $v0, %lo(D_800497B0)($v0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    ori $v0, $zero, 0x9C
.L8002E164:
    sh $v0, 0x0($s0)
.L8002E168:
    lbu $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(sound_command_table)
    addiu $at, $at, %lo(sound_command_table)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    addu $v0, $zero, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8002E1A8 CommandQueueRun
# WHAT IT DOES: Carries out all commands in the queue.
# HOW: The driver calls it at every tick. While the game fills the queue it waits.
# Entry: nothing. Exit: the queue is empty.
.section .text.CommandQueueRun, "ax", @progbits
.globl CommandQueueRun
CommandQueueRun:
    lui $v0, %hi(sound_queue_locked)
    lw $v0, %lo(sound_queue_locked)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L8002E224
     sw $s0, 0x10($sp)
    lui $v0, %hi(sound_queue_count)
    lw $v0, %lo(sound_queue_count)($v0)
    lui $s0, %hi(sound_queue)
    addiu $s0, $s0, %lo(sound_queue)
    beq $v0, $zero, .L8002E224
     nop
    lui $s1, %hi(sound_command_table)
    addiu $s1, $s1, %lo(sound_command_table)
.L8002E1E4:
    lbu $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    lui $v0, %hi(sound_queue_count)
    lw $v0, %lo(sound_queue_count)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(sound_queue_count)
    sw $v0, %lo(sound_queue_count)($at)
    bne $v0, $zero, .L8002E1E4
     addiu $s0, $s0, 0x24
.L8002E224:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
