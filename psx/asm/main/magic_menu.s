# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001C0EC ArrangeMagicMenu
# WHAT IT DOES: Puts a member's spells in the order chosen in the settings.
# HOW: The spells fall into four groups, and the setting says which group comes first. A table gives
#      each spell's group and place. Then the lines are written again, three to a row, and rows with
#      nothing in them are left out. Two spells never act four times: 25, and 71 counted with the
#      summons.
# Entry: the member. Exit: his spell lines.
.section .text.ArrangeMagicMenu, "ax", @progbits
.globl ArrangeMagicMenu
ArrangeMagicMenu:
    addiu $sp, $sp, -0x290
    addu $t2, $zero, $zero
    ori $t0, $zero, 0xFF
    addiu $t1, $sp, 0x98
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D954)
    addiu $v1, $v1, %lo(D_8009D954)
    addu $t9, $v0, $v1
    addu $a2, $t9, $zero
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    addu $a3, $sp, $zero
    srl $v0, $v0, 10
    andi $t3, $v0, 0x7
.L8001C12C:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    swl $v0, 0xD3($a3)
    swr $v0, 0xD0($a3)
    swl $v1, 0xD7($a3)
    swr $v1, 0xD4($a3)
    lbu $v0, 0x0($a2)
    nop
    beq $v0, $t0, .L8001C160
     addu $v0, $t1, $v0
    sb $t2, 0x0($v0)
.L8001C160:
    sb $t0, 0x0($a2)
    addiu $a2, $a2, 0x8
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x38
    bne $v0, $zero, .L8001C12C
     addiu $a3, $a3, 0x8
    addu $t2, $zero, $zero
    ori $a1, $zero, 0xFF
    addu $a0, $sp, $zero
.L8001C184:
    ori $v1, $zero, 0x17
    addiu $v0, $a0, 0x17
.L8001C18C:
    sb $a1, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L8001C18C
     addiu $v0, $v0, -0x1
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x4
    bne $v0, $zero, .L8001C184
     addiu $a0, $a0, 0x18
    addu $t2, $zero, $zero
    lui $v1, %hi(spell_group_orders)
    addiu $v1, $v1, %lo(spell_group_orders)
    sll $v0, $t3, 2
    addu $a1, $v0, $v1
.L8001C1C0:
    lui $at, %hi(spell_places)
    addu $at, $at, $t2
    lbu $a0, %lo(spell_places)($at)
    nop
    srl $v0, $a0, 5
    addu $v0, $a1, $v0
    lbu $v1, 0x0($v0)
    andi $a0, $a0, 0x1F
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $sp
    addu $v0, $v0, $a0
    sb $t2, 0x0($v0)
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x36
    bne $v0, $zero, .L8001C1C0
     ori $v1, $zero, 0xFF
    ori $t2, $zero, 0x37
    addiu $v0, $sp, 0x97
.L8001C210:
    sb $v1, 0x0($v0)
    addiu $t2, $t2, -0x1
    bgez $t2, .L8001C210
     addiu $v0, $v0, -0x1
    addu $t2, $zero, $zero
    ori $a2, $zero, 0xFF
    addiu $a1, $sp, 0x60
    addiu $a0, $sp, 0xD0
.L8001C230:
    lbu $v1, 0x0($a0)
    nop
    andi $v0, $v1, 0xFF
    beq $v0, $a2, .L8001C248
     addu $v0, $a1, $v0
    sb $v1, 0x0($v0)
.L8001C248:
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x38
    bne $v0, $zero, .L8001C230
     addiu $a0, $a0, 0x8
    addu $t2, $zero, $zero
    ori $a3, $zero, 0xFF
    addiu $a2, $sp, 0x60
    addu $a0, $sp, $zero
.L8001C268:
    addu $v1, $a0, $zero
    addiu $a1, $a0, 0x18
.L8001C270:
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $a3, .L8001C28C
     addu $v0, $a2, $v0
    lbu $v0, 0x0($v0)
    nop
    sb $v0, 0x0($v1)
.L8001C28C:
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a1
    bne $v0, $zero, .L8001C270
     nop
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x4
    bne $v0, $zero, .L8001C268
     addiu $a0, $a0, 0x18
    addu $t3, $zero, $zero
    addu $t2, $zero, $zero
    ori $t7, $zero, 0xFF
    addiu $t8, $sp, 0x98
    addu $t5, $sp, $zero
.L8001C2C0:
    addu $t0, $t5, $zero
    addiu $t6, $t5, 0x18
.L8001C2C8:
    lbu $v0, 0x0($t0)
    lbu $a0, 0x1($t0)
    lbu $v1, 0x2($t0)
    and $v0, $v0, $a0
    and $v1, $v1, $v0
    beq $v1, $t7, .L8001C344
     sll $v0, $t3, 3
    addu $a3, $t0, $zero
    addiu $t4, $t0, 0x3
    addu $t1, $v0, $t9
.L8001C2F0:
    lbu $v0, 0x0($a3)
    nop
    beq $v0, $t7, .L8001C330
     addu $v0, $t8, $v0
    lbu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $sp
    lwl $v1, 0xD3($v0)
    lwr $v1, 0xD0($v0)
    lwl $a0, 0xD7($v0)
    lwr $a0, 0xD4($v0)
    swl $v1, 0x3($t1)
    swr $v1, 0x0($t1)
    swl $a0, 0x7($t1)
    swr $a0, 0x4($t1)
.L8001C330:
    addiu $t1, $t1, 0x8
    addiu $a3, $a3, 0x1
    slt $v0, $a3, $t4
    bne $v0, $zero, .L8001C2F0
     addiu $t3, $t3, 0x1
.L8001C344:
    addiu $t0, $t0, 0x3
    slt $v0, $t0, $t6
    bne $v0, $zero, .L8001C2C8
     nop
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x4
    bne $v0, $zero, .L8001C2C0
     addiu $t5, $t5, 0x18
    addu $t2, $zero, $zero
    ori $a3, $zero, 0xFF
    ori $a2, $zero, 0x19
    ori $a1, $zero, 0x47
    addu $a0, $t9, $zero
.L8001C378:
    lbu $v1, 0x0($a0)
    nop
    beq $v1, $a3, .L8001C3A8
     slti $v0, $t2, 0x38
    bne $v0, $zero, .L8001C394
     nop
    addiu $v1, $v1, 0x38
.L8001C394:
    beq $v1, $a2, .L8001C3A4
     nop
    bne $v1, $a1, .L8001C3A8
     nop
.L8001C3A4:
    sb $zero, 0x4($a0)
.L8001C3A8:
    addiu $t2, $t2, 0x1
    slti $v0, $t2, 0x48
    bne $v0, $zero, .L8001C378
     addiu $a0, $a0, 0x8
    addiu $sp, $sp, 0x290
    jr $ra
     nop

# @routine main 8001C3C4 MagicNothing
# WHAT IT DOES: Nothing. A few of the magic programs call it.
# HOW: It is empty.
# Entry: nothing. Exit: nothing.
.section .text.MagicNothing, "ax", @progbits
.globl MagicNothing
MagicNothing:
    jr $ra
     nop

# @behaves main 8001C3CC MemoryCopyFast
# WHAT IT DOES: Copies memory.
# HOW: Sixteen bytes at a time in words, then the rest byte by byte. The original is in assembly: it
#      uses the registers t0 to t3 and loads in a branch's slot.
# Entry: where to, where from, the size. Exit: the copy.
.section .text.MemoryCopyFast, "ax", @progbits
.globl MemoryCopyFast
MemoryCopyFast:
    sltiu $v0, $a2, 0x10
    bne $v0, $zero, .L8001C40C
     nop
.L8001C3D8:
    lw $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0x8($a1)
    lw $t3, 0xC($a1)
    addiu $a1, $a1, 0x10
    sw $t0, 0x0($a0)
    sw $t1, 0x4($a0)
    sw $t2, 0x8($a0)
    sw $t3, 0xC($a0)
    addiu $a2, $a2, -0x10
    sltiu $v0, $a2, 0x10
    beq $v0, $zero, .L8001C3D8
     addiu $a0, $a0, 0x10
.L8001C40C:
    beq $a2, $zero, .L8001C42C
.L8001C410:
     lb $t0, 0x0($a1)
    addiu $a1, $a1, 0x1
    sb $t0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $a2, $a2, -0x1
    bne $a2, $zero, .L8001C410
     nop
.L8001C42C:
    jr $ra
     nop
