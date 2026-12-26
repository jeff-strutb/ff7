# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 800110B8 StartNothing
# WHAT IT DOES: Nothing. The compiler calls it at the start of the main routine.
# HOW: An empty routine.
# Entry: nothing. Exit: nothing.
.section .text.StartNothing, "ax", @progbits
.globl StartNothing
StartNothing:
    jr $ra
     nop

# @behaves main 800110C0 ProgramStart
# WHAT IT DOES: Starts the program: the console's own program jumps here.
# HOW: Clears the memory after the program's data, puts the stack at the end of the 2 MB, gives what
#      lies between the program and the stack to the library as free memory, and calls the main
#      routine. The original is assembly. That it sets $gp, $sp and $fp, keeps where it came from in the
#      first cleared word and stops the console at the end, C can only say with the instructions.
# Entry: nothing. Exit: never.
.section .text.ProgramStart, "ax", @progbits
.globl ProgramStart
ProgramStart:
    lui $v0, %hi(cleared_memory)
    addiu $v0, $v0, %lo(cleared_memory)
    lui $v1, %hi(cleared_memory_end)
    addiu $v1, $v1, %lo(cleared_memory_end)
.L800110D0:
    sw $zero, 0x0($v0)
    addiu $v0, $v0, 0x4
    sltu $at, $v0, $v1
    bne $at, $zero, .L800110D0
     nop
    addiu $v0, $zero, 0x4
    nop
    nop
    nop
    nop
    lui $a0, %hi(ram_size)
    addiu $a0, $a0, %lo(ram_size)
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    lui $t0, 0x8000
    or $sp, $v0, $t0
    lui $a0, %hi(cleared_memory_end)
    addiu $a0, $a0, %lo(cleared_memory_end)
    sll $a0, $a0, 3
    srl $a0, $a0, 3
    lui $v1, %hi(stack_size)
    lw $v1, %lo(stack_size)($v1)
    nop
    subu $a1, $v0, $v1
    subu $a1, $a1, $a0
    or $a0, $a0, $t0
    lui $at, %hi(cleared_memory)
    sw $ra, %lo(cleared_memory)($at)
    lui $gp, %hi(swirl_copy_area)
    addiu $gp, $gp, %lo(swirl_copy_area)
    addu $fp, $sp, $zero
    jal InitHeap
     addi $a0, $a0, 0x4
    lui $ra, %hi(cleared_memory)
    lw $ra, %lo(cleared_memory)($ra)
    nop
    jal RunMainMode
     nop
    break 0, 1
