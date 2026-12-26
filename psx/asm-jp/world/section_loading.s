# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A4DDC ResetWorldBlockSlots
# WHAT IT DOES: Sets the loading of map sections up.
# HOW: Chains the eight places for sections and the twenty records for wanted ones to their lists of free ones. The
#      other lists are empty and nothing is being read.
# Entry: nothing. Exit: the lists are ready.
.section .text.ResetWorldBlockSlots, "ax", @progbits
.globl ResetWorldBlockSlots
ResetWorldBlockSlots:
    lui $v0, 0x8015
    ori $v0, $v0, 0x6000
    lui $at, %hi(worldBlockBuffer)
    sw $v0, %lo(worldBlockBuffer)($at)
    addu $a0, $zero, $zero
    lui $a1, %hi(D_800E56F0)
    addiu $a1, $a1, %lo(D_800E56F0)
    sll $v0, $a0, 16
.L800A4DFC:
    sra $v0, $v0, 13
    addu $v1, $v0, $a1
    lui $at, %hi(world_section_places)
    addiu $at, $at, %lo(world_section_places)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L800A4DFC
     sll $v0, $a0, 16
    addu $a0, $zero, $zero
    lui $a1, %hi(D_800E5744)
    addiu $a1, $a1, %lo(D_800E5744)
    sll $v0, $v1, 3
    lui $at, %hi(world_section_places)
    addiu $at, $at, %lo(world_section_places)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $v0, %hi(world_section_places)
    addiu $v0, $v0, %lo(world_section_places)
    lui $at, %hi(free_sections)
    sw $v0, %lo(free_sections)($at)
    lui $at, %hi(unread_sections)
    sw $zero, %lo(unread_sections)($at)
    lui $at, %hi(ready_sections)
    sw $zero, %lo(ready_sections)($at)
    sll $v0, $a0, 16
.L800A4E74:
    sra $v0, $v0, 13
    addu $v1, $v0, $a1
    lui $at, %hi(wanted_section_records)
    addiu $at, $at, %lo(wanted_section_records)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x13
    bne $v0, $zero, .L800A4E74
     sll $v0, $a0, 16
    sll $v0, $v1, 3
    lui $at, %hi(wanted_section_records)
    addiu $at, $at, %lo(wanted_section_records)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    lui $v0, %hi(wanted_section_records)
    addiu $v0, $v0, %lo(wanted_section_records)
    lui $at, %hi(free_wanted_sections)
    sw $v0, %lo(free_wanted_sections)($at)
    addiu $v0, $zero, -0x1
    lui $at, %hi(wanted_sections)
    sw $zero, %lo(wanted_sections)($at)
    lui $at, %hi(section_read_ticks)
    sw $zero, %lo(section_read_ticks)($at)
    lui $at, %hi(section_wait_frames)
    sw $zero, %lo(section_wait_frames)($at)
    lui $at, %hi(section_file_number)
    sw $zero, %lo(section_file_number)($at)
    lui $at, %hi(section_being_read)
    sw $v0, %lo(section_being_read)($at)
    lui $at, %hi(world_story_step)
    sw $zero, %lo(world_story_step)($at)
    jr $ra
     nop

# @routine world 800A4F08 GetWorldBlockNumber
# WHAT IT DOES: Gives the number of the section at a column and row.
# HOW: The map is 9 by 7 sections and has no edge, so a place outside comes in again on the other side.
# Entry: the column and the row. Exit: the number.
.section .text.GetWorldBlockNumber, "ax", @progbits
.globl GetWorldBlockNumber
GetWorldBlockNumber:
    addu $a2, $a0, $zero
    sll $v0, $a0, 16
    bgez $v0, .L800A4F1C
     addu $v1, $a1, $zero
    addiu $a2, $a0, 0x9
.L800A4F1C:
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L800A4F34
     sll $v0, $a1, 16
    addiu $a2, $a2, -0x9
.L800A4F34:
    bgez $v0, .L800A4F44
     sll $v0, $v1, 16
    addiu $v1, $a1, 0x7
    sll $v0, $v1, 16
.L800A4F44:
    sra $v0, $v0, 16
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L800A4F58
     nop
    addiu $v1, $v1, -0x7
.L800A4F58:
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    addu $v0, $a2, $v0
    sll $v0, $v0, 16
    jr $ra
     sra $v0, $v0, 16

# @routine world 800A4F78 RequestWorldBlocksAround
# WHAT IT DOES: Asks for the sections round a place that are not in memory.
# HOW: Makes a list of the sections within half a section of the place. Those that are ready are taken off it and
#      come to the front of the ready ones, so that they are kept longest. Those already being read are taken
#      off too. What is left gets a place in memory.
# Entry: the place, in front of the player. Exit: nothing.
.section .text.RequestWorldBlocksAround, "ax", @progbits
.globl RequestWorldBlocksAround
RequestWorldBlocksAround:
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $a1, 0x0($a0)
    nop
    addiu $v0, $a1, -0x4000
    bgez $v0, .L800A4FB8
     nop
    addiu $v0, $a1, 0x3FFF
.L800A4FB8:
    lw $a0, 0x8($a0)
    nop
    addiu $v1, $a0, -0x4000
    bgez $v1, .L800A4FD0
     sra $s7, $v0, 15
    addiu $v1, $a0, 0x3FFF
.L800A4FD0:
    addiu $v0, $a1, 0x4000
    bgez $v0, .L800A4FE0
     sra $v1, $v1, 15
    addiu $v0, $v0, 0x7FFF
.L800A4FE0:
    addiu $a0, $a0, 0x4000
    bgez $a0, .L800A4FF0
     sra $s5, $v0, 15
    addiu $a0, $a0, 0x7FFF
.L800A4FF0:
    addu $s2, $v1, $zero
    sra $s6, $a0, 15
    slt $v0, $s6, $s2
    bne $v0, $zero, .L800A5078
     addu $s3, $zero, $zero
    slt $v0, $s5, $s7
.L800A5008:
    bne $v0, $zero, .L800A5068
     addu $s1, $s7, $zero
    sll $s4, $s2, 16
.L800A5014:
    lui $s0, %hi(free_wanted_sections)
    lw $s0, %lo(free_wanted_sections)($s0)
    nop
    bne $s0, $zero, .L800A5030
     nop
    jal ReportWorldError
     ori $a0, $zero, 0xA
.L800A5030:
    lw $v0, 0x0($s0)
    sw $s3, 0x0($s0)
    addu $s3, $s0, $zero
    sll $a0, $s1, 16
    sra $a0, $a0, 16
    addiu $s1, $s1, 0x1
    lui $at, %hi(free_wanted_sections)
    sw $v0, %lo(free_wanted_sections)($at)
    jal GetWorldBlockNumber
     sra $a1, $s4, 16
    sh $v0, 0x4($s3)
    slt $v0, $s5, $s1
    beq $v0, $zero, .L800A5014
     nop
.L800A5068:
    addiu $s2, $s2, 0x1
    slt $v0, $s6, $s2
    beq $v0, $zero, .L800A5008
     slt $v0, $s5, $s7
.L800A5078:
    lui $a0, %hi(ready_sections)
    lw $a0, %lo(ready_sections)($a0)
    nop
    beq $a0, $zero, .L800A5134
     addu $a2, $zero, $zero
    addu $s0, $s3, $zero
.L800A5090:
    beq $s0, $zero, .L800A5120
     addu $v1, $zero, $zero
    lh $a1, 0x4($a0)
.L800A509C:
    lh $v0, 0x4($s0)
    nop
    beq $v0, $a1, .L800A50C0
     nop
    addu $v1, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800A509C
     nop
.L800A50C0:
    beq $s0, $zero, .L800A5120
     nop
    beq $v1, $zero, .L800A50DC
     nop
    lw $v0, 0x0($s0)
    j .L800A50E0
     sw $v0, 0x0($v1)
.L800A50DC:
    lw $s3, 0x0($s0)
.L800A50E0:
    lui $v0, %hi(free_wanted_sections)
    lw $v0, %lo(free_wanted_sections)($v0)
    lui $at, %hi(free_wanted_sections)
    sw $s0, %lo(free_wanted_sections)($at)
    beq $a2, $zero, .L800A5120
     sw $v0, 0x0($s0)
    lw $v0, 0x0($a0)
    lui $v1, %hi(ready_sections)
    lw $v1, %lo(ready_sections)($v1)
    lui $at, %hi(ready_sections)
    sw $a0, %lo(ready_sections)($at)
    sw $v0, 0x0($a2)
    sw $v1, 0x0($a0)
    lw $a0, 0x0($a2)
    j .L800A5128
     nop
.L800A5120:
    addu $a2, $a0, $zero
    lw $a0, 0x0($a0)
.L800A5128:
    nop
    bne $a0, $zero, .L800A5090
     addu $s0, $s3, $zero
.L800A5134:
    lui $a0, %hi(unread_sections)
    lw $a0, %lo(unread_sections)($a0)
    nop
    beq $a0, $zero, .L800A51BC
     addu $s0, $s3, $zero
.L800A5148:
    beq $s0, $zero, .L800A51AC
     addu $v1, $zero, $zero
    lh $a1, 0x4($a0)
.L800A5154:
    lh $v0, 0x4($s0)
    nop
    beq $v0, $a1, .L800A5178
     nop
    addu $v1, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800A5154
     nop
.L800A5178:
    beq $s0, $zero, .L800A51AC
     nop
    beq $v1, $zero, .L800A5194
     nop
    lw $v0, 0x0($s0)
    j .L800A5198
     sw $v0, 0x0($v1)
.L800A5194:
    lw $s3, 0x0($s0)
.L800A5198:
    lui $v0, %hi(free_wanted_sections)
    lw $v0, %lo(free_wanted_sections)($v0)
    lui $at, %hi(free_wanted_sections)
    sw $s0, %lo(free_wanted_sections)($at)
    sw $v0, 0x0($s0)
.L800A51AC:
    lw $a0, 0x0($a0)
    nop
    bne $a0, $zero, .L800A5148
     addu $s0, $s3, $zero
.L800A51BC:
    beq $s0, $zero, .L800A51D8
     nop
.L800A51C4:
    jal QueueWorldBlockRequest
     addu $a0, $s0, $zero
    addu $s0, $v0, $zero
    bne $s0, $zero, .L800A51C4
     nop
.L800A51D8:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine world 800A5208 QueueWorldBlockRequest
# WHAT IT DOES: Gives a wanted section its place in memory.
# HOW: With a place it goes into the list of those to be read. Without one its record is free again.
# Entry: the wanted section. Exit: the one that followed it.
.section .text.QueueWorldBlockRequest, "ax", @progbits
.globl QueueWorldBlockRequest
QueueWorldBlockRequest:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal TakeWorldBlockSlot
     addu $s0, $a0, $zero
    addu $v1, $v0, $zero
    beq $v1, $zero, .L800A5274
     nop
    lui $v0, %hi(world_section_places)
    addiu $v0, $v0, %lo(world_section_places)
    subu $v0, $v1, $v0
    sra $v0, $v0, 3
    sh $v0, 0x6($s0)
    sll $v0, $v0, 16
    lhu $v1, 0x4($s0)
    sra $v0, $v0, 13
    lui $at, %hi(D_800E56EC)
    addiu $at, $at, %lo(D_800E56EC)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lw $v1, 0x0($s0)
    lui $v0, %hi(wanted_sections)
    lw $v0, %lo(wanted_sections)($v0)
    lui $at, %hi(wanted_sections)
    sw $s0, %lo(wanted_sections)($at)
    j .L800A528C
     sw $v0, 0x0($s0)
.L800A5274:
    lw $v1, 0x0($s0)
    lui $v0, %hi(free_wanted_sections)
    lw $v0, %lo(free_wanted_sections)($v0)
    lui $at, %hi(free_wanted_sections)
    sw $s0, %lo(free_wanted_sections)($at)
    sw $v0, 0x0($s0)
.L800A528C:
    addu $v0, $v1, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A52A4 TakeWorldBlockSlot
# WHAT IT DOES: Finds a place in memory for a section.
# HOW: Takes a free one, else the last of the ready ones, which was not needed for the longest time. The only
#      ready one is never taken. The place goes into the list of those being read.
# Entry: nothing. Exit: the place, or NULL.
.section .text.TakeWorldBlockSlot, "ax", @progbits
.globl TakeWorldBlockSlot
TakeWorldBlockSlot:
    lui $v0, %hi(free_sections)
    lw $v0, %lo(free_sections)($v0)
    nop
    beq $v0, $zero, .L800A52D0
     addu $v1, $v0, $zero
    lw $v0, 0x0($v1)
    nop
    lui $at, %hi(free_sections)
    sw $v0, %lo(free_sections)($at)
    j .L800A5324
     nop
.L800A52D0:
    lui $v1, %hi(ready_sections)
    lw $v1, %lo(ready_sections)($v1)
    nop
    beq $v1, $zero, .L800A5340
     nop
    lw $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800A5310
     addu $a0, $zero, $zero
.L800A52F4:
    addu $a0, $v1, $zero
    lw $v1, 0x0($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800A52F4
     nop
.L800A5310:
    beq $a0, $zero, .L800A5320
     nop
    j .L800A5324
     sw $zero, 0x0($a0)
.L800A5320:
    addu $v1, $zero, $zero
.L800A5324:
    beq $v1, $zero, .L800A5340
     nop
    lui $v0, %hi(unread_sections)
    lw $v0, %lo(unread_sections)($v0)
    lui $at, %hi(unread_sections)
    sw $v1, %lo(unread_sections)($at)
    sw $v0, 0x0($v1)
.L800A5340:
    jr $ra
     addu $v0, $v1, $zero

# @routine world 800A5348 TakeWorldBlockRequest
# WHAT IT DOES: Starts the reading of a wanted section.
# HOW: Takes its record out of the list, starts the read and frees the record.
# Entry: the record, and the one before it or NULL. Exit: nothing.
.section .text.TakeWorldBlockRequest, "ax", @progbits
.globl TakeWorldBlockRequest
TakeWorldBlockRequest:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $a1, $zero, .L800A5368
     sw $ra, 0x14($sp)
    lw $v0, 0x0($s0)
    j .L800A5378
     sw $v0, 0x0($a1)
.L800A5368:
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(wanted_sections)
    sw $v0, %lo(wanted_sections)($at)
.L800A5378:
    jal ReadWorldBlock
     addu $a0, $s0, $zero
    lui $v0, %hi(free_wanted_sections)
    lw $v0, %lo(free_wanted_sections)($v0)
    lui $at, %hi(free_wanted_sections)
    sw $s0, %lo(free_wanted_sections)($at)
    sw $v0, 0x0($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A53A8 ReadNearestWorldBlock
# WHAT IT DOES: Chooses the next section to read.
# HOW: When nothing is being read and the disc is free, the wanted section nearest to a place is taken. The map
#      has no edge, so the shorter way round counts. The number is split by 4 and not by 9, and the column
#      and row it is compared with are those of a mesh, so the choice is not really the nearest.
# Entry: the column and row of the mesh in front of the player. Exit: nothing.
.section .text.ReadNearestWorldBlock, "ax", @progbits
.globl ReadNearestWorldBlock
ReadNearestWorldBlock:
    lui $v0, %hi(section_read_ticks)
    lw $v0, %lo(section_read_ticks)($v0)
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x20($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L800A54D0
     sw $s0, 0x10($sp)
    lui $v0, %hi(wanted_sections)
    lw $v0, %lo(wanted_sections)($v0)
    nop
    beq $v0, $zero, .L800A54D0
     nop
    jal ClaimWorldLoader
     addu $a0, $zero, $zero
    beq $v0, $zero, .L800A54D0
     addu $s1, $zero, $zero
    addu $s0, $zero, $zero
    ori $t2, $zero, 0x7FFF
    lui $a2, %hi(wanted_sections)
    lw $a2, %lo(wanted_sections)($a2)
    nop
    beq $a2, $zero, .L800A54B4
     addu $t1, $zero, $zero
    sll $v0, $s2, 16
    sra $t0, $v0, 16
    ori $t3, $zero, 0x24
    sll $v0, $s3, 16
    sra $a3, $v0, 16
.L800A5428:
    lh $v1, 0x4($a2)
    nop
    bgez $v1, .L800A543C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800A543C:
    sra $a1, $v0, 2
    sll $v0, $a1, 2
    subu $v0, $v1, $v0
    subu $a0, $v0, $t0
    bgtz $a0, .L800A5458
     nop
    subu $a0, $t0, $v0
.L800A5458:
    slti $v0, $a0, 0x13
    bne $v0, $zero, .L800A5468
     subu $v1, $a1, $a3
    subu $a0, $t3, $a0
.L800A5468:
    bgtz $v1, .L800A5478
     slti $v0, $v1, 0xF
    subu $v1, $a3, $a1
    slti $v0, $v1, 0xF
.L800A5478:
    bne $v0, $zero, .L800A5484
     ori $v0, $zero, 0x1C
    subu $v1, $v0, $v1
.L800A5484:
    addu $v1, $a0, $v1
    slt $v0, $v1, $t2
    beq $v0, $zero, .L800A54A0
     nop
    addu $t2, $v1, $zero
    addu $s0, $a2, $zero
    addu $s1, $t1, $zero
.L800A54A0:
    addu $t1, $a2, $zero
    lw $a2, 0x0($a2)
    nop
    bne $a2, $zero, .L800A5428
     nop
.L800A54B4:
    bne $s0, $zero, .L800A54C8
     addu $a0, $s0, $zero
    jal ReportWorldError
     ori $a0, $zero, 0x22
    addu $a0, $s0, $zero
.L800A54C8:
    jal TakeWorldBlockRequest
     addu $a1, $s1, $zero
.L800A54D0:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800A54F0 ReadWorldBlock
# WHAT IT DOES: Reads a section of the map from the disc.
# HOW: On the overworld six sections have other versions behind the 63 of the map, by how far the story is. The
#      file under water has only 3 by 4 sections and the snowfield's 2 by 2, so column and row are brought
#      down to those. The read ends in MarkWorldBlockRead.
# Entry: the wanted section with its place. Exit: section_being_read names the place while the read lasts.
.section .text.ReadWorldBlock, "ax", @progbits
.globl ReadWorldBlock
ReadWorldBlock:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal GetWorldMapKind
     addu $s0, $a0, $zero
    addu $a2, $v0, $zero
    bne $a2, $zero, .L800A55B8
     nop
    lui $a0, %hi(world_story_step)
    lw $a0, %lo(world_story_step)($a0)
    nop
    blez $a0, .L800A5534
     ori $v0, $zero, 0x32
    lh $v1, 0x4($s0)
    nop
    beq $v1, $v0, .L800A55BC
     ori $v0, $zero, 0x3F
.L800A5534:
    slti $v0, $a0, 0x2
    bne $v0, $zero, .L800A5558
     slti $v0, $a0, 0x3
    lh $v1, 0x4($s0)
    ori $v0, $zero, 0x29
    beq $v1, $v0, .L800A55B0
     ori $v0, $zero, 0x2A
    beq $v1, $v0, .L800A55A8
     slti $v0, $a0, 0x3
.L800A5558:
    bne $v0, $zero, .L800A5570
     slti $v0, $a0, 0x4
    lh $v1, 0x4($s0)
    ori $v0, $zero, 0x3C
    beq $v1, $v0, .L800A55A0
     slti $v0, $a0, 0x4
.L800A5570:
    bne $v0, $zero, .L800A55B8
     ori $v0, $zero, 0x2F
    lh $v1, 0x4($s0)
    nop
    beq $v1, $v0, .L800A5598
     ori $v0, $zero, 0x30
    bne $v1, $v0, .L800A55B8
     ori $v0, $zero, 0x44
    j .L800A55BC
     nop
.L800A5598:
    j .L800A55BC
     ori $v0, $zero, 0x43
.L800A55A0:
    j .L800A55BC
     ori $v0, $zero, 0x42
.L800A55A8:
    j .L800A55BC
     ori $v0, $zero, 0x41
.L800A55B0:
    j .L800A55BC
     ori $v0, $zero, 0x40
.L800A55B8:
    lh $v0, 0x4($s0)
.L800A55BC:
    nop
    lui $at, %hi(section_file_number)
    sw $v0, %lo(section_file_number)($at)
    lui $a1, %hi(section_file_number)
    lw $a1, %lo(section_file_number)($a1)
    ori $v0, $zero, 0x2
    bne $a2, $v0, .L800A5678
     ori $v0, $zero, 0x3
    lui $v0, 0x38E3
    ori $v0, $v0, 0x8E39
    mult $a1, $v0
    sra $v1, $a1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    addiu $a1, $v1, -0x2
    bgez $a1, .L800A560C
     slti $v0, $a1, 0x4
    j .L800A5618
     addiu $a1, $v1, 0x2
.L800A560C:
    bne $v0, $zero, .L800A561C
     lui $v0, 0x38E3
    addiu $a1, $v1, -0x6
.L800A5618:
    lui $v0, 0x38E3
.L800A561C:
    lui $a0, %hi(section_file_number)
    lw $a0, %lo(section_file_number)($a0)
    ori $v0, $v0, 0x8E39
    mult $a0, $v0
    sra $v0, $a0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    addiu $v1, $a0, -0x3
    bgez $v1, .L800A565C
     nop
    j .L800A566C
     addu $v1, $a0, $zero
.L800A565C:
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800A566C
     nop
    addiu $v1, $a0, -0x6
.L800A566C:
    sll $v0, $a1, 1
    j .L800A5728
     addu $v0, $v0, $a1
.L800A5678:
    bne $a2, $v0, .L800A5730
     sll $v1, $a2, 3
    lui $v0, 0x38E3
    ori $v0, $v0, 0x8E39
    mult $a1, $v0
    sra $v1, $a1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $a1, $v0, $v1
    slti $v0, $a1, 0x3
    bne $v0, $zero, .L800A56AC
     nop
    addiu $a1, $a1, -0x7
.L800A56AC:
    bgez $a1, .L800A56BC
     slti $v0, $a1, 0x2
    j .L800A56C8
     addiu $a1, $a1, 0x2
.L800A56BC:
    bne $v0, $zero, .L800A56CC
     lui $v0, 0x38E3
    addiu $a1, $a1, -0x2
.L800A56C8:
    lui $v0, 0x38E3
.L800A56CC:
    lui $a0, %hi(section_file_number)
    lw $a0, %lo(section_file_number)($a0)
    ori $v0, $v0, 0x8E39
    mult $a0, $v0
    sra $v1, $a0, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v1, $v0, $v1
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    subu $v1, $a0, $v0
    slti $v0, $v1, 0x4
    bne $v0, $zero, .L800A5708
     nop
    addiu $v1, $v1, -0x9
.L800A5708:
    bgez $v1, .L800A5718
     slti $v0, $v1, 0x2
    j .L800A5724
     addiu $v1, $v1, 0x2
.L800A5718:
    bne $v0, $zero, .L800A5728
     sll $v0, $a1, 1
    addiu $v1, $v1, -0x2
.L800A5724:
    sll $v0, $a1, 1
.L800A5728:
    addu $a1, $v0, $v1
    sll $v1, $a2, 3
.L800A5730:
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    lh $v0, 0x6($s0)
    ori $a1, $zero, 0xB800
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 3
    subu $a2, $a2, $v0
    lui $at, %hi(world_section_files)
    addiu $at, $at, %lo(world_section_files)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    lui $a3, %hi(MarkWorldBlockRead)
    addiu $a3, $a3, %lo(MarkWorldBlockRead)
    addu $a0, $a0, $v0
    lui $v0, %hi(worldBlockBuffer)
    lw $v0, %lo(worldBlockBuffer)($v0)
    sll $a2, $a2, 11
    jal DiscRead
     addu $a2, $a2, $v0
    jal DiscStep
     nop
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    lh $a0, 0x6($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    lui $at, %hi(section_read_ticks)
    sw $v0, %lo(section_read_ticks)($at)
    lui $at, %hi(section_being_read)
    sw $a0, %lo(section_being_read)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A57C8 FinishReadWorldBlock
# WHAT IT DOES: Looks after the read of a section, once a frame.
# HOW: While the read lasts the disc's routine gets its turn. When it is done the section goes to the ready ones,
#      and the meshes that wait for it are asked for. Then the count of ticks runs down to 0, which lets
#      the next read start.
# Entry: nothing. Exit: nothing.
.section .text.FinishReadWorldBlock, "ax", @progbits
.globl FinishReadWorldBlock
FinishReadWorldBlock:
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    lui $a0, %hi(section_read_ticks)
    lw $a0, %lo(section_read_ticks)($a0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    slt $a0, $a0, $v1
    bne $a0, $zero, .L800A5800
     sw $s0, 0x10($sp)
    jal DiscStep
     nop
.L800A5800:
    lui $v0, %hi(worldFrameStep)
    lw $v0, %lo(worldFrameStep)($v0)
    lui $a0, %hi(section_read_ticks)
    lw $a0, %lo(section_read_ticks)($a0)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    slt $a0, $a0, $v1
    beq $a0, $zero, .L800A58D4
     nop
    lui $v1, %hi(section_being_read)
    lw $v1, %lo(section_being_read)($v1)
    nop
    bltz $v1, .L800A58D4
     nop
    lui $s0, %hi(unread_sections)
    lw $s0, %lo(unread_sections)($s0)
    nop
    beq $s0, $zero, .L800A5880
     addu $s1, $zero, $zero
    sll $v1, $v1, 3
    lui $v0, %hi(world_section_places)
    addiu $v0, $v0, %lo(world_section_places)
    addu $v1, $v1, $v0
.L800A585C:
    beq $s0, $v1, .L800A5878
     nop
    addu $s1, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800A585C
     nop
.L800A5878:
    bne $s0, $zero, .L800A5888
     nop
.L800A5880:
    jal ReportWorldError
     ori $a0, $zero, 0xB
.L800A5888:
    beq $s1, $zero, .L800A589C
     nop
    lw $v0, 0x0($s0)
    j .L800A58AC
     sw $v0, 0x0($s1)
.L800A589C:
    lw $v0, 0x0($s0)
    nop
    lui $at, %hi(unread_sections)
    sw $v0, %lo(unread_sections)($at)
.L800A58AC:
    lui $v0, %hi(ready_sections)
    lw $v0, %lo(ready_sections)($v0)
    addu $a0, $s0, $zero
    lui $at, %hi(ready_sections)
    sw $a0, %lo(ready_sections)($at)
    jal QueueWorldBlockMeshes
     sw $v0, 0x0($a0)
    addiu $v0, $zero, -0x1
    lui $at, %hi(section_being_read)
    sw $v0, %lo(section_being_read)($at)
.L800A58D4:
    lui $a0, %hi(section_read_ticks)
    lw $a0, %lo(section_read_ticks)($a0)
    nop
    beq $a0, $zero, .L800A5900
     addu $v0, $zero, $zero
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    slt $v0, $a0, $v0
.L800A5900:
    subu $v0, $a0, $v0
    lui $at, %hi(section_read_ticks)
    sw $v0, %lo(section_read_ticks)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A5924 MarkWorldBlockRead
# WHAT IT DOES: Marks the read of a section as done. The disc's routine calls it.
# HOW: Takes one from the count of ticks, which is the sign of the end, and gives the disc back.
# Entry: nothing. Exit: nothing.
.section .text.MarkWorldBlockRead, "ax", @progbits
.globl MarkWorldBlockRead
MarkWorldBlockRead:
    lui $v0, %hi(section_being_read)
    lw $v0, %lo(section_being_read)($v0)
    addiu $sp, $sp, -0x18
    bltz $v0, .L800A5960
     sw $ra, 0x10($sp)
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    addiu $v0, $v0, -0x1
    lui $at, %hi(section_read_ticks)
    sw $v0, %lo(section_read_ticks)($at)
    jal ReleaseWorldLoader
     addu $a0, $zero, $zero
.L800A5960:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A5970 CountPendingWorldBlocks
# WHAT IT DOES: Counts the sections that have a place and are not read yet.
# HOW: Goes through the list.
# Entry: nothing. Exit: how many.
.section .text.CountPendingWorldBlocks, "ax", @progbits
.globl CountPendingWorldBlocks
CountPendingWorldBlocks:
    lui $v1, %hi(unread_sections)
    lw $v1, %lo(unread_sections)($v1)
    nop
    beq $v1, $zero, .L800A5994
     addu $v0, $zero, $zero
.L800A5984:
    lw $v1, 0x0($v1)
    nop
    bne $v1, $zero, .L800A5984
     addiu $v0, $v0, 0x1
.L800A5994:
    sll $v0, $v0, 16
    jr $ra
     sra $v0, $v0, 16
