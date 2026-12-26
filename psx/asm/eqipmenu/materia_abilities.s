# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D2EB4 MateriaMenuDrawNothing
# WHAT IT DOES: Nothing.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.MateriaMenuDrawNothing, "ax", @progbits
.globl MateriaMenuDrawNothing
MateriaMenuDrawNothing:
    jr $ra
     nop

# @routine eqipmenu 801D2EBC GetMateriaHelpText
# WHAT IT DOES: Gives the help text of a materia or of a command.
# HOW: The kernel has the texts. For any other choice the result is not set.
# Entry: 1 materia, 0 command; its number. Exit: the text.
.section .text.GetMateriaHelpText, "ax", @progbits
.globl GetMateriaHelpText
GetMateriaHelpText:
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L801D2EDC
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801D2EEC
     ori $a0, $zero, 0xD
    j .L801D2EE0
     nop
.L801D2EDC:
    ori $a0, $zero, 0x5
.L801D2EE0:
    jal GetKernelText
     addu $a2, $zero, $zero
    addu $v1, $v0, $zero
.L801D2EEC:
    lw $ra, 0x10($sp)
    addu $v0, $v1, $zero
    jr $ra
     addiu $sp, $sp, 0x18

# @routine eqipmenu 801D2EFC DrawMemberCommandsLow
# WHAT IT DOES: Draws the window with the member's commands.
# HOW: Four rows to a column. The window is as wide as the number of columns asks.
# Entry: materia_member the member. Exit: nothing.
.section .text.DrawMemberCommandsLow, "ax", @progbits
.globl DrawMemberCommandsLow
DrawMemberCommandsLow:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    addiu $sp, $sp, -0x58
    sw $ra, 0x54($sp)
    sw $fp, 0x50($sp)
    sw $s7, 0x4C($sp)
    sw $s6, 0x48($sp)
    sw $s5, 0x44($sp)
    sw $s4, 0x40($sp)
    sw $s3, 0x3C($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    lui $v0, %hi(memberBattleRecords)
    addiu $v0, $v0, %lo(memberBattleRecords)
    addu $s7, $v1, $v0
    lbu $s6, 0x21($s7)
    nop
    beq $s6, $zero, .L801D2FFC
     addu $s3, $zero, $zero
    slti $fp, $s6, 0x2
    ori $s4, $zero, 0x6
.L801D2F60:
    addu $s1, $zero, $zero
    slt $v0, $zero, $s3
    subu $s5, $zero, $v0
    addu $s2, $zero, $zero
.L801D2F70:
    sll $v0, $s3, 2
    addu $v0, $s1, $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $s7, $v1
    lbu $a1, 0x4C($v1)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D2FDC
     nop
    bne $fp, $zero, .L801D2FA4
     addu $s0, $zero, $zero
    andi $s0, $s5, 0x8
.L801D2FA4:
    ori $a0, $zero, 0x5
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x7
    lui $a0, %hi(ability_windows)
    lh $a0, %lo(ability_windows)($a0)
    lui $a1, %hi(D_801D8836)
    lh $a1, %lo(D_801D8836)($a1)
    addu $a0, $a0, $s4
    addu $a0, $a0, $s0
    addu $a1, $a1, $s2
    jal DrawMenuTextLow
     addiu $a1, $a1, 0x5
.L801D2FDC:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L801D2F70
     addiu $s2, $s2, 0xC
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $s6
    bne $v0, $zero, .L801D2F60
     addiu $s4, $s4, 0x2C
.L801D2FFC:
    addiu $s0, $sp, 0x20
    sll $v0, $s6, 1
    lui $a1, %hi(ability_windows)
    lh $a1, %lo(ability_windows)($a1)
    lui $a2, %hi(D_801D8836)
    lh $a2, %lo(D_801D8836)($a2)
    lui $at, %hi(D_801D884A)
    addiu $at, $at, %lo(D_801D884A)
    addu $at, $at, $v0
    lh $a3, 0x0($at)
    lui $v0, %hi(D_801D883A)
    lh $v0, %lo(D_801D883A)($v0)
    addu $a0, $s0, $zero
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x54($sp)
    lw $fp, 0x50($sp)
    lw $s7, 0x4C($sp)
    lw $s6, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine eqipmenu 801D3074 DrawMemberMagicListLow
# WHAT IT DOES: Draws the member's magic: three rows of three, a scroll bar and the box with the costs.
# HOW: An arrow stands beside a spell that All or Quadra Magic can send at more than one. While the list
#      slides, a fourth row is drawn and cut off by the drawing area.
# Entry: the kernel's data of these attacks, not used. Exit: nothing.
.section .text.DrawMemberMagicListLow, "ax", @progbits
.globl DrawMemberMagicListLow
DrawMemberMagicListLow:
    addiu $sp, $sp, -0x88
    addiu $a1, $sp, 0x20
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x22($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x24($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x26($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sw $ra, 0x84($sp)
    sw $fp, 0x80($sp)
    sw $s7, 0x7C($sp)
    sw $s6, 0x78($sp)
    sw $s5, 0x74($sp)
    sw $s4, 0x70($sp)
    sw $s3, 0x6C($sp)
    sw $s2, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sh $zero, 0x20($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    addiu $a0, $sp, 0x30
    ori $v0, $zero, 0x3
    sh $v0, 0x30($sp)
    ori $v0, $zero, 0x12
    sh $v0, 0x32($sp)
    ori $v0, $zero, 0xA
    lui $s0, %hi(D_801DF5EC)
    addiu $s0, $s0, %lo(D_801DF5EC)
    sh $v0, 0x3A($sp)
    ori $v0, $zero, 0x32
    lhu $v1, 0x0($s0)
    lui $s1, %hi(D_801D883C)
    addiu $s1, $s1, %lo(D_801D883C)
    sh $v0, 0x3C($sp)
    sh $v1, 0x34($sp)
    lhu $v0, 0x0($s1)
    lui $v1, %hi(D_801D883E)
    lhu $v1, %lo(D_801D883E)($v1)
    addiu $v0, $v0, 0xEE
    addiu $v1, $v1, 0x3
    sh $v0, 0x36($sp)
    jal DrawScrollBarLow
     sh $v1, 0x38($sp)
    ori $s7, $zero, 0x4
    lui $v1, %hi(materia_member)
    lw $v1, %lo(materia_member)($v1)
    lui $a0, %hi(D_801DF5F2)
    lh $a0, %lo(D_801DF5F2)($a0)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009D954)
    addiu $v1, $v1, %lo(D_8009D954)
    addu $v0, $v0, $v1
    bne $a0, $zero, .L801D3180
     sw $v0, 0x48($sp)
    ori $s7, $zero, 0x3
.L801D3180:
    lh $v1, 0x0($s0)
    addu $s2, $zero, $zero
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    beq $s7, $zero, .L801D3238
     sw $v0, 0x40($sp)
    addu $fp, $s1, $zero
    ori $s4, $zero, 0x6
    addu $s3, $zero, $zero
.L801D31A4:
    addu $s1, $zero, $zero
    addu $s6, $s3, $zero
    addu $s5, $s4, $zero
    ori $s0, $zero, 0x18
.L801D31B4:
    lw $t0, 0x40($sp)
    addu $v0, $s6, $s1
    addu $v0, $v0, $t0
    lw $t0, 0x48($sp)
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    lbu $a1, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D3214
     addu $a0, $zero, $zero
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($fp)
    lh $v0, 0x2($fp)
    lui $a1, %hi(D_801DF5F9)
    lb $a1, %lo(D_801DF5F9)($a1)
    addu $a0, $a0, $s0
    addiu $a0, $a0, -0x3
    addu $v0, $v0, $s5
    sll $a1, $a1, 2
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
.L801D3214:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D31B4
     addiu $s0, $s0, 0x4E
    addiu $s4, $s4, 0x10
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s7
    bne $v0, $zero, .L801D31A4
     addiu $s3, $s3, 0x3
.L801D3238:
    beq $s7, $zero, .L801D333C
     addu $s2, $zero, $zero
    lui $s5, %hi(D_801D883C)
    addiu $s5, $s5, %lo(D_801D883C)
    ori $s4, $zero, 0x8
    addu $s3, $zero, $zero
.L801D3250:
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x44
.L801D3258:
    lw $t0, 0x40($sp)
    nop
    addu $v0, $s1, $t0
    addu $v0, $s3, $v0
    lw $t0, 0x48($sp)
    sll $v0, $v0, 3
    addu $a0, $v0, $t0
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L801D3318
     nop
    lbu $v0, 0x2($a0)
    nop
    bne $v0, $zero, .L801D32A4
     nop
    lbu $v0, 0x4($a0)
    nop
    beq $v0, $zero, .L801D32BC
     addu $v0, $zero, $zero
.L801D32A4:
    lbu $v0, 0x5($a0)
    ori $v1, $zero, 0xC
    andi $v0, $v0, 0xC
    bne $v0, $v1, .L801D32BC
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
.L801D32BC:
    beq $v0, $zero, .L801D3318
     ori $a2, $zero, 0x80
    ori $a3, $zero, 0x8
    ori $v0, $zero, 0x8
    sw $v0, 0x10($sp)
    sw $v0, 0x14($sp)
    lhu $a0, 0x0($s5)
    ori $v0, $zero, 0x2
    sw $v0, 0x18($sp)
    sw $zero, 0x1C($sp)
    lhu $a1, 0x2($s5)
    lui $v0, %hi(D_801DF5F9)
    lb $v0, %lo(D_801DF5F9)($v0)
    addu $a0, $a0, $s0
    addiu $a0, $a0, 0x5
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    addu $a1, $a1, $s4
    sll $v0, $v0, 2
    addu $a1, $a1, $v0
    sll $a1, $a1, 16
    jal DrawMenuSpriteLow
     sra $a1, $a1, 16
.L801D3318:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801D3258
     addiu $s0, $s0, 0x4E
    addiu $s4, $s4, 0x10
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s7
    bne $v0, $zero, .L801D3250
     addiu $s3, $s3, 0x3
.L801D333C:
    addiu $a1, $sp, 0x20
    ori $v0, $zero, 0x16C
    sh $v0, 0x24($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    lui $s0, %hi(D_801D883E)
    addiu $s0, $s0, %lo(D_801D883E)
    sh $zero, 0x20($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lhu $v0, 0x0($s0)
    lui $v1, %hi(D_801D8842)
    lhu $v1, %lo(D_801D8842)($v1)
    addiu $v0, $v0, 0x3
    addiu $v1, $v1, -0x6
    sh $v0, 0x22($sp)
    jal DrawAreaAdd
     sh $v1, 0x26($sp)
    lh $s2, 0x0($s0)
    lh $v1, -0x2($s0)
    lui $v0, %hi(D_801D8840)
    lh $v0, %lo(D_801D8840)($v0)
    lui $a3, %hi(D_801DF5EC)
    lh $a3, %lo(D_801DF5EC)($a3)
    sw $zero, 0x10($sp)
    addu $s1, $v1, $v0
    addu $a0, $s1, $zero
    addu $a1, $s2, $zero
    sll $a2, $a3, 1
    lui $v1, %hi(D_801DF5F5)
    lb $v1, %lo(D_801DF5F5)($v1)
    addu $a2, $a2, $a3
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(D_801DF5F4)
    lb $v1, %lo(D_801DF5F4)($v1)
    lui $a3, %hi(materia_member)
    lw $a3, %lo(materia_member)($a3)
    addu $v1, $v1, $v0
    jal DrawAbilityCostLow
     addu $a2, $v1, $a2
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x20
    ori $v0, $zero, 0xFF
    sh $zero, 0x20($sp)
    sh $zero, 0x22($sp)
    sh $v0, 0x24($sp)
    jal DrawModeAdd
     sh $v0, 0x26($sp)
    addiu $s0, $s0, -0x2
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s0, $sp, 0x28
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(D_801D8848)
    lh $a3, %lo(D_801D8848)($a3)
    lui $v0, %hi(D_801D884A)
    lh $v0, %lo(D_801D884A)($v0)
    addu $a2, $s2, $zero
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x84($sp)
    lw $fp, 0x80($sp)
    lw $s7, 0x7C($sp)
    lw $s6, 0x78($sp)
    lw $s5, 0x74($sp)
    lw $s4, 0x70($sp)
    lw $s3, 0x6C($sp)
    lw $s2, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @routine eqipmenu 801D3490 DrawMemberSummonListLow
# WHAT IT DOES: Draws the member's summons: three rows, a scroll bar and the box with the costs.
# HOW: As for magic, with one name in a row. The Japanese release has two.
# Entry: the kernel's data of these attacks, not used. Exit: nothing.
.section .text.DrawMemberSummonListLow, "ax", @progbits
.globl DrawMemberSummonListLow
DrawMemberSummonListLow:
    addiu $sp, $sp, -0x60
    addiu $a1, $sp, 0x18
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x1A($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x1E($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sh $zero, 0x18($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    addiu $a0, $sp, 0x28
    ori $v0, $zero, 0x3
    sh $v0, 0x28($sp)
    ori $v0, $zero, 0x10
    sh $v0, 0x2A($sp)
    ori $v0, $zero, 0xA
    lui $s3, %hi(D_801DF5FE)
    addiu $s3, $s3, %lo(D_801DF5FE)
    sh $v0, 0x32($sp)
    ori $v0, $zero, 0x32
    lhu $v1, 0x0($s3)
    lui $s0, %hi(D_801D883C)
    addiu $s0, $s0, %lo(D_801D883C)
    sh $v0, 0x34($sp)
    sh $v1, 0x2C($sp)
    lhu $v0, 0x0($s0)
    lui $v1, %hi(D_801D883E)
    lhu $v1, %lo(D_801D883E)($v1)
    addiu $v0, $v0, 0xEE
    addiu $v1, $v1, 0x3
    sh $v0, 0x2E($sp)
    jal DrawScrollBarLow
     sh $v1, 0x30($sp)
    ori $s1, $zero, 0x4
    lui $v1, %hi(materia_member)
    lw $v1, %lo(materia_member)($v1)
    lui $a0, %hi(D_801DF604)
    lh $a0, %lo(D_801DF604)($a0)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009DB14)
    addiu $v1, $v1, %lo(D_8009DB14)
    bne $a0, $zero, .L801D358C
     addu $s5, $v0, $v1
    ori $s1, $zero, 0x3
.L801D358C:
    lh $s4, 0x0($s3)
    beq $s1, $zero, .L801D3600
     addu $s2, $zero, $zero
    addu $s3, $s0, $zero
    ori $s0, $zero, 0x6
.L801D35A0:
    addu $v0, $s2, $s4
    sll $v0, $v0, 3
    addu $v0, $v0, $s5
    lbu $a1, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D35F0
     ori $a0, $zero, 0x1
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s3)
    lh $v0, 0x2($s3)
    lui $a1, %hi(D_801DF60B)
    lb $a1, %lo(D_801DF60B)($a1)
    addiu $a0, $a0, 0x38
    addu $v0, $v0, $s0
    sll $a1, $a1, 2
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
.L801D35F0:
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $s1
    bne $v0, $zero, .L801D35A0
     addiu $s0, $s0, 0x10
.L801D3600:
    addiu $a1, $sp, 0x18
    ori $v0, $zero, 0x16C
    sh $v0, 0x1C($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    lui $s0, %hi(D_801D883E)
    addiu $s0, $s0, %lo(D_801D883E)
    sh $zero, 0x18($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lhu $v0, 0x0($s0)
    lui $v1, %hi(D_801D8842)
    lhu $v1, %lo(D_801D8842)($v1)
    addiu $v0, $v0, 0x3
    addiu $v1, $v1, -0x6
    sh $v0, 0x1A($sp)
    jal DrawAreaAdd
     sh $v1, 0x1E($sp)
    lh $s2, 0x0($s0)
    lh $s1, -0x2($s0)
    lui $v1, %hi(D_801D8840)
    lh $v1, %lo(D_801D8840)($v1)
    lui $a2, %hi(D_801DF606)
    lb $a2, %lo(D_801DF606)($a2)
    ori $v0, $zero, 0x1
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_801DF607)
    lb $v0, %lo(D_801DF607)($v0)
    lui $a3, %hi(materia_member)
    lw $a3, %lo(materia_member)($a3)
    addu $s1, $s1, $v1
    addu $a0, $s1, $zero
    addu $a2, $a2, $v0
    lui $v0, %hi(D_801DF5FE)
    lh $v0, %lo(D_801DF5FE)($v0)
    addu $a1, $s2, $zero
    jal DrawAbilityCostLow
     addu $a2, $a2, $v0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0xFF
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    addiu $s0, $s0, -0x2
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s0, $sp, 0x20
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(D_801D8848)
    lh $a3, %lo(D_801D8848)($a3)
    lui $v0, %hi(D_801D884A)
    lh $v0, %lo(D_801D884A)($v0)
    addu $a2, $s2, $zero
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine eqipmenu 801D373C DrawMemberEnemySkillListLow
# WHAT IT DOES: Draws the member's enemy skills: three rows of two, a scroll bar and the box with the costs.
# HOW: As for magic, with two names in a row.
# Entry: the kernel's data of these attacks, not used. Exit: nothing.
.section .text.DrawMemberEnemySkillListLow, "ax", @progbits
.globl DrawMemberEnemySkillListLow
DrawMemberEnemySkillListLow:
    addiu $sp, $sp, -0x68
    addiu $a1, $sp, 0x18
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    ori $v0, $zero, 0x5
    sh $v0, 0x1A($sp)
    ori $v0, $zero, 0x16C
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0xDB
    sh $v0, 0x1E($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    sw $ra, 0x60($sp)
    sw $s7, 0x5C($sp)
    sw $s6, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sh $zero, 0x18($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    jal DrawAreaAdd
     addu $a0, $a0, $v0
    addiu $a0, $sp, 0x28
    ori $v0, $zero, 0x3
    sh $v0, 0x28($sp)
    ori $v0, $zero, 0xC
    sh $v0, 0x2A($sp)
    ori $v0, $zero, 0xA
    lui $s1, %hi(D_801DF610)
    addiu $s1, $s1, %lo(D_801DF610)
    sh $v0, 0x32($sp)
    ori $v0, $zero, 0x32
    lhu $v1, 0x0($s1)
    lui $s0, %hi(D_801D883C)
    addiu $s0, $s0, %lo(D_801D883C)
    sh $v0, 0x34($sp)
    sh $v1, 0x2C($sp)
    lhu $v0, 0x0($s0)
    lui $v1, %hi(D_801D883E)
    lhu $v1, %lo(D_801D883E)($v1)
    addiu $v0, $v0, 0xEE
    addiu $v1, $v1, 0x3
    sh $v0, 0x2E($sp)
    jal DrawScrollBarLow
     sh $v1, 0x30($sp)
    ori $s5, $zero, 0x4
    lui $v1, %hi(materia_member)
    lw $v1, %lo(materia_member)($v1)
    lui $a0, %hi(D_801DF616)
    lh $a0, %lo(D_801DF616)($a0)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $v1, %hi(D_8009DB94)
    addiu $v1, $v1, %lo(D_8009DB94)
    bne $a0, $zero, .L801D3840
     addu $s7, $v0, $v1
    ori $s5, $zero, 0x3
.L801D3840:
    lh $v0, 0x0($s1)
    addu $s3, $zero, $zero
    beq $s5, $zero, .L801D38D8
     sll $s4, $v0, 1
    addu $s6, $s0, $zero
    ori $s2, $zero, 0x6
.L801D3858:
    addu $s1, $zero, $zero
    ori $s0, $zero, 0x18
.L801D3860:
    sll $v0, $s3, 1
    addu $v0, $v0, $s1
    addu $v0, $v0, $s4
    sll $v0, $v0, 3
    addu $v0, $v0, $s7
    lbu $a1, 0x0($v0)
    ori $v0, $zero, 0xFF
    beq $a1, $v0, .L801D38B8
     ori $a0, $zero, 0x2
    jal GetKernelText
     ori $a2, $zero, 0x8
    addu $a2, $v0, $zero
    ori $a3, $zero, 0x7
    lh $a0, 0x0($s6)
    lh $v0, 0x2($s6)
    lui $a1, %hi(D_801DF61D)
    lb $a1, %lo(D_801DF61D)($a1)
    addu $a0, $a0, $s0
    addu $v0, $v0, $s2
    sll $a1, $a1, 2
    jal DrawMenuTextLow
     addu $a1, $v0, $a1
.L801D38B8:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x2
    bne $v0, $zero, .L801D3860
     addiu $s0, $s0, 0x78
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $s5
    bne $v0, $zero, .L801D3858
     addiu $s2, $s2, 0x10
.L801D38D8:
    addiu $a1, $sp, 0x18
    ori $v0, $zero, 0x16C
    sh $v0, 0x1C($sp)
    lui $v0, %hi(menu_draw_envs)
    addiu $v0, $v0, %lo(menu_draw_envs)
    lui $v1, %hi(menu_picture)
    lw $v1, %lo(menu_picture)($v1)
    lui $s0, %hi(D_801D883E)
    addiu $s0, $s0, %lo(D_801D883E)
    sh $zero, 0x18($sp)
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lhu $v0, 0x0($s0)
    lui $v1, %hi(D_801D8842)
    lhu $v1, %lo(D_801D8842)($v1)
    addiu $v0, $v0, 0x3
    addiu $v1, $v1, -0x6
    sh $v0, 0x1A($sp)
    jal DrawAreaAdd
     sh $v1, 0x1E($sp)
    lh $s3, 0x0($s0)
    lh $a0, -0x2($s0)
    lui $v1, %hi(D_801D8840)
    lh $v1, %lo(D_801D8840)($v1)
    ori $v0, $zero, 0x2
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_801DF619)
    lb $v0, %lo(D_801DF619)($v0)
    lui $a2, %hi(D_801DF610)
    lh $a2, %lo(D_801DF610)($a2)
    lui $a3, %hi(materia_member)
    lw $a3, %lo(materia_member)($a3)
    addu $s1, $a0, $v1
    addu $a0, $s1, $zero
    addu $a1, $s3, $zero
    sll $v0, $v0, 1
    lui $v1, %hi(D_801DF618)
    lb $v1, %lo(D_801DF618)($v1)
    sll $a2, $a2, 1
    addu $v1, $v1, $v0
    jal DrawAbilityCostLow
     addu $a2, $v1, $a2
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x18
    ori $v0, $zero, 0xFF
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    jal DrawModeAdd
     sh $v0, 0x1E($sp)
    addiu $s0, $s0, -0x2
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    addiu $s0, $sp, 0x20
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(D_801D8848)
    lh $a3, %lo(D_801D8848)($a3)
    lui $v0, %hi(D_801D884A)
    lh $v0, %lo(D_801D884A)($v0)
    addu $a2, $s3, $zero
    jal SetMenuRect
     sw $v0, 0x10($sp)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    lw $ra, 0x60($sp)
    lw $s7, 0x5C($sp)
    lw $s6, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine eqipmenu 801D3A24 ClearUselessAll
# WHAT IT DOES: Takes the uses of All away from spells that cannot be sent at more than one.
# HOW: It looks at the flags for the target of all spells of the party. Both bits 2 and 3 must be set.
# Entry: nothing. Exit: the uses in the members' lists.
.section .text.ClearUselessAll, "ax", @progbits
.globl ClearUselessAll
ClearUselessAll:
    addu $a2, $zero, $zero
    ori $t0, $zero, 0xFF
    ori $a3, $zero, 0xC
    lui $a1, %hi(D_8009D954)
    addiu $a1, $a1, %lo(D_8009D954)
.L801D3A38:
    addu $a0, $zero, $zero
    addu $v1, $a1, $zero
.L801D3A40:
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $t0, .L801D3A78
     nop
    lbu $v0, 0x2($v1)
    nop
    beq $v0, $zero, .L801D3A78
     nop
    lbu $v0, 0x5($v1)
    nop
    andi $v0, $v0, 0xC
    beq $v0, $a3, .L801D3A78
     nop
    sb $zero, 0x2($v1)
.L801D3A78:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x38
    bne $v0, $zero, .L801D3A40
     addiu $v1, $v1, 0x8
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x3
    bne $v0, $zero, .L801D3A38
     addiu $a1, $a1, 0x440
    jr $ra
     nop
