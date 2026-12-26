# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine ending 800A310C TasksClear
# WHAT IT DOES: Empties the list of tasks.
# HOW: Joins its two ends.
# Entry: nothing. Exit: nothing.
.section .text.TasksClear, "ax", @progbits
.globl TasksClear
TasksClear:
    lui $v1, %hi(D_800AF3D4)
    addiu $v1, $v1, %lo(D_800AF3D4)
    ori $a1, $zero, 0x1
    ori $v0, $zero, 0xFF
    lui $a0, %hi(last_task)
    addiu $a0, $a0, %lo(last_task)
    sh $zero, 0x0($v1)
    lui $at, %hi(D_800AF3D7)
    sb $v0, %lo(D_800AF3D7)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800AF3D6)
    sb $a1, %lo(D_800AF3D6)($at)
    sw $zero, -0xC($v1)
    addiu $v1, $v1, -0xC
    lui $at, %hi(D_800AF3CC)
    sw $a0, %lo(D_800AF3CC)($at)
    lui $at, %hi(D_800AF3E4)
    sh $v0, %lo(D_800AF3E4)($at)
    lui $at, %hi(D_800AF3E6)
    sb $a1, %lo(D_800AF3E6)($at)
    lui $at, %hi(D_800AF3E7)
    sb $zero, %lo(D_800AF3E7)($at)
    sw $v1, 0x0($a0)
    lui $at, %hi(D_800AF3DC)
    sw $zero, %lo(D_800AF3DC)($at)
    jr $ra
     nop

# @routine ending 800A3178 TaskAdd
# WHAT IT DOES: Puts a task into the list.
# HOW: It goes in front of the first one with a lower rank. The task runs from the next picture on.
# Entry: the task, its kind, its rank, its routine. Exit: nothing; with rank 0 it is left out.
.section .text.TaskAdd, "ax", @progbits
.globl TaskAdd
TaskAdd:
    lui $t0, %hi(first_task)
    addiu $t0, $t0, %lo(first_task)
    andi $v1, $a2, 0xFF
    ori $t1, $zero, 0x2
.L800A3188:
    lbu $v0, 0xF($t0)
    nop
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A31AC
     nop
    sh $a1, 0xC($a0)
    sw $a3, 0x8($a0)
    j .L800A31E4
     sb $t1, 0xE($a0)
.L800A31AC:
    lw $t0, 0x4($t0)
    nop
    lw $v0, 0x4($t0)
    nop
    bne $v0, $zero, .L800A3188
     nop
    lbu $v0, 0xF($t0)
    andi $v1, $a2, 0xFF
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800A3208
     ori $v0, $zero, 0x2
    sh $a1, 0xC($a0)
    sw $a3, 0x8($a0)
    sb $v0, 0xE($a0)
.L800A31E4:
    sb $a2, 0xF($a0)
    sw $t0, 0x4($a0)
    lw $v0, 0x0($t0)
    nop
    sw $v0, 0x0($a0)
    sw $a0, 0x0($t0)
    lw $t0, 0x0($a0)
    nop
    sw $a0, 0x4($t0)
.L800A3208:
    jr $ra
     nop

# @routine ending 800A3210 TasksRun
# WHAT IT DOES: Runs the tasks of one picture.
# HOW: Calls those that run, then lets the new ones run from the next picture on.
# Entry: nothing. Exit: nothing.
.section .text.TasksRun, "ax", @progbits
.globl TasksRun
TasksRun:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800AF3CC)
    lw $s0, %lo(D_800AF3CC)($s0)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L800A3274
     nop
    ori $s1, $zero, 0x4
.L800A323C:
    lbu $v0, 0xE($s0)
    nop
    bne $v0, $s1, .L800A325C
     nop
    lw $v0, 0x8($s0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
.L800A325C:
    lw $s0, 0x4($s0)
    nop
    lw $v0, 0x4($s0)
    nop
    bne $v0, $zero, .L800A323C
     nop
.L800A3274:
    lui $s0, %hi(D_800AF3CC)
    lw $s0, %lo(D_800AF3CC)($s0)
    nop
    lw $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L800A32C0
     ori $a0, $zero, 0x2
    ori $v1, $zero, 0x4
.L800A3294:
    lbu $v0, 0xE($s0)
    nop
    bne $v0, $a0, .L800A32A8
     nop
    sb $v1, 0xE($s0)
.L800A32A8:
    lw $s0, 0x4($s0)
    nop
    lw $v0, 0x4($s0)
    nop
    bne $v0, $zero, .L800A3294
     nop
.L800A32C0:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine ending 800A32D8 TaskRemove
# WHAT IT DOES: Takes a task out of the list.
# HOW: Joins its two neighbours.
# Entry: the task. Exit: nothing.
.section .text.TaskRemove, "ax", @progbits
.globl TaskRemove
TaskRemove:
    lw $v1, 0x0($a0)
    lw $v0, 0x4($a0)
    nop
    sw $v0, 0x4($v1)
    jr $ra
     sw $v1, 0x0($v0)

# @routine ending 800A32F0 TaskRest
# WHAT IT DOES: Lets a task rest.
# HOW: It stays in the list and is not called. Nothing is known to reach it.
# Entry: the task. Exit: nothing.
.section .text.TaskRest, "ax", @progbits
.globl TaskRest
TaskRest:
    ori $v0, $zero, 0x8
    jr $ra
     sb $v0, 0xE($a0)

# @routine ending 800A32FC TaskResume
# WHAT IT DOES: Lets a task run.
# HOW: Sets its state. Nothing is known to reach it.
# Entry: the task. Exit: nothing.
.section .text.TaskResume, "ax", @progbits
.globl TaskResume
TaskResume:
    ori $v0, $zero, 0x4
    jr $ra
     sb $v0, 0xE($a0)

# @routine ending 800A3308 TaskMarkOver
# WHAT IT DOES: Marks a task as over.
# HOW: Sets its state; no routine here takes such a task out. Nothing is known to reach it.
# Entry: the task. Exit: nothing.
.section .text.TaskMarkOver, "ax", @progbits
.globl TaskMarkOver
TaskMarkOver:
    ori $v0, $zero, 0x10
    jr $ra
     sb $v0, 0xE($a0)

# @routine ending 800A3314 TaskFind
# WHAT IT DOES: Looks for a task by its kind.
# HOW: Goes through the list from the highest rank down.
# Entry: the kind. Exit: the task, 0 when there is none.
.section .text.TaskFind, "ax", @progbits
.globl TaskFind
TaskFind:
    lui $v1, %hi(D_800AF3CC)
    lw $v1, %lo(D_800AF3CC)($v1)
    nop
    lw $v0, 0x4($v1)
    nop
    beq $v0, $zero, .L800A335C
     sll $v0, $a0, 16
    sra $a0, $v0, 16
.L800A3334:
    lhu $v0, 0xC($v1)
    nop
    beq $v0, $a0, .L800A3360
     addu $v0, $v1, $zero
    lw $v1, 0x4($v1)
    nop
    lw $v0, 0x4($v1)
    nop
    bne $v0, $zero, .L800A3334
     nop
.L800A335C:
    addu $v0, $zero, $zero
.L800A3360:
    jr $ra
     nop
