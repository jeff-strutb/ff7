# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A1368 FieldFilesRead
# WHAT IT DOES: Reads the pictures and the file of the field that begins, and points at the file's parts.
# HOW: Pictures that were read ahead lie packed at 801B0000 and are only unpacked; the others are read and unpacked
#      from the disc. Then comes the field's file itself.
# Entry: field_number, the field; preloadState, not 0 when its pictures were read ahead.
# Exit: field_lines, encounter_tables, model_list and model_entries point into the file.
.section .text.FieldFilesRead, "ax", @progbits
.globl FieldFilesRead
FieldFilesRead:
    lui $v0, %hi(preloadState)
    lh $v0, %lo(preloadState)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800A13D0
     sw $ra, 0x10($sp)
    lui $a2, 0x8012
    ori $a2, $a2, 0x8000
    lui $v1, %hi(field_number)
    lh $v1, %lo(field_number)($v1)
    lui $a1, %hi(field_picture_places)
    addiu $a1, $a1, %lo(field_picture_places)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v1, $v0, $a1
    addu $a1, $a1, $v0
    lw $a0, 0x0($v1)
    lw $a1, 0x4($a1)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A13B8:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A13B8
     lui $a2, 0x8011
    j .L800A13F0
     nop
.L800A13D0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A13D0
     lui $a0, 0x801B
    lui $a1, 0x8012
    jal FileUnpack
     ori $a1, $a1, 0x8000
    lui $a2, 0x8011
.L800A13F0:
    ori $a2, $a2, 0x4FE4
    lui $v1, %hi(field_number)
    lh $v1, %lo(field_number)($v1)
    lui $a1, %hi(field_file_places)
    addiu $a1, $a1, %lo(field_file_places)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v1, $v0, $a1
    addu $a1, $a1, $v0
    lw $a0, 0x0($v1)
    lw $a1, 0x4($a1)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A1428:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A1428
     nop
    lui $v0, %hi(trigger_section)
    lw $v0, %lo(trigger_section)($v0)
    lui $v1, %hi(encounter_section)
    lw $v1, %lo(encounter_section)($v1)
    lw $v0, 0x0($v0)
    nop
    lui $at, %hi(field_lines)
    sw $v0, %lo(field_lines)($at)
    lw $v0, 0x0($v1)
    lui $v1, %hi(model_section)
    lw $v1, %lo(model_section)($v1)
    lui $at, %hi(encounter_tables)
    sw $v0, %lo(encounter_tables)($at)
    lw $v0, 0x0($v1)
    nop
    lui $at, %hi(model_list)
    sw $v0, %lo(model_list)($at)
    addiu $v0, $v0, 0x4
    lui $at, %hi(model_entries)
    sw $v0, %lo(model_entries)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800A1498 NextFieldDrop
# WHAT IT DOES: Drops the pictures that are read ahead for the next field.
# HOW: Stops the disc when they are still on their way.
# Entry: nothing. Exit: preloadState and kept_field are 0.
.section .text.NextFieldDrop, "ax", @progbits
.globl NextFieldDrop
NextFieldDrop:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(preloadState)
    lh $v1, %lo(preloadState)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A14B8
     sw $ra, 0x10($sp)
    jal DiscStop
     nop
.L800A14B8:
    lui $at, %hi(kept_field)
    sh $zero, %lo(kept_field)($at)
    lui $at, %hi(preloadState)
    sh $zero, %lo(preloadState)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800A14D8 NextFieldRead
# WHAT IT DOES: Reads the pictures of the field ahead that the nearest exit leads to.
# HOW: Compares squares of distances to the first end of the 12 exits. Pictures of 0x4E000 bytes and more are too
#      large for the place and are left. Field 64 and those below it are parts of the world map or other games; for
#      them one and the same file is read. While another field is asked for, what was read ahead is dropped.
# Entry: the player's model, the exits. Exit: preloadField the field, kept_field the one that is read, preloadState 1.
.section .text.NextFieldRead, "ax", @progbits
.globl NextFieldRead
NextFieldRead:
    addiu $sp, $sp, -0x20
    addu $a3, $a1, $zero
    lui $t0, 0x7FFF
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $v0, 0xC($a0)
    lui $t1, %hi(D_1F800004)
    sra $v0, $v0, 12
    sw $v0, %lo(D_1F800000)($t1)
    lw $v0, 0x10($a0)
    nop
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lw $v0, 0x14($a0)
    lui $v1, %hi(D_8009AC26)
    lbu $v1, %lo(D_8009AC26)($v1)
    sra $v0, $v0, 12
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    bne $v1, $zero, .L800A15A8
     ori $t0, $t0, 0xFFFF
    addu $a2, $zero, $zero
    ori $t2, $zero, 0x7FFF
    addiu $a1, $a1, 0x12
.L800A153C:
    lhu $v0, 0x0($a1)
    nop
    beq $v0, $t2, .L800A1598
     addiu $a2, $a2, 0x1
    lh $v0, 0x0($a3)
    lw $v1, %lo(D_1F800000)($t1)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v0, -0x10($a1)
    lw $v1, %lo(D_1F800004)($t1)
    mflo $a0
    subu $v0, $v0, $v1
    mult $v0, $v0
    mflo $v0
    addu $a0, $a0, $v0
    slt $v0, $a0, $t0
    beq $v0, $zero, .L800A1598
     nop
    lhu $v0, 0x0($a1)
    addu $t0, $a0, $zero
    lui $at, %hi(preloadField)
    sh $v0, %lo(preloadField)($at)
.L800A1598:
    addiu $a1, $a1, 0x18
    slti $v0, $a2, 0xC
    bne $v0, $zero, .L800A153C
     addiu $a3, $a3, 0x18
.L800A15A8:
    lui $a0, %hi(D_8009ABF5)
    lbu $a0, %lo(D_8009ABF5)($a0)
    ori $v0, $zero, 0x3
    beq $a0, $v0, .L800A15E0
     nop
    lui $v0, %hi(movieInUse)
    lhu $v0, %lo(movieInUse)($v0)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A15E0
     ori $v0, $zero, 0x2
    bne $a0, $v0, .L800A15F0
     nop
.L800A15E0:
    jal NextFieldDrop
     nop
    j .L800A16B8
     nop
.L800A15F0:
    lui $v0, %hi(kept_field)
    lh $v0, %lo(kept_field)($v0)
    lui $a0, %hi(preloadField)
    lh $a0, %lo(preloadField)($a0)
    nop
    beq $v0, $a0, .L800A16B8
     lui $v0, 0x4
    ori $v0, $v0, 0xDFFF
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800DA5C4)
    addiu $at, $at, %lo(D_800DA5C4)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    lui $s0, %hi(D_800DA5C4)
    addiu $s0, $s0, %lo(D_800DA5C4)
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800A16B8
     nop
    jal NextFieldDrop
     nop
    lui $v0, %hi(preloadField)
    lhu $v0, %lo(preloadField)($v0)
    nop
    lui $at, %hi(kept_field)
    sh $v0, %lo(kept_field)($at)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x41
    bne $v0, $zero, .L800A1694
     lui $a2, 0x801B
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v1, $s0, $v0
    addu $v0, $v0, $s0
    lw $a0, -0x4($v1)
    lw $a1, 0x0($v0)
    j .L800A16A4
     nop
.L800A1694:
    lui $a0, %hi(other_picture_sector)
    lw $a0, %lo(other_picture_sector)($a0)
    lui $a1, %hi(other_picture_size)
    lw $a1, %lo(other_picture_size)($a1)
.L800A16A4:
    jal DiscRead
     addu $a3, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(preloadState)
    sh $v0, %lo(preloadState)($at)
.L800A16B8:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
