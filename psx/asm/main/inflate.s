# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80015D14 TakeHuffmanMemory
# WHAT IT DOES: Takes memory for a table.
# HOW: Takes the next words of a block of 16384 bytes. When it is used up it starts over from the
#      front.
# Entry: the size in bytes. Exit: the memory.
.section .text.TakeHuffmanMemory, "ax", @progbits
.globl TakeHuffmanMemory
TakeHuffmanMemory:
    addiu $sp, $sp, -0x18
    addiu $v0, $a0, 0x3
    lw $a1, %gp_rel(inflate_memory_used)($gp)
    srl $v0, $v0, 2
    addu $v1, $a1, $v0
    sltiu $v0, $v1, 0x1001
    beq $v0, $zero, .L80015D48
     sw $ra, 0x10($sp)
    sw $v1, %gp_rel(inflate_memory_used)($gp)
    lw $v1, %gp_rel(inflate_memory)($gp)
    sll $v0, $a1, 2
    j .L80015D54
     addu $v0, $v1, $v0
.L80015D48:
    sw $zero, %gp_rel(inflate_memory_used)($gp)
    jal TakeHuffmanMemory
     nop
.L80015D54:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80015D64 BuildHuffmanTables
# WHAT IT DOES: Builds the tables that decode one set of codes.
# HOW: Counts the codes of each length, checks that they fit, sorts the values by length, and writes
#      linked tables of a few bits each. A table begins with a link to the one made after it.
# Entry: the codes' lengths, how many, how many values stand for themselves, the base values and
#        extra bits of the others, where the first table goes, the bits to look up at once.
# Exit: 0 when all is well, 1 for a set with gaps, 2 for lengths that cannot be, 3 for no memory. The
#       bits really looked up at once.
.section .text.BuildHuffmanTables, "ax", @progbits
.globl BuildHuffmanTables
BuildHuffmanTables:
    addiu $sp, $sp, -0x5D8
    addu $t9, $a2, $zero
    ori $v1, $zero, 0x10
    lw $t8, 0x5EC($sp)
    lw $a2, 0x5F0($sp)
    addiu $v0, $sp, 0x50
    sw $ra, 0x5D4($sp)
    sw $fp, 0x5D0($sp)
    sw $s7, 0x5CC($sp)
    sw $s6, 0x5C8($sp)
    sw $s5, 0x5C4($sp)
    sw $s4, 0x5C0($sp)
    sw $s3, 0x5BC($sp)
    sw $s2, 0x5B8($sp)
    sw $s1, 0x5B4($sp)
    sw $s0, 0x5B0($sp)
    sw $a1, 0x568($sp)
    sw $a3, 0x570($sp)
.L80015DAC:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L80015DAC
     addiu $v0, $v0, -0x4
    addu $s5, $a0, $zero
    lw $s1, 0x568($sp)
    addiu $a1, $sp, 0x10
.L80015DC8:
    lw $v1, 0x0($s5)
    addiu $s5, $s5, 0x4
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    lw $v0, 0x0($v1)
    addiu $s1, $s1, -0x1
    addiu $v0, $v0, 0x1
    bne $s1, $zero, .L80015DC8
     sw $v0, 0x0($v1)
    lw $v0, 0x10($sp)
    lw $t6, 0x568($sp)
    nop
    bne $v0, $t6, .L80015E10
     ori $s0, $zero, 0x1
    addu $v0, $zero, $zero
    sw $zero, 0x0($t8)
    j .L800162EC
     sw $zero, 0x0($a2)
.L80015E10:
    lw $s7, 0x0($a2)
    addiu $v1, $sp, 0x14
.L80015E18:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L80015E3C
     addu $t2, $s0, $zero
    addiu $s0, $s0, 0x1
    sltiu $v0, $s0, 0x11
    bne $v0, $zero, .L80015E18
     addiu $v1, $v1, 0x4
    addu $t2, $s0, $zero
.L80015E3C:
    sltu $v0, $s7, $t2
    beq $v0, $zero, .L80015E4C
     ori $s1, $zero, 0x10
    addu $s7, $t2, $zero
.L80015E4C:
    addiu $v1, $sp, 0x50
.L80015E50:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L80015E70
     addu $t7, $s1, $zero
    addiu $s1, $s1, -0x1
    bne $s1, $zero, .L80015E50
     addiu $v1, $v1, -0x4
    addu $t7, $s1, $zero
.L80015E70:
    sltu $v0, $t7, $s7
    beq $v0, $zero, .L80015E80
     ori $v0, $zero, 0x1
    addu $s7, $t7, $zero
.L80015E80:
    sllv $t4, $v0, $s0
    sltu $v0, $s0, $t7
    beq $v0, $zero, .L80015EC0
     sw $s7, 0x0($a2)
    addiu $v1, $sp, 0x10
    sll $v0, $s0, 2
    addu $v1, $v0, $v1
.L80015E9C:
    lw $v0, 0x0($v1)
    nop
    subu $t4, $t4, $v0
    bltz $t4, .L80015EE0
     addiu $v1, $v1, 0x4
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $s1
    bne $v0, $zero, .L80015E9C
     sll $t4, $t4, 1
.L80015EC0:
    sll $v1, $s1, 2
    addiu $v0, $sp, 0x10
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    nop
    subu $t4, $t4, $v0
    bgez $t4, .L80015EE8
     addu $s0, $zero, $zero
.L80015EE0:
    j .L800162EC
     ori $v0, $zero, 0x2
.L80015EE8:
    addiu $s5, $sp, 0x14
    addiu $a1, $sp, 0x528
    addiu $s1, $s1, -0x1
    addu $v0, $v0, $t4
    sw $v0, 0x0($v1)
    beq $s1, $zero, .L80015F20
     sw $zero, 0x524($sp)
.L80015F04:
    lw $v0, 0x0($s5)
    addiu $s5, $s5, 0x4
    addiu $s1, $s1, -0x1
    addu $s0, $s0, $v0
    sw $s0, 0x0($a1)
    bne $s1, $zero, .L80015F04
     addiu $a1, $a1, 0x4
.L80015F20:
    addu $s5, $a0, $zero
    addu $s1, $zero, $zero
    addiu $a1, $sp, 0x10
.L80015F2C:
    lw $s0, 0x0($s5)
    nop
    beq $s0, $zero, .L80015F60
     addiu $s5, $s5, 0x4
    sll $v0, $s0, 2
    addu $v0, $v0, $a1
    lw $v1, 0x510($v0)
    nop
    addiu $a0, $v1, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sw $a0, 0x510($v0)
    sw $s1, 0x90($v1)
.L80015F60:
    lw $t6, 0x568($sp)
    addiu $s1, $s1, 0x1
    sltu $v0, $s1, $t6
    bne $v0, $zero, .L80015F2C
     addiu $s6, $zero, -0x1
    addu $s1, $zero, $zero
    addiu $s5, $sp, 0xA0
    subu $s2, $zero, $s7
    addu $t0, $zero, $zero
    addu $s3, $zero, $zero
    slt $v0, $t7, $t2
    sw $zero, 0x520($sp)
    bne $v0, $zero, .L800162DC
     sw $zero, 0x60($sp)
    ori $t5, $zero, 0x1
    sll $t6, $t2, 2
    sw $t6, 0x5A8($sp)
    addiu $t3, $sp, 0x10
    addu $t6, $t6, $t3
    sw $t6, 0x578($sp)
.L80015FB0:
    lw $t6, 0x578($sp)
    nop
    lw $t1, 0x0($t6)
    addiu $v0, $zero, -0x1
    addiu $t1, $t1, -0x1
    beq $t1, $v0, .L800162B8
     addu $v1, $s2, $s7
    sll $fp, $s6, 2
.L80015FD0:
    slt $v0, $v1, $t2
    beq $v0, $zero, .L80016158
     sll $v0, $s6, 2
    addu $s4, $v0, $t3
    addiu $s4, $s4, 0x4
.L80015FE4:
    addiu $fp, $fp, 0x4
    addu $s2, $v1, $zero
    subu $s3, $t7, $s2
    addu $a0, $s3, $zero
    sltu $v0, $s7, $a0
    beq $v0, $zero, .L80016004
     addiu $s6, $s6, 0x1
    addu $a0, $s7, $zero
.L80016004:
    subu $s0, $t2, $s2
    sllv $a2, $t5, $s0
    addiu $v0, $t1, 0x1
    sltu $v0, $v0, $a2
    beq $v0, $zero, .L80016060
     addu $s3, $a0, $zero
    addiu $v0, $a2, -0x1
    subu $a2, $v0, $t1
    lw $t6, 0x5A8($sp)
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $s3
    beq $v0, $zero, .L80016060
     addu $a1, $t3, $t6
.L80016038:
    addiu $a1, $a1, 0x4
    lw $v1, 0x0($a1)
    sll $a2, $a2, 1
    sltu $v0, $v1, $a2
    beq $v0, $zero, .L80016060
     nop
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $s3
    bne $v0, $zero, .L80016038
     subu $a2, $a2, $v1
.L80016060:
    sllv $s3, $t5, $s0
    addiu $a0, $s3, 0x1
    sll $a0, $a0, 3
    sw $t1, 0x580($sp)
    sw $t2, 0x584($sp)
    sw $t3, 0x588($sp)
    sw $t4, 0x58C($sp)
    sw $t5, 0x590($sp)
    sw $t7, 0x598($sp)
    sw $t8, 0x59C($sp)
    jal TakeHuffmanMemory
     sw $t9, 0x5A0($sp)
    addu $t0, $v0, $zero
    lw $t1, 0x580($sp)
    lw $t2, 0x584($sp)
    lw $t3, 0x588($sp)
    lw $t4, 0x58C($sp)
    lw $t5, 0x590($sp)
    lw $t7, 0x598($sp)
    lw $t8, 0x59C($sp)
    lw $t9, 0x5A0($sp)
    bne $t0, $zero, .L800160D8
     nop
    beq $s6, $zero, .L800162EC
     ori $v0, $zero, 0x3
    lw $a0, 0x60($sp)
    jal FreeHuffmanTables
     nop
    j .L800162EC
     ori $v0, $zero, 0x3
.L800160D8:
    lw $v0, %gp_rel(inflate_table_entries)($gp)
    nop
    addiu $v0, $v0, 0x1
    addu $v0, $v0, $s3
    sw $v0, %gp_rel(inflate_table_entries)($gp)
    addiu $v0, $t0, 0x8
    sw $v0, 0x0($t8)
    addiu $t8, $t0, 0x4
    sw $zero, 0x4($t0)
    addu $t0, $v0, $zero
    beq $s6, $zero, .L80016144
     sw $t0, 0x50($s4)
    addiu $v1, $s0, 0x10
    subu $v0, $s2, $s7
    srlv $s0, $s1, $v0
    addu $v0, $sp, $fp
    sw $s1, 0x510($s4)
    sb $s7, 0x59($sp)
    sb $v1, 0x58($sp)
    sw $t0, 0x5C($sp)
    lw $v1, 0x5C($v0)
    sll $v0, $s0, 3
    addu $v0, $v0, $v1
    lw $v1, 0x58($sp)
    lw $a0, 0x5C($sp)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
.L80016144:
    addu $v1, $s2, $s7
    slt $v0, $v1, $t2
    bne $v0, $zero, .L80015FE4
     addiu $s4, $s4, 0x4
    addiu $s4, $s4, -0x4
.L80016158:
    lw $t6, 0x568($sp)
    subu $v0, $t2, $s2
    sb $v0, 0x59($sp)
    addiu $v0, $sp, 0xA0
    sll $v1, $t6, 2
    addu $v0, $v0, $v1
    sltu $v0, $s5, $v0
    bne $v0, $zero, .L80016184
     ori $v0, $zero, 0x63
    j .L800161F0
     sb $v0, 0x58($sp)
.L80016184:
    lw $v1, 0x0($s5)
    nop
    sltu $v0, $v1, $t9
    beq $v0, $zero, .L800161B4
     sltiu $v0, $v1, 0x100
    beq $v0, $zero, .L800161A4
     ori $a0, $zero, 0xF
    ori $a0, $zero, 0x10
.L800161A4:
    sb $a0, 0x58($sp)
    lw $v0, 0x0($s5)
    j .L800161EC
     addiu $s5, $s5, 0x4
.L800161B4:
    subu $v0, $v1, $t9
    lw $t6, 0x5E8($sp)
    sll $v0, $v0, 1
    addu $v0, $v0, $t6
    lhu $v0, 0x0($v0)
    nop
    sb $v0, 0x58($sp)
    lw $v0, 0x0($s5)
    lw $t6, 0x570($sp)
    subu $v0, $v0, $t9
    sll $v0, $v0, 1
    addu $v0, $v0, $t6
    lhu $v0, 0x0($v0)
    addiu $s5, $s5, 0x4
.L800161EC:
    sh $v0, 0x5C($sp)
.L800161F0:
    subu $v0, $t2, $s2
    sllv $a2, $t5, $v0
    srlv $s0, $s1, $s2
    sltu $v0, $s0, $s3
    beq $v0, $zero, .L80016234
     sll $v0, $s0, 3
    addu $a3, $v0, $t0
.L8001620C:
    lw $v0, 0x58($sp)
    lw $v1, 0x5C($sp)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sll $v0, $a2, 3
    addu $a3, $a3, $v0
    addu $s0, $s0, $a2
    sltu $v0, $s0, $s3
    bne $v0, $zero, .L8001620C
     nop
.L80016234:
    addiu $v0, $t2, -0x1
    sllv $s0, $t5, $v0
    and $v0, $s1, $s0
    beq $v0, $zero, .L8001625C
     nop
.L80016248:
    xor $s1, $s1, $s0
    srl $s0, $s0, 1
    and $v0, $s1, $s0
    bne $v0, $zero, .L80016248
     nop
.L8001625C:
    xor $s1, $s1, $s0
    sllv $v0, $t5, $s2
    addiu $v0, $v0, -0x1
    addu $v1, $fp, $t3
    lw $v1, 0x510($v1)
    and $v0, $s1, $v0
    beq $v0, $v1, .L800162A8
     sll $v0, $s6, 2
    ori $a1, $zero, 0x1
    addu $a0, $v0, $t3
.L80016284:
    addiu $a0, $a0, -0x4
    addiu $fp, $fp, -0x4
    subu $s2, $s2, $s7
    sllv $v0, $a1, $s2
    addiu $v0, $v0, -0x1
    lw $v1, 0x510($a0)
    and $v0, $s1, $v0
    bne $v0, $v1, .L80016284
     addiu $s6, $s6, -0x1
.L800162A8:
    addiu $t1, $t1, -0x1
    addiu $v0, $zero, -0x1
    bne $t1, $v0, .L80015FD0
     addu $v1, $s2, $s7
.L800162B8:
    lw $t6, 0x5A8($sp)
    addiu $t2, $t2, 0x1
    addiu $t6, $t6, 0x4
    sw $t6, 0x5A8($sp)
    lw $t6, 0x578($sp)
    slt $v0, $t7, $t2
    addiu $t6, $t6, 0x4
    beq $v0, $zero, .L80015FB0
     sw $t6, 0x578($sp)
.L800162DC:
    beq $t4, $zero, .L800162EC
     addu $v0, $zero, $zero
    xori $v0, $t7, 0x1
    sltu $v0, $zero, $v0
.L800162EC:
    lw $ra, 0x5D4($sp)
    lw $fp, 0x5D0($sp)
    lw $s7, 0x5CC($sp)
    lw $s6, 0x5C8($sp)
    lw $s5, 0x5C4($sp)
    lw $s4, 0x5C0($sp)
    lw $s3, 0x5BC($sp)
    lw $s2, 0x5B8($sp)
    lw $s1, 0x5B4($sp)
    lw $s0, 0x5B0($sp)
    addiu $sp, $sp, 0x5D8
    jr $ra
     nop

# @routine main 80016320 FreeHuffmanTables
# WHAT IT DOES: Gives the memory of linked tables back.
# HOW: Goes along the links. The memory is only a block on the stack, so nothing is given back.
# Entry: the first table. Exit: 0.
.section .text.FreeHuffmanTables, "ax", @progbits
.globl FreeHuffmanTables
FreeHuffmanTables:
    beq $a0, $zero, .L80016338
     nop
.L80016328:
    lw $a0, -0x4($a0)
    nop
    bne $a0, $zero, .L80016328
     nop
.L80016338:
    jr $ra
     addu $v0, $zero, $zero

# @routine main 80016340 InflateCodes
# WHAT IT DOES: Unpacks the codes of one block.
# HOW: Looks bits up in the first table. A letter is written. A length is followed by a distance from
#      the second table, and that many bytes are copied from what is unpacked.
# Entry: the tables for lengths and distances, the bits to look up at once in each. Exit: 0, or 1 for
#        a code that does not exist.
.section .text.InflateCodes, "ax", @progbits
.globl InflateCodes
InflateCodes:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $t8, $zero, 0x63
    lui $t7, %hi(inflate_bit_masks)
    addiu $t7, $t7, %lo(inflate_bit_masks)
    sll $v0, $a2, 1
    lui $at, %hi(inflate_bit_masks)
    addu $at, $at, $v0
    lhu $a0, %lo(inflate_bit_masks)($at)
    sll $v0, $a3, 1
    lw $t2, %gp_rel(inflate_bits)($gp)
    lw $t1, %gp_rel(inflate_bit_count)($gp)
    lw $t5, %gp_rel(inflate_written)($gp)
    lui $at, %hi(inflate_bit_masks)
    addu $at, $at, $v0
    lhu $t9, %lo(inflate_bit_masks)($at)
.L80016384:
    sltu $v0, $t1, $a2
.L80016388:
    beq $v0, $zero, .L800163C8
     and $v0, $t2, $a0
    lw $t0, %gp_rel(inflate_source)($gp)
.L80016394:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $t0, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $t1
    or $t2, $t2, $v0
    addiu $t1, $t1, 0x8
    sltu $v0, $t1, $a2
    bne $v0, $zero, .L80016394
     and $v0, $t2, $a0
.L800163C8:
    sll $v0, $v0, 3
    addu $t3, $s0, $v0
    lbu $t0, 0x0($t3)
    nop
    sltiu $v0, $t0, 0x11
    bne $v0, $zero, .L8001646C
     nop
    lw $t4, %gp_rel(inflate_source)($gp)
.L800163E8:
    beq $t0, $t8, .L80016570
     addiu $t0, $t0, -0x10
    lbu $v0, 0x1($t3)
    nop
    srlv $t2, $t2, $v0
    subu $t1, $t1, $v0
    sltu $v0, $t1, $t0
    beq $v0, $zero, .L80016440
     sll $v0, $t0, 1
.L8001640C:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $t4, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $t1
    or $t2, $t2, $v0
    addiu $t1, $t1, 0x8
    sltu $v0, $t1, $t0
    bne $v0, $zero, .L8001640C
     sll $v0, $t0, 1
.L80016440:
    addu $v0, $v0, $t7
    lhu $v0, 0x0($v0)
    lw $v1, 0x4($t3)
    and $v0, $t2, $v0
    sll $v0, $v0, 3
    addu $t3, $v1, $v0
    lbu $t0, 0x0($t3)
    nop
    sltiu $v0, $t0, 0x11
    beq $v0, $zero, .L800163E8
     nop
.L8001646C:
    lbu $v0, 0x1($t3)
    nop
    srlv $t2, $t2, $v0
    subu $t1, $t1, $v0
    ori $v0, $zero, 0x10
    bne $t0, $v0, .L800164A0
     ori $v0, $zero, 0xF
    lw $v0, %gp_rel(inflate_target)($gp)
    lhu $v1, 0x4($t3)
    addu $v0, $v0, $t5
    addiu $t5, $t5, 0x1
    j .L80016384
     sb $v1, 0x0($v0)
.L800164A0:
    beq $t0, $v0, .L800166A0
     sltu $v0, $t1, $t0
    beq $v0, $zero, .L800164E8
     sll $v0, $t0, 1
    lw $t4, %gp_rel(inflate_source)($gp)
.L800164B4:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $t4, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $t1
    or $t2, $t2, $v0
    addiu $t1, $t1, 0x8
    sltu $v0, $t1, $t0
    bne $v0, $zero, .L800164B4
     sll $v0, $t0, 1
.L800164E8:
    addu $v0, $v0, $t7
    subu $t1, $t1, $t0
    lhu $v0, 0x0($v0)
    lhu $v1, 0x4($t3)
    and $v0, $t2, $v0
    addu $t6, $v1, $v0
    sltu $v0, $t1, $a3
    beq $v0, $zero, .L80016544
     srlv $t2, $t2, $t0
    lw $t0, %gp_rel(inflate_source)($gp)
.L80016510:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $t0, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $t1
    or $t2, $t2, $v0
    addiu $t1, $t1, 0x8
    sltu $v0, $t1, $a3
    bne $v0, $zero, .L80016510
     nop
.L80016544:
    and $v0, $t2, $t9
    sll $v0, $v0, 3
    addu $t3, $a1, $v0
    lbu $t0, 0x0($t3)
    nop
    sltiu $v0, $t0, 0x11
    bne $v0, $zero, .L800165F4
     nop
    lw $t4, %gp_rel(inflate_source)($gp)
.L80016568:
    bne $t0, $t8, .L80016578
     addiu $t0, $t0, -0x10
.L80016570:
    j .L800166B0
     ori $v0, $zero, 0x1
.L80016578:
    lbu $v0, 0x1($t3)
    nop
    srlv $t2, $t2, $v0
    subu $t1, $t1, $v0
    sltu $v0, $t1, $t0
    beq $v0, $zero, .L800165C8
     sll $v0, $t0, 1
.L80016594:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $t4, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $t1
    or $t2, $t2, $v0
    addiu $t1, $t1, 0x8
    sltu $v0, $t1, $t0
    bne $v0, $zero, .L80016594
     sll $v0, $t0, 1
.L800165C8:
    addu $v0, $v0, $t7
    lhu $v0, 0x0($v0)
    lw $v1, 0x4($t3)
    and $v0, $t2, $v0
    sll $v0, $v0, 3
    addu $t3, $v1, $v0
    lbu $t0, 0x0($t3)
    nop
    sltiu $v0, $t0, 0x11
    beq $v0, $zero, .L80016568
     nop
.L800165F4:
    lbu $v0, 0x1($t3)
    nop
    srlv $t2, $t2, $v0
    subu $t1, $t1, $v0
    sltu $v0, $t1, $t0
    beq $v0, $zero, .L80016648
     nop
    lw $t4, %gp_rel(inflate_source)($gp)
.L80016614:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $t4, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $t1
    or $t2, $t2, $v0
    addiu $t1, $t1, 0x8
    sltu $v0, $t1, $t0
    bne $v0, $zero, .L80016614
     nop
.L80016648:
    subu $t1, $t1, $t0
    sll $v0, $t0, 1
    addu $v0, $v0, $t7
    lhu $v1, 0x4($t3)
    lhu $v0, 0x0($v0)
    subu $v1, $t5, $v1
    and $v0, $t2, $v0
    subu $t3, $v1, $v0
    srlv $t2, $t2, $t0
    beq $t6, $zero, .L80016384
     addu $t0, $t6, $zero
.L80016674:
    lw $v0, %gp_rel(inflate_target)($gp)
    addiu $t0, $t0, -0x1
    addu $v1, $v0, $t3
    addiu $t3, $t3, 0x1
    addu $v0, $v0, $t5
    lbu $v1, 0x0($v1)
    addiu $t5, $t5, 0x1
    bne $t0, $zero, .L80016674
     sb $v1, 0x0($v0)
    j .L80016388
     sltu $v0, $t1, $a2
.L800166A0:
    addu $v0, $zero, $zero
    sw $t5, %gp_rel(inflate_written)($gp)
    sw $t2, %gp_rel(inflate_bits)($gp)
    sw $t1, %gp_rel(inflate_bit_count)($gp)
.L800166B0:
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800166C0 InflateStoredBlock
# WHAT IT DOES: Copies a block that was stored without packing.
# HOW: Goes to the next whole byte. The size stands there twice, the second time with its bits turned
#      round.
# Entry: nothing. Exit: 0, or 1 when the two sizes do not agree.
.section .text.InflateStoredBlock, "ax", @progbits
.globl InflateStoredBlock
InflateStoredBlock:
    lw $a1, %gp_rel(inflate_bits)($gp)
    lw $a0, %gp_rel(inflate_bit_count)($gp)
    lw $t0, %gp_rel(inflate_written)($gp)
    andi $a3, $a0, 0x7
    subu $a0, $a0, $a3
    sltiu $v0, $a0, 0x10
    beq $v0, $zero, .L80016718
     srlv $a1, $a1, $a3
    lw $a2, %gp_rel(inflate_source)($gp)
.L800166E4:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a2, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $a0
    or $a1, $a1, $v0
    addiu $a0, $a0, 0x8
    sltiu $v0, $a0, 0x10
    bne $v0, $zero, .L800166E4
     nop
.L80016718:
    andi $a3, $a1, 0xFFFF
    addiu $a0, $a0, -0x10
    sltiu $v0, $a0, 0x10
    beq $v0, $zero, .L80016764
     srl $a1, $a1, 16
    lw $a2, %gp_rel(inflate_source)($gp)
.L80016730:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a2, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $a0
    or $a1, $a1, $v0
    addiu $a0, $a0, 0x8
    sltiu $v0, $a0, 0x10
    bne $v0, $zero, .L80016730
     nop
.L80016764:
    nor $v0, $zero, $a1
    andi $v0, $v0, 0xFFFF
    bne $a3, $v0, .L80016800
     ori $v0, $zero, 0x1
    srl $a1, $a1, 16
    addiu $a3, $a3, -0x1
    addiu $v0, $zero, -0x1
    beq $a3, $v0, .L800167F0
     addiu $a0, $a0, -0x10
    addiu $t1, $zero, -0x1
.L8001678C:
    sltiu $v0, $a0, 0x8
    beq $v0, $zero, .L800167D0
     nop
    lw $a2, %gp_rel(inflate_source)($gp)
.L8001679C:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a2, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $a0
    or $a1, $a1, $v0
    addiu $a0, $a0, 0x8
    sltiu $v0, $a0, 0x8
    bne $v0, $zero, .L8001679C
     nop
.L800167D0:
    addiu $a0, $a0, -0x8
    lw $v0, %gp_rel(inflate_target)($gp)
    addiu $a3, $a3, -0x1
    addu $v0, $v0, $t0
    addiu $t0, $t0, 0x1
    sb $a1, 0x0($v0)
    bne $a3, $t1, .L8001678C
     srl $a1, $a1, 8
.L800167F0:
    addu $v0, $zero, $zero
    sw $t0, %gp_rel(inflate_written)($gp)
    sw $a1, %gp_rel(inflate_bits)($gp)
    sw $a0, %gp_rel(inflate_bit_count)($gp)
.L80016800:
    jr $ra
     nop

# @routine main 80016808 InflateFixedBlock
# WHAT IT DOES: Unpacks a block that uses the codes the method itself lays down.
# HOW: Writes down the lengths of these codes, builds the two tables and unpacks with them.
# Entry: nothing. Exit: 0, or the number of an error.
.section .text.InflateFixedBlock, "ax", @progbits
.globl InflateFixedBlock
InflateFixedBlock:
    addiu $sp, $sp, -0x4B8
    ori $v1, $zero, 0x8
    sw $s0, 0x4B0($sp)
    ori $s0, $zero, 0x8F
    addiu $v0, $sp, 0x25C
    sw $ra, 0x4B4($sp)
.L80016820:
    sw $v1, 0x0($v0)
    addiu $s0, $s0, -0x1
    bgez $s0, .L80016820
     addiu $v0, $v0, -0x4
    ori $s0, $zero, 0x90
    ori $a0, $zero, 0x9
    addiu $v1, $sp, 0x260
.L8001683C:
    sw $a0, 0x0($v1)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x100
    bne $v0, $zero, .L8001683C
     addiu $v1, $v1, 0x4
    slti $v0, $s0, 0x118
    beq $v0, $zero, .L8001687C
     sll $v0, $s0, 2
    ori $a0, $zero, 0x7
    addiu $v1, $sp, 0x20
    addu $v1, $v0, $v1
.L80016868:
    sw $a0, 0x0($v1)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x118
    bne $v0, $zero, .L80016868
     addiu $v1, $v1, 0x4
.L8001687C:
    slti $v0, $s0, 0x120
    beq $v0, $zero, .L800168A8
     ori $a0, $zero, 0x8
    addiu $v1, $sp, 0x20
    sll $v0, $s0, 2
    addu $v1, $v0, $v1
.L80016894:
    sw $a0, 0x0($v1)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x120
    bne $v0, $zero, .L80016894
     addiu $v1, $v1, 0x4
.L800168A8:
    addiu $a0, $sp, 0x20
    ori $a1, $zero, 0x120
    ori $a2, $zero, 0x101
    lui $a3, %hi(inflate_length_bases)
    addiu $a3, $a3, %lo(inflate_length_bases)
    ori $v0, $zero, 0x7
    sw $v0, 0x4A4($sp)
    lui $v0, %hi(inflate_length_extras)
    addiu $v0, $v0, %lo(inflate_length_extras)
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x4A0
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x4A4
    jal BuildHuffmanTables
     sw $v0, 0x18($sp)
    addu $s0, $v0, $zero
    bne $s0, $zero, .L800169A4
     ori $a0, $zero, 0x5
    addiu $v1, $sp, 0x20
.L800168F4:
    sw $a0, 0x0($v1)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x1E
    bne $v0, $zero, .L800168F4
     addiu $v1, $v1, 0x4
    addiu $a0, $sp, 0x20
    ori $a1, $zero, 0x1E
    addu $a2, $zero, $zero
    lui $a3, %hi(inflate_distance_bases)
    addiu $a3, $a3, %lo(inflate_distance_bases)
    ori $v0, $zero, 0x5
    sw $v0, 0x4AC($sp)
    lui $v0, %hi(inflate_distance_extras)
    addiu $v0, $v0, %lo(inflate_distance_extras)
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x4A8
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x4AC
    jal BuildHuffmanTables
     sw $v0, 0x18($sp)
    addu $s0, $v0, $zero
    slti $v0, $s0, 0x2
    bne $v0, $zero, .L80016968
     nop
    lw $a0, 0x4A0($sp)
    jal FreeHuffmanTables
     nop
    j .L800169A4
     addu $v0, $s0, $zero
.L80016968:
    lw $a0, 0x4A0($sp)
    lw $a1, 0x4A8($sp)
    lw $a2, 0x4A4($sp)
    lw $a3, 0x4AC($sp)
    jal InflateCodes
     nop
    bne $v0, $zero, .L800169A4
     ori $v0, $zero, 0x1
    lw $a0, 0x4A0($sp)
    jal FreeHuffmanTables
     nop
    lw $a0, 0x4A8($sp)
    jal FreeHuffmanTables
     nop
    addu $v0, $zero, $zero
.L800169A4:
    lw $ra, 0x4B4($sp)
    lw $s0, 0x4B0($sp)
    addiu $sp, $sp, 0x4B8
    jr $ra
     nop

# @routine main 800169B8 InflateDynamicBlock
# WHAT IT DOES: Unpacks a block that brings its own codes.
# HOW: The lengths of the codes are packed too, with a set of codes of their own that comes first. In
#      them 16 repeats the last length, 17 and 18 stand for runs of 0. Then the two tables are built
#      and the block is unpacked.
# Entry: nothing. Exit: 0, or the number of an error; -1 when a table has gaps.
.section .text.InflateDynamicBlock, "ax", @progbits
.globl InflateDynamicBlock
InflateDynamicBlock:
    addiu $sp, $sp, -0x540
    sw $s0, 0x528($sp)
    lw $s0, %gp_rel(inflate_bit_count)($gp)
    sw $s1, 0x52C($sp)
    lw $s1, %gp_rel(inflate_bits)($gp)
    sw $ra, 0x53C($sp)
    sw $s4, 0x538($sp)
    sw $s3, 0x534($sp)
    sltiu $v0, $s0, 0x5
    beq $v0, $zero, .L80016A1C
     sw $s2, 0x530($sp)
    lw $a0, %gp_rel(inflate_source)($gp)
.L800169E8:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a0, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $s0
    or $s1, $s1, $v0
    addiu $s0, $s0, 0x8
    sltiu $v0, $s0, 0x5
    bne $v0, $zero, .L800169E8
     nop
.L80016A1C:
    andi $v0, $s1, 0x1F
    addiu $s0, $s0, -0x5
    addiu $s3, $v0, 0x101
    sltiu $v0, $s0, 0x5
    beq $v0, $zero, .L80016A6C
     srl $s1, $s1, 5
    lw $a0, %gp_rel(inflate_source)($gp)
.L80016A38:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a0, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $s0
    or $s1, $s1, $v0
    addiu $s0, $s0, 0x8
    sltiu $v0, $s0, 0x5
    bne $v0, $zero, .L80016A38
     nop
.L80016A6C:
    andi $v0, $s1, 0x1F
    addiu $s0, $s0, -0x5
    addiu $s4, $v0, 0x1
    sltiu $v0, $s0, 0x4
    beq $v0, $zero, .L80016ABC
     srl $s1, $s1, 5
    lw $a0, %gp_rel(inflate_source)($gp)
.L80016A88:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a0, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $s0
    or $s1, $s1, $v0
    addiu $s0, $s0, 0x8
    sltiu $v0, $s0, 0x4
    bne $v0, $zero, .L80016A88
     nop
.L80016ABC:
    andi $v0, $s1, 0xF
    srl $s1, $s1, 4
    addiu $t0, $v0, 0x4
    sltiu $v0, $s3, 0x11F
    beq $v0, $zero, .L80016F68
     addiu $s0, $s0, -0x4
    sltiu $v0, $s4, 0x1F
    beq $v0, $zero, .L80016F68
     nop
    beq $t0, $zero, .L80016B5C
     addu $a1, $zero, $zero
    lw $a3, %gp_rel(inflate_source)($gp)
    lui $a2, %hi(inflate_order_lengths)
    addiu $a2, $a2, %lo(inflate_order_lengths)
    j .L80016B28
     sltiu $v0, $s0, 0x3
.L80016AFC:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a3, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $s0
    or $s1, $s1, $v0
    addiu $s0, $s0, 0x8
.L80016B24:
    sltiu $v0, $s0, 0x3
.L80016B28:
    bne $v0, $zero, .L80016AFC
     andi $a0, $s1, 0x7
    srl $s1, $s1, 3
    addiu $s0, $s0, -0x3
    lw $v1, 0x0($a2)
    addiu $a2, $a2, 0x4
    addiu $a1, $a1, 0x1
    addiu $v0, $sp, 0x20
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sltu $v0, $a1, $t0
    bne $v0, $zero, .L80016B24
     sw $a0, 0x0($v1)
.L80016B5C:
    sltiu $v0, $a1, 0x13
    beq $v0, $zero, .L80016B98
     addiu $a0, $sp, 0x20
    lui $v1, %hi(inflate_order_lengths)
    addiu $v1, $v1, %lo(inflate_order_lengths)
    sll $v0, $a1, 2
    addu $v1, $v0, $v1
.L80016B78:
    lw $v0, 0x0($v1)
    addiu $a1, $a1, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sw $zero, 0x0($v0)
    sltiu $v0, $a1, 0x13
    bne $v0, $zero, .L80016B78
     addiu $v1, $v1, 0x4
.L80016B98:
    addiu $a0, $sp, 0x20
    ori $a1, $zero, 0x13
    ori $a2, $zero, 0x13
    addu $a3, $zero, $zero
    ori $v0, $zero, 0x7
    sw $v0, 0x514($sp)
    addiu $v0, $sp, 0x510
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x514
    sw $zero, 0x10($sp)
    jal BuildHuffmanTables
     sw $v0, 0x18($sp)
    addu $s2, $v0, $zero
    beq $s2, $zero, .L80016BE4
     ori $v0, $zero, 0x1
    bne $s2, $v0, .L80016F6C
     addu $v0, $s2, $zero
    j .L80016F14
     nop
.L80016BE4:
    addu $t0, $s3, $s4
    lw $a0, 0x514($sp)
    sltu $v1, $s2, $t0
    sll $v0, $a0, 1
    lui $at, %hi(inflate_bit_masks)
    addu $at, $at, $v0
    lhu $t4, %lo(inflate_bit_masks)($at)
    beq $v1, $zero, .L80016E50
     addu $a2, $zero, $zero
    addu $t2, $a0, $zero
    lw $a3, %gp_rel(inflate_source)($gp)
    addiu $t3, $zero, -0x1
    addiu $t1, $sp, 0x20
    j .L80016C48
     addu $a0, $t1, $zero
.L80016C20:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a3, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $s0
    or $s1, $s1, $v0
    addiu $s0, $s0, 0x8
.L80016C48:
    sltu $v0, $s0, $t2
.L80016C4C:
    bne $v0, $zero, .L80016C20
     and $v0, $s1, $t4
    lw $v1, 0x510($sp)
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    sw $v1, 0x518($sp)
    lbu $a1, 0x1($v1)
    nop
    srlv $s1, $s1, $a1
    subu $s0, $s0, $a1
    lhu $a1, 0x4($v1)
    nop
    sltiu $v0, $a1, 0x10
    beq $v0, $zero, .L80016C9C
     ori $v0, $zero, 0x10
    addu $a2, $a1, $zero
    sw $a1, 0x0($a0)
    addiu $a0, $a0, 0x4
    j .L80016E44
     addiu $s2, $s2, 0x1
.L80016C9C:
    bne $a1, $v0, .L80016D34
     ori $v0, $zero, 0x11
    sltiu $v0, $s0, 0x2
    beq $v0, $zero, .L80016CE4
     andi $v1, $s1, 0x3
.L80016CB0:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a3, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $s0
    or $s1, $s1, $v0
    addiu $s0, $s0, 0x8
    sltiu $v0, $s0, 0x2
    bne $v0, $zero, .L80016CB0
     andi $v1, $s1, 0x3
.L80016CE4:
    addiu $a1, $v1, 0x3
    srl $s1, $s1, 2
    addu $v0, $s2, $a1
    sltu $v0, $t0, $v0
    bne $v0, $zero, .L80016F68
     addiu $s0, $s0, -0x2
    addiu $a1, $v1, 0x2
    beq $a1, $t3, .L80016E48
     sltu $v0, $s2, $t0
    addiu $v1, $zero, -0x1
    sll $v0, $s2, 2
    addu $v0, $v0, $t1
.L80016D14:
    sw $a2, 0x0($v0)
    addiu $v0, $v0, 0x4
    addiu $a0, $a0, 0x4
    addiu $a1, $a1, -0x1
    bne $a1, $v1, .L80016D14
     addiu $s2, $s2, 0x1
    j .L80016E48
     sltu $v0, $s2, $t0
.L80016D34:
    bne $a1, $v0, .L80016DF4
     sltiu $v0, $s0, 0x7
    sltiu $v0, $s0, 0x3
    beq $v0, $zero, .L80016D7C
     andi $v1, $s1, 0x7
.L80016D48:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a3, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $s0
    or $s1, $s1, $v0
    addiu $s0, $s0, 0x8
    sltiu $v0, $s0, 0x3
    bne $v0, $zero, .L80016D48
     andi $v1, $s1, 0x7
.L80016D7C:
    addiu $a1, $v1, 0x3
    srl $s1, $s1, 3
    addu $v0, $s2, $a1
    sltu $v0, $t0, $v0
    bne $v0, $zero, .L80016F68
     addiu $s0, $s0, -0x3
    addiu $a1, $v1, 0x2
    beq $a1, $t3, .L80016E40
     sll $v0, $s2, 2
    addiu $v1, $zero, -0x1
    addu $v0, $v0, $t1
.L80016DA8:
    sw $zero, 0x0($v0)
    addiu $v0, $v0, 0x4
    addiu $a0, $a0, 0x4
    addiu $a1, $a1, -0x1
    bne $a1, $v1, .L80016DA8
     addiu $s2, $s2, 0x1
    j .L80016E44
     addu $a2, $zero, $zero
.L80016DC8:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a3, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $s0
    or $s1, $s1, $v0
    addiu $s0, $s0, 0x8
    sltiu $v0, $s0, 0x7
.L80016DF4:
    bne $v0, $zero, .L80016DC8
     andi $v1, $s1, 0x7F
    addiu $a1, $v1, 0xB
    srl $s1, $s1, 7
    addu $v0, $s2, $a1
    sltu $v0, $t0, $v0
    bne $v0, $zero, .L80016F68
     addiu $s0, $s0, -0x7
    addiu $a1, $v1, 0xA
    beq $a1, $t3, .L80016E40
     sll $v0, $s2, 2
    addiu $v1, $zero, -0x1
    addu $v0, $v0, $t1
.L80016E28:
    sw $zero, 0x0($v0)
    addiu $v0, $v0, 0x4
    addiu $a0, $a0, 0x4
    addiu $a1, $a1, -0x1
    bne $a1, $v1, .L80016E28
     addiu $s2, $s2, 0x1
.L80016E40:
    addu $a2, $zero, $zero
.L80016E44:
    sltu $v0, $s2, $t0
.L80016E48:
    bne $v0, $zero, .L80016C4C
     sltu $v0, $s0, $t2
.L80016E50:
    lw $a0, 0x510($sp)
    jal FreeHuffmanTables
     nop
    addiu $a0, $sp, 0x20
    addu $a1, $s3, $zero
    ori $a2, $zero, 0x101
    lw $v0, %gp_rel(inflate_length_bits)($gp)
    lui $a3, %hi(inflate_length_bases)
    addiu $a3, $a3, %lo(inflate_length_bases)
    sw $s1, %gp_rel(inflate_bits)($gp)
    sw $s0, %gp_rel(inflate_bit_count)($gp)
    sw $v0, 0x514($sp)
    lui $v0, %hi(inflate_length_extras)
    addiu $v0, $v0, %lo(inflate_length_extras)
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x510
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x514
    jal BuildHuffmanTables
     sw $v0, 0x18($sp)
    addu $s2, $v0, $zero
    beq $s2, $zero, .L80016EBC
     ori $v1, $zero, 0x1
    bne $s2, $v1, .L80016F6C
     nop
    j .L80016F6C
     addiu $v0, $zero, -0x1
.L80016EBC:
    sll $a0, $s3, 2
    addiu $v0, $sp, 0x20
    addu $a0, $v0, $a0
    addu $a1, $s4, $zero
    addu $a2, $zero, $zero
    lw $v0, %gp_rel(inflate_distance_bits)($gp)
    lui $a3, %hi(inflate_distance_bases)
    addiu $a3, $a3, %lo(inflate_distance_bases)
    sw $v0, 0x51C($sp)
    lui $v0, %hi(inflate_distance_extras)
    addiu $v0, $v0, %lo(inflate_distance_extras)
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x518
    sw $v0, 0x14($sp)
    addiu $v0, $sp, 0x51C
    jal BuildHuffmanTables
     sw $v0, 0x18($sp)
    addu $s2, $v0, $zero
    beq $s2, $zero, .L80016F28
     ori $v0, $zero, 0x1
    beq $s2, $v0, .L80016F6C
     addiu $v0, $zero, -0x1
.L80016F14:
    lw $a0, 0x510($sp)
    jal FreeHuffmanTables
     nop
    j .L80016F6C
     addu $v0, $s2, $zero
.L80016F28:
    lw $a0, 0x510($sp)
    lw $a1, 0x518($sp)
    lw $a2, 0x514($sp)
    lw $a3, 0x51C($sp)
    jal InflateCodes
     nop
    bne $v0, $zero, .L80016F6C
     ori $v0, $zero, 0x1
    lw $a0, 0x510($sp)
    jal FreeHuffmanTables
     nop
    lw $a0, 0x518($sp)
    jal FreeHuffmanTables
     nop
    j .L80016F6C
     addu $v0, $zero, $zero
.L80016F68:
    ori $v0, $zero, 0x1
.L80016F6C:
    lw $ra, 0x53C($sp)
    lw $s4, 0x538($sp)
    lw $s3, 0x534($sp)
    lw $s2, 0x530($sp)
    lw $s1, 0x52C($sp)
    lw $s0, 0x528($sp)
    addiu $sp, $sp, 0x540
    jr $ra
     nop

# @routine main 80016F90 InflateBlock
# WHAT IT DOES: Unpacks one block.
# HOW: Three bits stand in front: whether it is the last block, and how it was packed.
# Entry: where to put the first of these. Exit: 0, or the number of an error; 2 for a way of packing
#        that does not exist.
.section .text.InflateBlock, "ax", @progbits
.globl InflateBlock
InflateBlock:
    lw $a1, %gp_rel(inflate_bit_count)($gp)
    lw $a2, %gp_rel(inflate_bits)($gp)
    addiu $sp, $sp, -0x18
    bne $a1, $zero, .L80016FD4
     sw $ra, 0x10($sp)
    lw $a3, %gp_rel(inflate_source)($gp)
.L80016FA8:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a3, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $a1
    addiu $a1, $a1, 0x8
    beq $a1, $zero, .L80016FA8
     or $a2, $a2, $v0
.L80016FD4:
    andi $v0, $a2, 0x1
    sw $v0, 0x0($a0)
    addiu $a1, $a1, -0x1
    sltiu $v0, $a1, 0x2
    beq $v0, $zero, .L80017024
     srl $a2, $a2, 1
    lw $a0, %gp_rel(inflate_source)($gp)
.L80016FF0:
    lw $v1, %gp_rel(inflate_read)($gp)
    nop
    addiu $v0, $v1, 0x1
    addu $v1, $a0, $v1
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sllv $v0, $v0, $a1
    or $a2, $a2, $v0
    addiu $a1, $a1, 0x8
    sltiu $v0, $a1, 0x2
    bne $v0, $zero, .L80016FF0
     nop
.L80017024:
    andi $v1, $a2, 0x3
    srl $a2, $a2, 2
    addiu $a1, $a1, -0x2
    ori $v0, $zero, 0x2
    sw $a2, %gp_rel(inflate_bits)($gp)
    sw $a1, %gp_rel(inflate_bit_count)($gp)
    bne $v1, $v0, .L80017054
     nop
    jal InflateDynamicBlock
     nop
    j .L8001707C
     nop
.L80017054:
    bne $v1, $zero, .L8001706C
     ori $v0, $zero, 0x1
    jal InflateStoredBlock
     nop
    j .L8001707C
     nop
.L8001706C:
    bne $v1, $v0, .L8001707C
     ori $v0, $zero, 0x2
    jal InflateFixedBlock
     nop
.L8001707C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001708C InflateBlocks
# WHAT IT DOES: Unpacks all blocks of a file.
# HOW: Goes on until a block says it is the last, then gives back the whole bytes it read too much.
# Entry: nothing. Exit: 0, or the number of an error.
.section .text.InflateBlocks, "ax", @progbits
.globl InflateBlocks
InflateBlocks:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $zero, %gp_rel(inflate_written)($gp)
    sw $zero, %gp_rel(inflate_bit_count)($gp)
    sw $zero, %gp_rel(inflate_bits)($gp)
.L800170A0:
    sw $zero, %gp_rel(inflate_table_entries)($gp)
    jal InflateBlock
     addiu $a0, $sp, 0x10
    bne $v0, $zero, .L800170F8
     nop
    lw $v0, 0x10($sp)
    nop
    beq $v0, $zero, .L800170A0
     nop
    lw $v1, %gp_rel(inflate_bit_count)($gp)
    nop
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L800170F8
     addu $v0, $zero, $zero
.L800170D8:
    lw $v0, %gp_rel(inflate_read)($gp)
    addiu $v1, $v1, -0x8
    sw $v1, %gp_rel(inflate_bit_count)($gp)
    addiu $v0, $v0, -0x1
    sw $v0, %gp_rel(inflate_read)($gp)
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800170D8
     addu $v0, $zero, $zero
.L800170F8:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 80017108 UnpackGzip
# WHAT IT DOES: Unpacks a gzip file.
# HOW: Checks the four bytes that say what it is, goes over the rest of the header, unpacks, and
#      compares the size with the one that stands at the file's end. The check sum is not looked at.
# Entry: the file, where to. Exit: the unpacked size, or -1 when something is wrong.
.section .text.UnpackGzip, "ax", @progbits
.globl UnpackGzip
UnpackGzip:
    addiu $sp, $sp, -0x4020
    addiu $v0, $sp, 0x18
    sw $v0, %gp_rel(inflate_memory)($gp)
    ori $v0, $zero, 0x1
    sw $ra, 0x401C($sp)
    sw $s0, 0x4018($sp)
    sw $a0, %gp_rel(inflate_source)($gp)
    sw $a1, %gp_rel(inflate_target)($gp)
    sw $zero, %gp_rel(inflate_read)($gp)
    sw $zero, %gp_rel(inflate_written)($gp)
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0x2
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x1($a0)
    xori $v1, $v1, 0x1F
    sltu $v1, $zero, $v1
    xori $v0, $v0, 0x8B
    sltu $v0, $zero, $v0
    or $v1, $v1, $v0
    bne $v1, $zero, .L80017224
     addiu $v0, $zero, -0x1
    ori $s0, $zero, 0x3
    sw $s0, %gp_rel(inflate_read)($gp)
    lbu $v1, 0x2($a0)
    ori $v0, $zero, 0x8
    bne $v1, $v0, .L80017224
     addiu $v0, $zero, -0x1
    ori $v0, $zero, 0x4
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x3($a0)
    nop
    bne $v0, $zero, .L80017224
     addiu $v0, $zero, -0x1
    ori $v0, $zero, 0xA
    sw $v0, %gp_rel(inflate_read)($gp)
    jal InflateBlocks
     nop
    beq $v0, $s0, .L800171B0
     nop
    beq $v0, $zero, .L800171B8
     addiu $a1, $sp, 0x10
.L800171B0:
    j .L80017224
     addiu $v0, $zero, -0x1
.L800171B8:
    addiu $a2, $sp, 0x18
.L800171BC:
    lw $a0, %gp_rel(inflate_read)($gp)
    lw $v1, %gp_rel(inflate_source)($gp)
    addiu $v0, $a0, 0x1
    addu $v1, $v1, $a0
    sw $v0, %gp_rel(inflate_read)($gp)
    lbu $v0, 0x0($v1)
    nop
    sb $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $a2
    bne $v0, $zero, .L800171BC
     nop
    lbu $v1, 0x15($sp)
    lbu $a1, 0x14($sp)
    sll $v1, $v1, 8
    or $a1, $a1, $v1
    lbu $v1, 0x17($sp)
    lbu $a0, 0x16($sp)
    sll $v1, $v1, 8
    or $a0, $a0, $v1
    sll $a0, $a0, 16
    lw $v1, %gp_rel(inflate_written)($gp)
    or $a1, $a1, $a0
    bne $a1, $v1, .L80017224
     addiu $v0, $zero, -0x1
    addu $v0, $a1, $zero
.L80017224:
    lw $ra, 0x401C($sp)
    lw $s0, 0x4018($sp)
    addiu $sp, $sp, 0x4020
    jr $ra
     nop
