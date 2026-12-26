# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A9C84 FieldModelsLoad
# WHAT IT DOES: Reads and builds all the models of the field.
# HOW: Makes the set from the field's list, reads the field's model file to 801B0000, the files of the main
#      characters behind the set and the shared pictures to 80128000, then puts all together. Only the first
#      model is left on, and every model's eyes are set open.
# Entry: the globals of the field that is loaded. Exit: free_memory, where the free memory begins.
.section .text.FieldModelsLoad, "ax", @progbits
.globl FieldModelsLoad
FieldModelsLoad:
    addiu $sp, $sp, -0x28
    lui $v0, 0x8012
    lui $a0, %hi(model_list)
    lw $a0, %lo(model_list)($a0)
    lui $a1, %hi(model_set)
    lw $a1, %lo(model_set)($a1)
    ori $v0, $v0, 0x8000
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lui $at, %hi(model_pictures)
    sw $v0, %lo(model_pictures)($at)
    jal ModelSetMake
     nop
    lui $a2, 0x801B
    lui $a0, %hi(field_number)
    lh $a0, %lo(field_number)($a0)
    lui $a1, %hi(field_files)
    addiu $a1, $a1, %lo(field_files)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $a0, $v1, $a1
    addu $a1, $a1, $v1
    lw $a0, 0x0($a0)
    lw $a1, 0x4($a1)
    lui $at, %hi(free_memory)
    sw $v0, %lo(free_memory)($at)
    lui $at, %hi(model_file_place)
    sw $v0, %lo(model_file_place)($at)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800A9D08:
    jal DiscStep
     nop
    bne $v0, $zero, .L800A9D08
     nop
    lui $a0, %hi(model_list)
    lw $a0, %lo(model_list)($a0)
    lui $a1, %hi(model_set)
    lw $a1, %lo(model_set)($a1)
    lui $a2, %hi(free_memory)
    lw $a2, %lo(free_memory)($a2)
    lui $v0, %hi(character_files)
    addiu $v0, $v0, %lo(character_files)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $v0, %hi(model_pictures_file)
    addiu $v0, $v0, %lo(model_pictures_file)
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal CharacterFilesLoad
     ori $a3, $zero, 0x1
    lui $a2, %hi(D_800A00DC)
    addiu $a2, $a2, %lo(D_800A00DC)
    lui $a0, %hi(model_list)
    lw $a0, %lo(model_list)($a0)
    lui $a1, %hi(model_set)
    lw $a1, %lo(model_set)($a1)
    lui $at, %hi(free_memory)
    sw $v0, %lo(free_memory)($at)
    jal ModelFileInstall
     lui $a3, 0x801B
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    lui $at, %hi(free_memory)
    sw $v0, %lo(free_memory)($at)
    lbu $v0, 0x0($v1)
    ori $s0, $zero, 0x1
    sltu $v0, $s0, $v0
    beq $v0, $zero, .L800A9DD8
     nop
    ori $a0, $zero, 0x24
.L800A9DA8:
    lw $v0, 0x4($v1)
    nop
    addu $v0, $a0, $v0
    sb $zero, 0x0($v0)
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    addiu $s0, $s0, 0x1
    lbu $v0, 0x0($v1)
    nop
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A9DA8
     addiu $a0, $a0, 0x24
.L800A9DD8:
    lui $v0, %hi(model_set)
    lw $v0, %lo(model_set)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800A9E54
     addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
    addu $s1, $zero, $zero
.L800A9DFC:
    lui $v0, %hi(model_set)
    lw $v0, %lo(model_set)($v0)
    lui $at, %hi(D_1F800001)
    sb $s2, %lo(D_1F800001)($at)
    lui $at, %hi(D_1F800002)
    sb $zero, %lo(D_1F800002)($at)
    lui $at, %hi(D_1F800003)
    sb $s0, %lo(D_1F800003)($at)
    lw $a0, 0x4($v0)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800000)
    sb $s2, %lo(D_1F800000)($at)
    jal ModelFaceSet
     addu $a0, $s1, $a0
    lui $v0, %hi(model_set)
    lw $v0, %lo(model_set)($v0)
    addiu $s0, $s0, 0x1
    lbu $v0, 0x0($v0)
    nop
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800A9DFC
     addiu $s1, $s1, 0x24
.L800A9E54:
    jal ModelEffectsClear
     nop
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800AB6B0 ModelFileInstall
# WHAT IT DOES: Puts the field's own parts on its models and makes everything they need to be drawn.
# HOW: Reads the file first when a name is given, else moves the one in memory behind the models. Sends its
#      pictures to video memory, copies its bones, parts and animations into each model with their addresses made
#      whole, then for every model builds the packets, loads its palette, and sets eyes, lights and colours in both
#      buffers. The looks are moved to the file's front, over what is used up.
# Entry: the field's model list, the set, a file name or "", where the file is or goes; the first word of fast RAM
#        names the file on the disc. Exit: the looks, from where the memory is still used; water_rings the same.
.section .text.ModelFileInstall, "ax", @progbits
.globl ModelFileInstall
ModelFileInstall:
    addiu $sp, $sp, -0xA8
    sw $s5, 0x94($sp)
    addu $s5, $a1, $zero
    sw $s1, 0x84($sp)
    addiu $a0, $a0, 0x4
    sw $s2, 0x88($sp)
    lui $s2, %hi(D_1F800006)
    sw $ra, 0xA4($sp)
    sw $fp, 0xA0($sp)
    sw $s7, 0x9C($sp)
    sw $s6, 0x98($sp)
    sw $s4, 0x90($sp)
    sw $s3, 0x8C($sp)
    sw $s0, 0x80($sp)
    sw $a0, 0x38($sp)
    lbu $v0, 0x0($a2)
    lw $v1, %lo(D_1F800000)($s2)
    beq $v0, $zero, .L800AB728
     addu $s1, $a3, $zero
    addu $a2, $s1, $zero
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v1)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800AB710:
    jal DiscStep
     nop
    beq $v0, $zero, .L800AB7D8
     nop
    j .L800AB710
     nop
.L800AB728:
    addu $t0, $s1, $zero
    lw $v0, 0x0($s1)
    lui $a3, %hi(model_file_place)
    lw $a3, %lo(model_file_place)($a3)
    srl $v1, $v0, 2
    andi $v0, $v0, 0x3
    sltu $v0, $zero, $v0
    addu $v1, $v1, $v0
    bgez $v1, .L800AB754
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L800AB754:
    sra $t1, $v0, 2
    blez $t1, .L800AB7A4
     addu $a0, $zero, $zero
    addiu $a2, $s1, 0xC
    addiu $a1, $a3, 0xC
.L800AB768:
    lw $v0, 0x0($t0)
    addiu $t0, $t0, 0x10
    sw $v0, 0x0($a3)
    lw $v0, -0x8($a2)
    addiu $a0, $a0, 0x1
    sw $v0, -0x8($a1)
    lw $v0, -0x4($a2)
    addiu $a3, $a3, 0x10
    sw $v0, -0x4($a1)
    lw $v0, 0x0($a2)
    addiu $a2, $a2, 0x10
    sw $v0, 0x0($a1)
    slt $v0, $a0, $t1
    bne $v0, $zero, .L800AB768
     addiu $a1, $a1, 0x10
.L800AB7A4:
    sll $a0, $t1, 2
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800AB7D0
     nop
.L800AB7B4:
    lw $v0, 0x0($t0)
    addiu $t0, $t0, 0x4
    addiu $a0, $a0, 0x1
    sw $v0, 0x0($a3)
    slt $v0, $a0, $v1
    bne $v0, $zero, .L800AB7B4
     addiu $a3, $a3, 0x4
.L800AB7D0:
    lui $s1, %hi(model_file_place)
    lw $s1, %lo(model_file_place)($s1)
.L800AB7D8:
    nop
    lw $v0, 0x4($s1)
    nop
    addu $s3, $s1, $v0
    lw $v0, 0x8($s3)
    nop
    addu $s0, $s3, $v0
    lw $v0, 0x4($s0)
    addiu $v1, $zero, -0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AB820
     addu $s4, $zero, $zero
    lbu $a0, 0x5($s0)
    lhu $v0, 0x6($s0)
    sll $a0, $a0, 16
    or $a0, $a0, $v0
    jal ModelPicturesReplace
     addu $a0, $s0, $a0
.L800AB820:
    jal ModelTexturesSend
     addu $a0, $s0, $zero
    jal DrawSync
     addu $a0, $zero, $zero
    lui $v0, 0x8000
    lw $s6, 0x4($s3)
    nop
    beq $s6, $zero, .L800ABA98
     subu $a2, $s1, $v0
    ori $t6, $zero, 0x10
    lw $t5, 0x38($sp)
.L800AB84C:
    nop
    lbu $v0, 0x5($t5)
    nop
    beq $v0, $zero, .L800ABA84
     nop
    addu $a1, $zero, $zero
    addu $t0, $s3, $t6
    lbu $v1, 0x4($t5)
    lhu $a0, 0x2($t0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x4($s5)
    sll $v0, $v0, 2
    addu $t4, $v0, $v1
    sh $a0, 0x16($t4)
    lw $v0, 0x4($t0)
    lbu $t3, 0x17($t0)
    lw $a0, 0x1C($t4)
    beq $t3, $zero, .L800AB8C8
     addu $t2, $t0, $v0
.L800AB89C:
    lb $v0, 0x12($t0)
    lw $v1, 0x0($t2)
    addu $v0, $v0, $a1
    addiu $a1, $a1, 0x1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sw $v1, 0x0($v0)
    sltu $v0, $a1, $t3
    bne $v0, $zero, .L800AB89C
     addiu $t2, $t2, 0x4
    addu $a1, $zero, $zero
.L800AB8C8:
    lhu $v1, 0x18($t4)
    lw $v0, 0x1C($t4)
    lbu $t3, 0x23($t0)
    nop
    beq $t3, $zero, .L800AB9D4
     addu $t1, $v1, $v0
    addiu $a0, $t2, 0x18
.L800AB8E4:
    lb $v0, 0x1E($t0)
    lw $v1, 0x0($t2)
    addiu $t2, $t2, 0x20
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    sw $v1, 0x0($v0)
    lb $v0, 0x1E($t0)
    lw $v1, -0x14($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    sw $v1, 0x4($v0)
    lb $v0, 0x1E($t0)
    lw $v1, -0x10($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    sw $v1, 0x8($v0)
    lb $v0, 0x1E($t0)
    lw $v1, -0xC($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    sw $v1, 0xC($v0)
    lb $v0, 0x1E($t0)
    lw $v1, -0x8($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    sw $v1, 0x10($v0)
    lb $v0, 0x1E($t0)
    lw $v1, -0x4($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    sw $v1, 0x14($v0)
    lb $v0, 0x1E($t0)
    lw $v1, 0x0($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    sw $v1, 0x18($v0)
    lb $v0, 0x1E($t0)
    lw $v1, 0x4($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    sw $v1, 0x1C($v0)
    lb $v0, 0x1E($t0)
    lw $v1, 0x0($a0)
    addu $v0, $v0, $a1
    addiu $a1, $a1, 0x1
    sll $v0, $v0, 5
    addu $v0, $v0, $t1
    addu $v1, $a2, $v1
    sw $v1, 0x18($v0)
    sltu $v0, $a1, $t3
    bne $v0, $zero, .L800AB8E4
     addiu $a0, $a0, 0x20
.L800AB9D4:
    addu $a1, $zero, $zero
    lhu $v1, 0x1A($t4)
    lw $v0, 0x1C($t4)
    lbu $t3, 0x2F($t0)
    nop
    beq $t3, $zero, .L800ABA84
     addu $t1, $v1, $v0
    addiu $a0, $t2, 0xC
.L800AB9F4:
    lb $v0, 0x2A($t0)
    lw $v1, 0x0($t2)
    addiu $t2, $t2, 0x10
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sw $v1, 0x0($v0)
    lb $v0, 0x2A($t0)
    lw $v1, -0x8($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sw $v1, 0x4($v0)
    lb $v0, 0x2A($t0)
    lw $v1, -0x4($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sw $v1, 0x8($v0)
    lb $v0, 0x2A($t0)
    lw $v1, 0x0($a0)
    addu $v0, $v0, $a1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    sw $v1, 0xC($v0)
    lb $v0, 0x2A($t0)
    lw $v1, 0x0($a0)
    addu $v0, $v0, $a1
    addiu $a1, $a1, 0x1
    sll $v0, $v0, 4
    addu $v0, $v0, $t1
    addu $v1, $a2, $v1
    sw $v1, 0xC($v0)
    sltu $v0, $a1, $t3
    bne $v0, $zero, .L800AB9F4
     addiu $a0, $a0, 0x10
.L800ABA84:
    addiu $t6, $t6, 0x30
    addiu $s4, $s4, 0x1
    sltu $v0, $s4, $s6
    bne $v0, $zero, .L800AB84C
     addiu $t5, $t5, 0x8
.L800ABA98:
    lw $v0, 0xC($s3)
    addu $s4, $zero, $zero
    addu $v0, $s3, $v0
    sw $v0, 0x40($sp)
    beq $s6, $zero, .L800ABB54
     addiu $v0, $s3, 0x10
    lw $a0, 0x40($sp)
    addu $v1, $v0, $zero
.L800ABAB8:
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0x0($a0)
    lw $v0, 0x4($v1)
    nop
    sw $v0, 0x4($a0)
    lw $v0, 0x8($v1)
    nop
    sw $v0, 0x8($a0)
    lw $v0, 0xC($v1)
    nop
    sw $v0, 0xC($a0)
    lw $v0, 0x10($v1)
    nop
    sw $v0, 0x10($a0)
    lw $v0, 0x14($v1)
    nop
    sw $v0, 0x14($a0)
    lw $v0, 0x18($v1)
    nop
    sw $v0, 0x18($a0)
    lw $v0, 0x1C($v1)
    nop
    sw $v0, 0x1C($a0)
    lw $v0, 0x20($v1)
    nop
    sw $v0, 0x20($a0)
    lw $v0, 0x24($v1)
    nop
    sw $v0, 0x24($a0)
    lw $v0, 0x28($v1)
    addiu $s4, $s4, 0x1
    sw $v0, 0x28($a0)
    lw $v0, 0x2C($v1)
    addiu $v1, $v1, 0x30
    sw $v0, 0x2C($a0)
    sltu $v0, $s4, $s6
    bne $v0, $zero, .L800ABAB8
     addiu $a0, $a0, 0x30
.L800ABB54:
    addu $fp, $s3, $zero
    beq $s6, $zero, .L800ABEB0
     addu $s4, $zero, $zero
    lui $s7, %hi(model_buffer)
    addiu $s7, $s7, %lo(model_buffer)
    lw $s1, 0x40($sp)
.L800ABB6C:
    lw $t7, 0x38($sp)
    sll $v0, $s4, 3
    addu $a2, $v0, $t7
    lbu $v0, 0x5($a2)
    nop
    beq $v0, $zero, .L800ABEA0
     addu $a1, $fp, $zero
    lbu $s0, 0x4($a2)
    lw $a0, 0x4($s5)
    sll $v0, $s0, 3
    addu $v0, $v0, $s0
    sll $s3, $v0, 2
    addu $a0, $s3, $a0
    jal ModelMemoryGive
     addu $a2, $s0, $zero
    lw $v1, 0x4($s5)
    nop
    addu $v1, $s3, $v1
    lbu $v1, 0x15($v1)
    nop
    sltiu $v1, $v1, 0x21
    beq $v1, $zero, .L800ABC34
     addu $fp, $v0, $zero
    addiu $a0, $sp, 0x30
    ori $v0, $zero, 0x140
    sh $v0, 0x30($sp)
    addiu $v0, $s0, 0x1E0
    sh $v0, 0x32($sp)
    ori $v0, $zero, 0x10
    ori $t7, $zero, 0x1
    sh $v0, 0x34($sp)
    sh $t7, 0x36($sp)
    lw $v0, 0x4($s5)
    lui $v1, %hi(model_pictures)
    lw $v1, %lo(model_pictures)($v1)
    addu $v0, $s3, $v0
    lw $a2, 0xC($v1)
    lbu $a1, 0x15($v0)
    addu $v1, $v1, $a2
    sll $a1, $a1, 5
    jal LoadImage
     addu $a1, $v1, $a1
    sb $zero, %lo(D_1F800000)($s2)
    sb $zero, %lo(D_1F800001)($s2)
    sb $zero, %lo(D_1F800002)($s2)
    sb $s0, %lo(D_1F800003)($s2)
    lw $a0, 0x4($s5)
    addu $a1, $s2, $zero
    jal ModelFaceSet
     addu $a0, $s3, $a0
.L800ABC34:
    addiu $a1, $sp, 0x10
    addu $a2, $zero, $zero
    ori $v0, $zero, 0x1000
    addu $a3, $zero, $zero
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    sh $v0, 0x10($sp)
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x24($sp)
    sh $zero, 0x1E($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x1A($sp)
    sh $zero, 0x16($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x12($sp)
    lw $a0, 0x4($s5)
    ori $t7, $zero, 0x1
    lui $at, %hi(D_1F800000)
    sw $t7, %lo(D_1F800000)($at)
    jal ModelPose
     addu $a0, $s3, $a0
    lbu $v0, 0x8($s1)
    nop
    sb $v0, %lo(D_1F800000)($s2)
    lbu $v0, 0x9($s1)
    nop
    sb $v0, %lo(D_1F800001)($s2)
    lbu $v0, 0xA($s1)
    nop
    sb $v0, %lo(D_1F800002)($s2)
    lbu $v0, 0x14($s1)
    nop
    sb $v0, %lo(D_1F800003)($s2)
    lbu $v0, 0x15($s1)
    nop
    sb $v0, %lo(D_1F800004)($s2)
    lbu $v0, 0x16($s1)
    nop
    sb $v0, %lo(D_1F800005)($s2)
    lbu $v0, 0xC($s1)
    nop
    sb $v0, %lo(D_1F80000C)($s2)
    lhu $v0, 0xC($s1)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F80000D)($s2)
    lbu $v0, 0xE($s1)
    nop
    sb $v0, %lo(D_1F80000E)($s2)
    lhu $v0, 0xE($s1)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F80000F)($s2)
    lbu $v0, 0x10($s1)
    nop
    sb $v0, %lo(D_1F800010)($s2)
    lhu $v0, 0x10($s1)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F800011)($s2)
    lbu $v0, 0x20($s1)
    nop
    sb $v0, %lo(D_1F800006)($s2)
    lbu $v0, 0x21($s1)
    nop
    sb $v0, %lo(D_1F800007)($s2)
    lbu $v0, 0x22($s1)
    nop
    sb $v0, %lo(D_1F800008)($s2)
    lbu $v0, 0x18($s1)
    nop
    sb $v0, %lo(D_1F800012)($s2)
    lhu $v0, 0x18($s1)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F800013)($s2)
    lbu $v0, 0x1A($s1)
    nop
    sb $v0, %lo(D_1F800014)($s2)
    lhu $v0, 0x1A($s1)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F800015)($s2)
    lbu $v0, 0x1C($s1)
    nop
    sb $v0, %lo(D_1F800016)($s2)
    lhu $v0, 0x1C($s1)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F800017)($s2)
    lbu $v0, 0x2C($s1)
    nop
    sb $v0, %lo(D_1F800009)($s2)
    lbu $v0, 0x2D($s1)
    nop
    sb $v0, %lo(D_1F80000A)($s2)
    lbu $v0, 0x2E($s1)
    nop
    sb $v0, %lo(D_1F80000B)($s2)
    lbu $v0, 0x24($s1)
    nop
    sb $v0, %lo(D_1F800018)($s2)
    lhu $v0, 0x24($s1)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F800019)($s2)
    lbu $v0, 0x26($s1)
    nop
    sb $v0, %lo(D_1F80001A)($s2)
    lhu $v0, 0x26($s1)
    nop
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F80001B)($s2)
    lbu $v0, 0x28($s1)
    nop
    sb $v0, %lo(D_1F80001C)($s2)
    lhu $v0, 0x28($s1)
    sb $zero, %lo(D_1F80001E)($s2)
    srl $v0, $v0, 8
    sb $v0, %lo(D_1F80001D)($s2)
    lw $a0, 0x4($s5)
    addu $a1, $s2, $zero
    jal ModelLightForGood
     addu $a0, $s3, $a0
    ori $s0, $zero, 0x1
    sb $zero, %lo(D_1F800000)($s2)
    sb $zero, %lo(D_1F800001)($s2)
    sb $zero, %lo(D_1F800002)($s2)
    sb $zero, %lo(D_1F800003)($s2)
    sb $zero, %lo(D_1F800004)($s2)
    sb $zero, %lo(D_1F800005)($s2)
    sb $s0, %lo(D_1F800006)($s2)
    lw $a0, 0x4($s5)
    addu $a1, $s2, $zero
    jal ModelTint
     addu $a0, $s3, $a0
    lbu $v0, 0x0($s7)
    sb $zero, %lo(D_1F800000)($s2)
    sb $zero, %lo(D_1F800001)($s2)
    sb $zero, %lo(D_1F800002)($s2)
    sb $zero, %lo(D_1F800003)($s2)
    sb $zero, %lo(D_1F800004)($s2)
    sb $zero, %lo(D_1F800005)($s2)
    sb $s0, %lo(D_1F800006)($s2)
    xori $v0, $v0, 0x1
    sb $v0, 0x0($s7)
    lw $a0, 0x4($s5)
    addu $a1, $s2, $zero
    jal ModelTint
     addu $a0, $s3, $a0
    lbu $v0, 0x0($s7)
    nop
    xori $v0, $v0, 0x1
    sb $v0, 0x0($s7)
.L800ABEA0:
    addiu $s4, $s4, 0x1
    sltu $v0, $s4, $s6
    bne $v0, $zero, .L800ABB6C
     addiu $s1, $s1, 0x30
.L800ABEB0:
    lw $t7, 0x40($sp)
    lw $v0, 0x40($sp)
    lui $at, %hi(water_rings)
    sw $t7, %lo(water_rings)($at)
    lw $ra, 0xA4($sp)
    lw $fp, 0xA0($sp)
    lw $s7, 0x9C($sp)
    lw $s6, 0x98($sp)
    lw $s5, 0x94($sp)
    lw $s4, 0x90($sp)
    lw $s3, 0x8C($sp)
    lw $s2, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0xA8
    jr $ra
     nop

# @routine field 800ACB0C ModelTexturesSend
# WHAT IT DOES: Sends the pictures of a model file to video memory.
# HOW: Each entry has its place and size, and the place of its data in the file.
# Entry: the file's picture part. Exit: nothing.
.section .text.ModelTexturesSend, "ax", @progbits
.globl ModelTexturesSend
ModelTexturesSend:
    addiu $sp, $sp, -0x38
    sw $s2, 0x28($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s0, 0x20($sp)
    lbu $s3, 0x4($s2)
    nop
    beq $s3, $zero, .L800ACB8C
     addiu $v0, $s2, 0x8
    addu $s0, $v0, $zero
.L800ACB40:
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x10($sp)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x12($sp)
    lhu $v0, 0x0($s0)
    addiu $s1, $s1, 0x1
    sh $v0, 0x14($sp)
    lhu $v0, 0x2($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x16($sp)
    lw $a1, 0x8($s0)
    addiu $s0, $s0, 0xC
    jal LoadImage
     addu $a1, $s2, $a1
    sltu $v0, $s1, $s3
    bne $v0, $zero, .L800ACB40
     nop
.L800ACB8C:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine field 800ACBAC ModelPicturesReplace
# WHAT IT DOES: Puts the extra pictures and palettes of a model file where they belong.
# HOW: Kind 0 is copied to an address, 1 replaces one of the shared eye pictures, 2 one of the shared palettes,
#      3 goes to video memory. Numbers beyond the shared ones are left out.
# Entry: the list, or null. Exit: nothing.
.section .text.ModelPicturesReplace, "ax", @progbits
.globl ModelPicturesReplace
ModelPicturesReplace:
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    beq $s1, $zero, .L800ACDD8
     sw $s0, 0x18($sp)
    lw $s3, 0x0($s1)
    nop
    beq $s3, $zero, .L800ACDD8
     addu $s2, $zero, $zero
    blez $s3, .L800ACDD8
     addiu $a0, $s1, 0x8
    addu $s0, $a0, $zero
.L800ACBE8:
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800ACC34
     nop
    beq $v1, $zero, .L800ACC18
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800ACD04
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800ACDBC
     addiu $a0, $s0, 0xC
    j .L800ACDCC
     addiu $s2, $s2, 0x1
.L800ACC18:
    lw $a0, 0xC($s0)
    lw $a1, 0x4($s0)
    lw $a2, 0x8($s0)
    jal memcpy
     addu $a1, $s1, $a1
    j .L800ACDCC
     addiu $s2, $s2, 0x1
.L800ACC34:
    lui $a0, %hi(model_pictures)
    lw $a0, %lo(model_pictures)($a0)
    lw $v1, 0xC($s0)
    lhu $v0, 0x4($a0)
    nop
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L800ACDC8
     sll $v1, $v1, 9
    lw $v0, 0x8($a0)
    nop
    addu $v0, $a0, $v0
    lw $a0, 0x4($s0)
    addu $a3, $v0, $v1
    addu $a2, $s1, $a0
    or $v0, $a2, $a3
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800ACCD0
     addiu $t0, $a2, 0x200
.L800ACC7C:
    lwl $v0, 0x3($a2)
    lwr $v0, 0x0($a2)
    lwl $v1, 0x7($a2)
    lwr $v1, 0x4($a2)
    lwl $a0, 0xB($a2)
    lwr $a0, 0x8($a2)
    lwl $a1, 0xF($a2)
    lwr $a1, 0xC($a2)
    swl $v0, 0x3($a3)
    swr $v0, 0x0($a3)
    swl $v1, 0x7($a3)
    swr $v1, 0x4($a3)
    swl $a0, 0xB($a3)
    swr $a0, 0x8($a3)
    swl $a1, 0xF($a3)
    swr $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800ACC7C
     addiu $a3, $a3, 0x10
    j .L800ACDCC
     addiu $s2, $s2, 0x1
.L800ACCD0:
    lw $v0, 0x0($a2)
    lw $v1, 0x4($a2)
    lw $a0, 0x8($a2)
    lw $a1, 0xC($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
    addiu $a2, $a2, 0x10
    bne $a2, $t0, .L800ACCD0
     addiu $a3, $a3, 0x10
    j .L800ACDCC
     addiu $s2, $s2, 0x1
.L800ACD04:
    lui $a1, %hi(model_pictures)
    lw $a1, %lo(model_pictures)($a1)
    lw $a0, 0xC($s0)
    lhu $v0, 0x6($a1)
    nop
    sltu $v0, $a0, $v0
    beq $v0, $zero, .L800ACDC8
     sll $a0, $a0, 5
    lw $v1, 0xC($a1)
    lw $v0, 0x4($s0)
    addu $v1, $a1, $v1
    addu $v1, $v1, $a0
    addu $v0, $s1, $v0
    lwl $a0, 0x3($v0)
    lwr $a0, 0x0($v0)
    lwl $a1, 0x7($v0)
    lwr $a1, 0x4($v0)
    lwl $a2, 0xB($v0)
    lwr $a2, 0x8($v0)
    lwl $a3, 0xF($v0)
    lwr $a3, 0xC($v0)
    swl $a0, 0x3($v1)
    swr $a0, 0x0($v1)
    swl $a1, 0x7($v1)
    swr $a1, 0x4($v1)
    swl $a2, 0xB($v1)
    swr $a2, 0x8($v1)
    swl $a3, 0xF($v1)
    swr $a3, 0xC($v1)
    lwl $a0, 0x13($v0)
    lwr $a0, 0x10($v0)
    lwl $a1, 0x17($v0)
    lwr $a1, 0x14($v0)
    lwl $a2, 0x1B($v0)
    lwr $a2, 0x18($v0)
    lwl $a3, 0x1F($v0)
    lwr $a3, 0x1C($v0)
    swl $a0, 0x13($v1)
    swr $a0, 0x10($v1)
    swl $a1, 0x17($v1)
    swr $a1, 0x14($v1)
    swl $a2, 0x1B($v1)
    swr $a2, 0x18($v1)
    swl $a3, 0x1F($v1)
    j .L800ACDC8
     swr $a3, 0x1C($v1)
.L800ACDBC:
    lw $a1, 0x4($s0)
    jal LoadImage
     addu $a1, $s1, $a1
.L800ACDC8:
    addiu $s2, $s2, 0x1
.L800ACDCC:
    slt $v0, $s2, $s3
    bne $v0, $zero, .L800ACBE8
     addiu $s0, $s0, 0x14
.L800ACDD8:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800ACDF8 ModelSetMake
# WHAT IT DOES: Makes an empty set of models from the field's list.
# HOW: Counts the ones that are on and gives each its number. Behind the records every model gets room for its
#      bones, parts and animations. A main character has at least three animations.
# Entry: the list, the memory for the set. Exit: the end of what it took.
.section .text.ModelSetMake, "ax", @progbits
.globl ModelSetMake
ModelSetMake:
    addiu $sp, $sp, -0x10
    addu $t1, $a0, $zero
    addu $a3, $zero, $zero
    addu $t0, $a1, $zero
    sb $zero, 0x0($a1)
    lhu $v0, 0x2($t1)
    nop
    beq $v0, $zero, .L800ACE70
     addiu $a0, $t1, 0x4
    ori $a2, $zero, 0xFF
    addu $v1, $a0, $zero
.L800ACE24:
    lbu $v0, 0x5($v1)
    nop
    beq $v0, $zero, .L800ACE54
     nop
    lbu $v0, 0x0($t0)
    nop
    sb $v0, 0x4($v1)
    lbu $v0, 0x0($t0)
    nop
    addiu $v0, $v0, 0x1
    j .L800ACE58
     sb $v0, 0x0($t0)
.L800ACE54:
    sb $a2, 0x4($v1)
.L800ACE58:
    lhu $v0, 0x2($t1)
    addiu $a3, $a3, 0x1
    sltu $v0, $a3, $v0
    bne $v0, $zero, .L800ACE24
     addiu $v1, $v1, 0x8
    addu $a3, $zero, $zero
.L800ACE70:
    lbu $v1, 0x0($t0)
    addiu $v0, $t0, 0xC
    sh $zero, 0x2($t0)
    sb $zero, 0x1($t0)
    sw $v0, 0x4($t0)
    sw $zero, 0x8($t0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addiu $v0, $v0, 0xC
    lhu $v1, 0x2($t1)
    nop
    beq $v1, $zero, .L800ACFCC
     addu $a1, $a1, $v0
    addu $a2, $a0, $zero
.L800ACEAC:
    lbu $v0, 0x5($a2)
    nop
    beq $v0, $zero, .L800ACFB8
     nop
    lbu $v0, 0x7($a2)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L800ACEEC
     nop
    lbu $v0, 0x3($a2)
    nop
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L800ACEEC
     ori $v0, $zero, 0x3
    sb $v0, 0x3($a2)
.L800ACEEC:
    lbu $v0, 0x4($a2)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x4($t0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    addiu $v0, $zero, -0x1
    sb $v0, 0x1($v1)
    lbu $v0, 0x1($a2)
    nop
    sb $v0, 0x2($v1)
    lbu $v0, 0x2($a2)
    nop
    sb $v0, 0x3($v1)
    lbu $v0, 0x3($a2)
    sb $zero, 0x7($v1)
    sb $zero, 0x6($v1)
    sb $zero, 0x5($v1)
    sw $zero, 0x10($v1)
    sw $zero, 0xC($v1)
    sw $zero, 0x8($v1)
    sb $v0, 0x4($v1)
    lbu $v0, 0x7($a2)
    nop
    sb $v0, 0x14($v1)
    lbu $a0, 0x0($a2)
    ori $v0, $zero, 0x1000
    sh $v0, 0x16($v1)
    sb $a0, 0x15($v1)
    lbu $a0, 0x1($a2)
    nop
    sll $a0, $a0, 2
    sh $a0, 0x18($v1)
    lbu $v0, 0x2($a2)
    sw $a1, 0x1C($v1)
    sw $zero, 0x20($v1)
    sll $v0, $v0, 5
    addu $a0, $a0, $v0
    sh $a0, 0x1A($v1)
    lbu $v0, 0x1($a2)
    lbu $a0, 0x2($a2)
    lbu $v1, 0x3($a2)
    sll $v0, $v0, 2
    sll $a0, $a0, 5
    addu $v0, $v0, $a0
    sll $v1, $v1, 4
    addu $v0, $v0, $v1
    addu $a1, $a1, $v0
.L800ACFB8:
    lhu $v0, 0x2($t1)
    addiu $a3, $a3, 0x1
    sltu $v0, $a3, $v0
    bne $v0, $zero, .L800ACEAC
     addiu $a2, $a2, 0x8
.L800ACFCC:
    lui $at, %hi(model_file_place)
    sw $zero, %lo(model_file_place)($at)
    addu $v0, $a1, $zero
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine field 800ACFE4 CharacterFilesLoad
# WHAT IT DOES: Reads the files of all the main characters in a field.
# HOW: Goes through the list; the last file read may be asked for along with the shared eye pictures.
# Entry: the list, the set, where the files go, whether the pictures are wanted; fast RAM holds the addresses of
#        the two tables of files. Exit: the end of the last file's data.
.section .text.CharacterFilesLoad, "ax", @progbits
.globl CharacterFilesLoad
CharacterFilesLoad:
    addiu $sp, $sp, -0x38
    sw $s3, 0x24($sp)
    lui $s3, %hi(D_1F800000)
    lw $s3, %lo(D_1F800000)($s3)
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    sw $s6, 0x30($sp)
    addu $s6, $a3, $zero
    sw $s0, 0x18($sp)
    sw $ra, 0x34($sp)
    sw $s5, 0x2C($sp)
    lhu $v0, 0x2($s1)
    lui $s5, %hi(D_1F800004)
    lw $s5, %lo(D_1F800004)($s5)
    beq $v0, $zero, .L800AD068
     addu $s0, $zero, $zero
    addu $a0, $s1, $zero
.L800AD038:
    addu $a1, $s4, $zero
    addu $a2, $s2, $zero
    lui $at, %hi(D_1F800000)
    sw $s3, %lo(D_1F800000)($at)
    jal CharacterFileLoad
     addu $a3, $s0, $zero
    addu $s2, $v0, $zero
    lhu $v0, 0x2($s1)
    addiu $s0, $s0, 0x1
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800AD038
     addu $a0, $s1, $zero
.L800AD068:
    beq $s6, $zero, .L800AD098
     addu $v0, $s2, $zero
    lw $a0, 0x0($s5)
    lw $a1, 0x4($s5)
    lui $a2, %hi(model_pictures)
    lw $a2, %lo(model_pictures)($a2)
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800AD088:
    jal DiscStep
     nop
    bne $v0, $zero, .L800AD088
     addu $v0, $s2, $zero
.L800AD098:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine field 800AD0C4 CharacterFileLoad
# WHAT IT DOES: Gives one main character its bones, parts and animations.
# HOW: Reads the character's file, waits for it, makes its addresses whole and copies the tables into the model.
#      When the same character stands earlier in the list, that model's tables are copied and nothing is read.
# Entry: the list, the set, where the file goes, the number in the list; fast RAM holds the address of the table of
#        files. Exit: where the next file can go; model_file_place the same.
.section .text.CharacterFileLoad, "ax", @progbits
.globl CharacterFileLoad
CharacterFileLoad:
    addiu $sp, $sp, -0x70
    sw $s3, 0x5C($sp)
    addu $s3, $a0, $zero
    sw $s5, 0x64($sp)
    addu $s5, $a1, $zero
    sw $s0, 0x50($sp)
    sw $s2, 0x58($sp)
    addu $s2, $a3, $zero
    sw $s4, 0x60($sp)
    addiu $s4, $s3, 0x4
    sll $v0, $s2, 3
    addu $a0, $v0, $s4
    sw $ra, 0x68($sp)
    sw $s1, 0x54($sp)
    lbu $v0, 0x5($a0)
    lui $v1, %hi(D_1F800000)
    lw $v1, %lo(D_1F800000)($v1)
    beq $v0, $zero, .L800AD564
     addu $s0, $a2, $zero
    lb $s1, 0x7($a0)
    nop
    addiu $a1, $s1, -0x1
    sltiu $v0, $a1, 0x9
    beq $v0, $zero, .L800AD568
     addu $v0, $s0, $zero
    lbu $v0, 0x6($a0)
    nop
    bne $v0, $zero, .L800AD3D0
     sll $v0, $a1, 2
    lui $at, %hi(D_800A00E0)
    addiu $at, $at, %lo(D_800A00E0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AD154:
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v1)
    j .L800AD1E0
     addu $a2, $s0, $zero
.L800AD164:
    lw $a0, 0x8($v1)
    lw $a1, 0xC($v1)
    j .L800AD1E0
     addu $a2, $s0, $zero
.L800AD174:
    lw $a0, 0x10($v1)
    lw $a1, 0x14($v1)
    j .L800AD1E0
     addu $a2, $s0, $zero
.L800AD184:
    lw $a0, 0x18($v1)
    lw $a1, 0x1C($v1)
    j .L800AD1E0
     addu $a2, $s0, $zero
.L800AD194:
    lw $a0, 0x20($v1)
    lw $a1, 0x24($v1)
    j .L800AD1E0
     addu $a2, $s0, $zero
.L800AD1A4:
    lw $a0, 0x28($v1)
    lw $a1, 0x2C($v1)
    j .L800AD1E0
     addu $a2, $s0, $zero
.L800AD1B4:
    lw $a0, 0x30($v1)
    lw $a1, 0x34($v1)
    j .L800AD1E0
     addu $a2, $s0, $zero
.L800AD1C4:
    lw $a0, 0x38($v1)
    lw $a1, 0x3C($v1)
    j .L800AD1E0
     addu $a2, $s0, $zero
.L800AD1D4:
    addu $a2, $s0, $zero
    lw $a0, 0x40($v1)
    lw $a1, 0x44($v1)
.L800AD1E0:
    jal DiscReadPacked
     addu $a3, $zero, $zero
.L800AD1E8:
    jal DiscStep
     nop
    bne $v0, $zero, .L800AD1E8
     nop
    lhu $v0, 0x2($s3)
    nop
    beq $v0, $zero, .L800AD238
     addu $a3, $zero, $zero
    ori $a0, $zero, 0x1
    addu $v1, $s4, $zero
.L800AD210:
    lb $v0, 0x7($v1)
    nop
    bne $v0, $s1, .L800AD224
     addiu $a3, $a3, 0x1
    sb $a0, 0x6($v1)
.L800AD224:
    lhu $v0, 0x2($s3)
    nop
    sltu $v0, $a3, $v0
    bne $v0, $zero, .L800AD210
     addiu $v1, $v1, 0x8
.L800AD238:
    sll $v0, $s2, 3
    addu $v0, $v0, $s4
    lbu $v1, 0x4($v0)
    lw $a0, 0x4($s0)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $t0, $s0, $a0
    lw $v1, 0x4($s5)
    lbu $t2, 0x2($t0)
    addu $t1, $v0, $v1
    lui $v1, 0x8000
    lw $v0, 0x1C($t0)
    subu $a2, $s0, $v1
    addu $v0, $a2, $v0
    sw $v0, 0x1C($t0)
    lw $v1, 0x1C($t1)
    beq $t2, $zero, .L800AD2A8
     addu $a3, $zero, $zero
    addu $a0, $v1, $zero
    addu $v1, $v0, $zero
.L800AD28C:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a3, $a3, 0x1
    sw $v0, 0x0($a0)
    sltu $v0, $a3, $t2
    bne $v0, $zero, .L800AD28C
     addiu $a0, $a0, 0x4
.L800AD2A8:
    addu $a3, $zero, $zero
    lbu $t2, 0x3($t0)
    lhu $a1, 0x18($t1)
    lw $v1, 0x1C($t1)
    lhu $a0, 0x18($t0)
    lw $v0, 0x1C($t0)
    addu $a1, $a1, $v1
    beq $t2, $zero, .L800AD350
     addu $v0, $a0, $v0
    addu $a0, $v0, $zero
.L800AD2D0:
    lw $v0, 0x0($a0)
    nop
    sw $v0, 0x0($a1)
    lw $v0, 0x4($a0)
    nop
    sw $v0, 0x4($a1)
    lw $v0, 0x8($a0)
    nop
    sw $v0, 0x8($a1)
    lw $v0, 0xC($a0)
    nop
    sw $v0, 0xC($a1)
    lw $v0, 0x10($a0)
    nop
    sw $v0, 0x10($a1)
    lw $v0, 0x14($a0)
    nop
    sw $v0, 0x14($a1)
    lw $v0, 0x18($a0)
    nop
    sw $v0, 0x18($a1)
    lw $v0, 0x1C($a0)
    addiu $a3, $a3, 0x1
    sw $v0, 0x1C($a1)
    lw $v0, 0x18($a0)
    addiu $a0, $a0, 0x20
    addu $v0, $a2, $v0
    sw $v0, 0x18($a1)
    sltu $v0, $a3, $t2
    bne $v0, $zero, .L800AD2D0
     addiu $a1, $a1, 0x20
    addu $a3, $zero, $zero
.L800AD350:
    lbu $t2, 0x4($t0)
    lhu $a1, 0x1A($t1)
    lw $v1, 0x1C($t1)
    lhu $a0, 0x1A($t0)
    lw $v0, 0x1C($t0)
    addu $a1, $a1, $v1
    beq $t2, $zero, .L800AD3C0
     addu $v0, $a0, $v0
    addu $a0, $v0, $zero
.L800AD374:
    lw $v0, 0x0($a0)
    nop
    sw $v0, 0x0($a1)
    lw $v0, 0x4($a0)
    nop
    sw $v0, 0x4($a1)
    lw $v0, 0x8($a0)
    nop
    sw $v0, 0x8($a1)
    lw $v0, 0xC($a0)
    addiu $a3, $a3, 0x1
    sw $v0, 0xC($a1)
    lw $v0, 0xC($a0)
    addiu $a0, $a0, 0x10
    addu $v0, $a2, $v0
    sw $v0, 0xC($a1)
    sltu $v0, $a3, $t2
    bne $v0, $zero, .L800AD374
     addiu $a1, $a1, 0x10
.L800AD3C0:
    lui $at, %hi(model_file_place)
    sw $t0, %lo(model_file_place)($at)
    j .L800AD568
     addu $v0, $t0, $zero
.L800AD3D0:
    beq $s2, $zero, .L800AD55C
     addu $v1, $zero, $zero
    addu $a2, $a0, $zero
    addu $a1, $zero, $zero
    addu $a0, $s4, $zero
.L800AD3E4:
    lb $v0, 0x7($a0)
    nop
    bne $v0, $s1, .L800AD54C
     addiu $v1, $v1, 0x1
    lbu $v0, 0x4($a2)
    nop
    sll $v1, $v0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x4($s5)
    sll $v1, $v1, 2
    addu $t1, $v1, $v0
    addu $t0, $a1, $v0
    lw $v1, 0x1C($t1)
    lbu $a3, 0x2($t0)
    lw $v0, 0x1C($t0)
    beq $a3, $zero, .L800AD44C
     addu $a2, $zero, $zero
    addu $a0, $v1, $zero
    addu $v1, $v0, $zero
.L800AD430:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a2, $a2, 0x1
    sw $v0, 0x0($a0)
    sltu $v0, $a2, $a3
    bne $v0, $zero, .L800AD430
     addiu $a0, $a0, 0x4
.L800AD44C:
    addu $a2, $zero, $zero
    lbu $a3, 0x3($t0)
    lhu $a1, 0x18($t1)
    lw $v1, 0x1C($t1)
    lhu $a0, 0x18($t0)
    lw $v0, 0x1C($t0)
    addu $a1, $a1, $v1
    beq $a3, $zero, .L800AD4E4
     addu $v0, $a0, $v0
    addu $a0, $v0, $zero
.L800AD474:
    lw $v0, 0x0($a0)
    nop
    sw $v0, 0x0($a1)
    lw $v0, 0x4($a0)
    nop
    sw $v0, 0x4($a1)
    lw $v0, 0x8($a0)
    nop
    sw $v0, 0x8($a1)
    lw $v0, 0xC($a0)
    nop
    sw $v0, 0xC($a1)
    lw $v0, 0x10($a0)
    nop
    sw $v0, 0x10($a1)
    lw $v0, 0x14($a0)
    nop
    sw $v0, 0x14($a1)
    lw $v0, 0x18($a0)
    addiu $a2, $a2, 0x1
    sw $v0, 0x18($a1)
    lw $v0, 0x1C($a0)
    addiu $a0, $a0, 0x20
    sw $v0, 0x1C($a1)
    sltu $v0, $a2, $a3
    bne $v0, $zero, .L800AD474
     addiu $a1, $a1, 0x20
    addu $a2, $zero, $zero
.L800AD4E4:
    lbu $a3, 0x4($t0)
    lhu $a1, 0x1A($t1)
    lw $v1, 0x1C($t1)
    lhu $a0, 0x1A($t0)
    lw $v0, 0x1C($t0)
    addu $a1, $a1, $v1
    beq $a3, $zero, .L800AD55C
     addu $v0, $a0, $v0
    addu $a0, $v0, $zero
.L800AD508:
    lw $v0, 0x0($a0)
    nop
    sw $v0, 0x0($a1)
    lw $v0, 0x4($a0)
    nop
    sw $v0, 0x4($a1)
    lw $v0, 0x8($a0)
    addiu $a2, $a2, 0x1
    sw $v0, 0x8($a1)
    lw $v0, 0xC($a0)
    addiu $a0, $a0, 0x10
    sw $v0, 0xC($a1)
    sltu $v0, $a2, $a3
    bne $v0, $zero, .L800AD508
     addiu $a1, $a1, 0x10
    j .L800AD55C
     nop
.L800AD54C:
    addiu $a1, $a1, 0x24
    sltu $v0, $v1, $s2
    bne $v0, $zero, .L800AD3E4
     addiu $a0, $a0, 0x8
.L800AD55C:
    lui $at, %hi(model_file_place)
    sw $s0, %lo(model_file_place)($at)
.L800AD564:
    addu $v0, $s0, $zero
.L800AD568:
    lw $ra, 0x68($sp)
    lw $s5, 0x64($sp)
    lw $s4, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @table field 800A00E0 D_800A00E0
.section .rodata.D_800A00E0, "a", @progbits
.globl D_800A00E0
D_800A00E0:
    .word .L800AD154
    .word .L800AD164
    .word .L800AD174
    .word .L800AD184
    .word .L800AD194
    .word .L800AD1A4
    .word .L800AD1B4
    .word .L800AD1C4
    .word .L800AD1D4
