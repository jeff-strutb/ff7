# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A65D0 SubWarningsShow
# WHAT IT DOES: Shows the warnings that hold and sets how loud the warning sound is.
# HOW: Each warning adds to the volume. Those of the first kind have two colours.
# Entry: the player's warnings. Exit: the order table warning_order_table and the volume sub_warning_volume.
.section .text.SubWarningsShow, "ax", @progbits
.globl SubWarningsShow
SubWarningsShow:
    lui $t2, %hi(D_800AE96C)
    lw $t2, %lo(D_800AE96C)($t2)
    nop
    andi $v0, $t2, 0x300
    beq $v0, $zero, .L800A6658
     addu $t1, $zero, $zero
    lui $v1, %hi(D_800AD91A)
    lhu $v1, %lo(D_800AD91A)($v1)
    lui $t0, %hi(panel_warning_lamps)
    addiu $t0, $t0, %lo(panel_warning_lamps)
    addiu $v0, $v1, 0x3
    lui $at, %hi(D_800AD996)
    sh $v0, %lo(D_800AD996)($at)
    andi $v0, $t2, 0x200
    beq $v0, $zero, .L800A6618
     addiu $v0, $v1, 0x1
    lui $at, %hi(D_800AD996)
    sh $v0, %lo(D_800AD996)($at)
.L800A6618:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    ori $t1, $zero, 0x1
    lui $a3, %hi(warning_order_table)
    addiu $a3, $a3, %lo(warning_order_table)
    lui $a2, 0xFF00
    lw $a0, 0x0($t0)
    lw $v1, 0x0($a3)
    and $a0, $a0, $a2
    and $v0, $v1, $a1
    or $a0, $a0, $v0
    and $v1, $v1, $a2
    and $a1, $t0, $a1
    or $v1, $v1, $a1
    sw $a0, 0x0($t0)
    sw $v1, 0x0($a3)
.L800A6658:
    andi $v0, $t2, 0x400
    beq $v0, $zero, .L800A66A8
     lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    addiu $t1, $t1, 0x2
    lui $a2, %hi(D_800AD99C)
    addiu $a2, $a2, %lo(D_800AD99C)
    lui $t0, %hi(D_801BCF5C)
    addiu $t0, $t0, %lo(D_801BCF5C)
    lui $a3, 0xFF00
    lw $a0, 0x0($a2)
    lw $v1, 0x0($t0)
    and $a0, $a0, $a3
    and $v0, $v1, $a1
    or $a0, $a0, $v0
    and $v1, $v1, $a3
    and $a1, $a2, $a1
    or $v1, $v1, $a1
    sw $a0, 0x0($a2)
    sw $v1, 0x0($t0)
.L800A66A8:
    andi $v0, $t2, 0x4000
    beq $v0, $zero, .L800A66F8
     lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    addiu $t1, $t1, 0x3
    lui $a2, %hi(D_800AD9BC)
    addiu $a2, $a2, %lo(D_800AD9BC)
    lui $t0, %hi(D_801BCF60)
    addiu $t0, $t0, %lo(D_801BCF60)
    lui $a3, 0xFF00
    lw $a0, 0x0($a2)
    lw $v1, 0x0($t0)
    and $a0, $a0, $a3
    and $v0, $v1, $a1
    or $a0, $a0, $v0
    and $v1, $v1, $a3
    and $a1, $a2, $a1
    or $v1, $v1, $a1
    sw $a0, 0x0($a2)
    sw $v1, 0x0($t0)
.L800A66F8:
    andi $v0, $t2, 0x8000
    beq $v0, $zero, .L800A6748
     lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    addiu $t1, $t1, 0x5
    lui $a2, %hi(D_800AD9DC)
    addiu $a2, $a2, %lo(D_800AD9DC)
    lui $t0, %hi(D_801BCF60)
    addiu $t0, $t0, %lo(D_801BCF60)
    lui $a3, 0xFF00
    lw $a0, 0x0($a2)
    lw $v1, 0x0($t0)
    and $a0, $a0, $a3
    and $v0, $v1, $a1
    or $a0, $a0, $v0
    and $v1, $v1, $a3
    and $a1, $a2, $a1
    or $v1, $v1, $a1
    sw $a0, 0x0($a2)
    sw $v1, 0x0($t0)
.L800A6748:
    beq $t1, $zero, .L800A6764
     sll $t1, $t1, 3
    slti $v0, $t1, 0x80
    bne $v0, $zero, .L800A6768
     nop
    j .L800A6768
     ori $t1, $zero, 0x7F
.L800A6764:
    ori $t1, $zero, 0x1
.L800A6768:
    lui $at, %hi(sub_warning_volume)
    sw $t1, %lo(sub_warning_volume)($at)
    jr $ra
     nop

# @routine submar 800A6778 UpdateSubHud
# WHAT IT DOES: Brings the panel up to the state of the player's submarine.
# HOW: In this order: the depth gauge with its number, the speed gauge with its number, the strip of the compass,
#      the pitch, the bar of the hull, the turning letter, the ring of the sonar, three small pictures that run by
#      themselves, the four tubes and the time left. A tube that loads grows brighter.
# Entry: the player, the clock. Exit: the panel's packets.
.section .text.UpdateSubHud, "ax", @progbits
.globl UpdateSubHud
UpdateSubHud:
    lui $v1, 0x51EB
    lui $a0, %hi(D_800AE8D4)
    lw $a0, %lo(D_800AE8D4)($a0)
    ori $v1, $v1, 0x851F
    sra $a1, $a0, 12
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    subu $v0, $v0, $a1
    mult $v0, $v1
    mfhi $v1
    lui $a2, 0x6666
    ori $a2, $a2, 0x6667
    mult $a1, $a2
    sra $v0, $v0, 31
    sra $a0, $a0, 31
    sra $v1, $v1, 5
    subu $v1, $v1, $v0
    addiu $a3, $v1, -0x73
    lui $at, %hi(D_800ADBC6)
    sh $a3, %lo(D_800ADBC6)($at)
    addiu $a3, $v1, -0x70
    lui $at, %hi(D_800ADBDA)
    sh $a3, %lo(D_800ADBDA)($at)
    lui $at, %hi(D_800ADBEE)
    sh $a3, %lo(D_800ADBEE)($at)
    lui $at, %hi(D_800ADC02)
    sh $a3, %lo(D_800ADC02)($at)
    lui $at, %hi(D_800ADC16)
    sh $a3, %lo(D_800ADC16)($at)
    mfhi $t0
    sra $v0, $t0, 2
    subu $a3, $v0, $a0
    addu $a0, $a3, $zero
    mult $a0, $a2
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    subu $a3, $a1, $v0
    sll $v0, $a3, 2
    addiu $a3, $v0, 0xC8
    sra $v0, $a0, 31
    lui $at, %hi(D_800ADC18)
    sb $a3, %lo(D_800ADC18)($at)
    mfhi $v1
    sra $v1, $v1, 2
    subu $a3, $v1, $v0
    addu $a1, $a3, $zero
    mult $a1, $a2
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    subu $a3, $a0, $v0
    sll $v0, $a3, 2
    addiu $a3, $v0, 0xC8
    sra $v0, $a1, 31
    lui $at, %hi(D_800ADC04)
    sb $a3, %lo(D_800ADC04)($at)
    mfhi $v1
    sra $v1, $v1, 2
    subu $a3, $v1, $v0
    addu $a0, $a3, $zero
    mult $a0, $a2
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 1
    subu $a3, $a1, $v0
    sll $v0, $a3, 2
    addiu $a3, $v0, 0xC8
    sra $v0, $a0, 31
    lui $at, %hi(D_800ADBF0)
    sb $a3, %lo(D_800ADBF0)($at)
    mfhi $v1
    sra $v1, $v1, 2
    subu $a3, $v1, $v0
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 1
    subu $a3, $a0, $v0
    sll $v0, $a3, 2
    lui $a0, %hi(D_800AE97C)
    lw $a0, %lo(D_800AE97C)($a0)
    lui $v1, %hi(D_800B1EA4)
    lw $v1, %lo(D_800B1EA4)($v1)
    addiu $a3, $v0, 0xC8
    lui $at, %hi(D_800ADBDC)
    sb $a3, %lo(D_800ADBDC)($at)
    sll $v0, $a0, 6
    sll $v1, $v1, 1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A68EC
     nop
    break 7
.L800A68EC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A6904
     lui $at, 0x8000
    bne $v0, $at, .L800A6904
     nop
    break 6
.L800A6904:
    mflo $a3
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 3
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A692C
     nop
    break 7
.L800A692C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A6944
     lui $at, 0x8000
    bne $v0, $at, .L800A6944
     nop
    break 6
.L800A6944:
    mflo $a1
    addiu $v0, $zero, -0x33
    subu $a3, $v0, $a3
    lui $at, %hi(D_800ADC2A)
    sh $a3, %lo(D_800ADC2A)($at)
    addiu $a3, $a3, 0x3
    lui $at, %hi(D_800ADC3E)
    sh $a3, %lo(D_800ADC3E)($at)
    lui $at, %hi(D_800ADC52)
    sh $a3, %lo(D_800ADC52)($at)
    lui $at, %hi(D_800ADC66)
    sh $a3, %lo(D_800ADC66)($at)
    lui $at, %hi(D_800ADC7A)
    sh $a3, %lo(D_800ADC7A)($at)
    bgtz $a1, .L800A69A0
     ori $v0, $zero, 0xF0
    bgez $a1, .L800A69A0
     ori $v0, $zero, 0xF8
    ori $v0, $zero, 0xF4
    lui $at, %hi(D_800ADC40)
    sb $v0, %lo(D_800ADC40)($at)
    j .L800A69A8
     subu $a1, $zero, $a1
.L800A69A0:
    lui $at, %hi(D_800ADC40)
    sb $v0, %lo(D_800ADC40)($at)
.L800A69A8:
    lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    mult $a1, $a0
    sra $v0, $a1, 31
    mfhi $t7
    sra $v1, $t7, 2
    subu $a3, $v1, $v0
    addu $v1, $a3, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a3, $a1, $v0
    addu $a1, $v1, $zero
    mult $a1, $a0
    sll $v0, $a3, 2
    addiu $a3, $v0, 0xC8
    sra $v0, $a1, 31
    lui $at, %hi(D_800ADC7C)
    sb $a3, %lo(D_800ADC7C)($at)
    mfhi $t7
    sra $v1, $t7, 2
    subu $a3, $v1, $v0
    addu $v1, $a3, $zero
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a3, $a1, $v0
    addu $a1, $v1, $zero
    mult $a1, $a0
    lui $v0, %hi(D_800AE8E6)
    lh $v0, %lo(D_800AE8E6)($v0)
    nop
    addiu $v0, $v0, 0xC00
    andi $a2, $v0, 0xFFF
    sll $v0, $a3, 2
    addiu $a3, $v0, 0xC8
    sra $v0, $a1, 31
    lui $at, %hi(D_800ADC68)
    sb $a3, %lo(D_800ADC68)($at)
    mfhi $t7
    sra $v1, $t7, 2
    subu $a3, $v1, $v0
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 1
    subu $a3, $a1, $v0
    sll $v0, $a3, 2
    addiu $a3, $v0, 0xC8
    lui $at, %hi(D_800ADC54)
    sb $a3, %lo(D_800ADC54)($at)
    bgez $a2, .L800A6A7C
     addu $a0, $a2, $zero
    addiu $a0, $a2, 0xF
.L800A6A7C:
    sra $a2, $a0, 4
    addiu $v0, $a2, 0xCB
    andi $a2, $v0, 0xFF
    ori $v0, $zero, 0x100
    subu $a3, $v0, $a2
    slti $v0, $a3, 0x7D
    bne $v0, $zero, .L800A6AD0
     lui $a1, 0xFF
    lui $a0, %hi(panel_compass)
    addiu $a0, $a0, %lo(panel_compass)
    ori $a1, $a1, 0xFFFF
    lw $v1, 0x0($a0)
    ori $v0, $zero, 0x7D
    lui $at, %hi(D_800ADC94)
    sh $v0, %lo(D_800ADC94)($at)
    lui $v0, 0xFF00
    lui $at, %hi(D_800ADC90)
    sb $a2, %lo(D_800ADC90)($at)
    and $v1, $v1, $v0
    j .L800A6B20
     addiu $v0, $a0, 0x28
.L800A6AD0:
    lui $a0, %hi(panel_compass)
    addiu $a0, $a0, %lo(panel_compass)
    ori $a1, $a1, 0xFFFF
    lw $v1, 0x0($a0)
    addiu $v0, $a3, -0x3E
    lui $at, %hi(D_800ADCA0)
    sh $v0, %lo(D_800ADCA0)($at)
    ori $v0, $zero, 0x7D
    subu $v0, $v0, $a3
    lui $at, %hi(D_800ADCA8)
    sh $v0, %lo(D_800ADCA8)($at)
    lui $v0, 0xFF00
    lui $at, %hi(D_800ADC90)
    sb $a2, %lo(D_800ADC90)($at)
    lui $at, %hi(D_800ADC94)
    sh $a3, %lo(D_800ADC94)($at)
    lui $at, %hi(D_800ADCA4)
    sb $zero, %lo(D_800ADCA4)($at)
    and $v1, $v1, $v0
    addiu $v0, $a0, 0x14
.L800A6B20:
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($a0)
    lui $v1, %hi(D_800AE8E4)
    lh $v1, %lo(D_800AE8E4)($v1)
    lui $a2, 0x6680
    bne $v1, $zero, .L800A6B48
     ori $a2, $a2, 0x8080
    lui $a2, 0x66C0
    ori $a2, $a2, 0xC0A0
.L800A6B48:
    lui $a1, 0x6680
    bne $v1, $zero, .L800A6B5C
     ori $a1, $a1, 0x8080
    lui $a1, 0x6460
    ori $a1, $a1, 0x6060
.L800A6B5C:
    bgez $v1, .L800A6B68
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0xF
.L800A6B68:
    sra $v1, $v0, 4
    addiu $v0, $zero, -0x30
    lui $a0, %hi(D_800AE8E0)
    lw $a0, %lo(D_800AE8E0)($a0)
    subu $v0, $v0, $v1
    lui $at, %hi(D_800ADB70)
    sw $a1, %lo(D_800ADB70)($at)
    lui $at, %hi(D_800ADBAC)
    sw $a2, %lo(D_800ADBAC)($at)
    lui $at, %hi(D_800ADBB2)
    sh $v0, %lo(D_800ADBB2)($at)
    bgez $a0, .L800A6BA4
     sll $v0, $a0, 7
    addu $a0, $zero, $zero
    sll $v0, $a0, 7
.L800A6BA4:
    subu $v0, $v0, $a0
    bgez $v0, .L800A6BB8
     sra $a3, $v0, 14
    addiu $v0, $v0, 0x3FFF
    sra $a3, $v0, 14
.L800A6BB8:
    bne $a3, $zero, .L800A6BD0
     addiu $v1, $a3, -0x3F
    blez $a0, .L800A6BD4
     sll $v0, $a0, 8
    ori $a3, $zero, 0x1
    addiu $v1, $a3, -0x3F
.L800A6BD0:
    sll $v0, $a0, 8
.L800A6BD4:
    subu $v0, $v0, $a0
    lui $at, %hi(D_800ADCDC)
    sh $v1, %lo(D_800ADCDC)($at)
    lui $at, %hi(D_800ADCEC)
    sh $v1, %lo(D_800ADCEC)($at)
    bgez $v0, .L800A6BF8
     sra $a3, $v0, 14
    addiu $v0, $v0, 0x3FFF
    sra $a3, $v0, 14
.L800A6BF8:
    sll $v1, $a3, 8
    ori $v0, $zero, 0xFF
    subu $v0, $v0, $a3
    or $a3, $v1, $v0
    lui $v0, %hi(panel_strip_step)
    lw $v0, %lo(panel_strip_step)($v0)
    lui $v1, %hi(panel_strip_picture)
    lw $v1, %lo(panel_strip_picture)($v1)
    lui $at, %hi(D_800ADCD8)
    sw $a3, %lo(D_800ADCD8)($at)
    lui $at, %hi(D_800ADCE8)
    sw $a3, %lo(D_800ADCE8)($at)
    addiu $a3, $v0, 0x1
    slti $v0, $a3, 0x28
    bne $v0, $zero, .L800A6C50
     addu $a2, $v1, $zero
    addiu $a2, $v1, 0x1
    andi $v0, $a2, 0xFFFF
    sltiu $v0, $v0, 0x6
    bne $v0, $zero, .L800A6C50
     addu $a3, $zero, $zero
    addu $a2, $zero, $zero
.L800A6C50:
    addiu $v1, $a3, 0x52
    addiu $a0, $a3, 0x5A
    andi $v0, $a2, 0xFFFF
    lui $at, %hi(panel_strip_picture)
    sw $v0, %lo(panel_strip_picture)($at)
    sll $v0, $v0, 1
    lui $at, %hi(panel_strip_step)
    sw $a3, %lo(panel_strip_step)($at)
    lui $at, %hi(D_800ADD4C)
    sh $v1, %lo(D_800ADD4C)($at)
    lui $at, %hi(D_800ADD64)
    sh $v1, %lo(D_800ADD64)($at)
    lui $at, %hi(D_800ADD58)
    sh $a0, %lo(D_800ADD58)($at)
    lui $at, %hi(D_800ADD70)
    sh $a0, %lo(D_800ADD70)($at)
    lui $at, %hi(panel_strip_places)
    addiu $at, $at, %lo(panel_strip_places)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    addiu $v0, $a3, 0x8
    addu $v1, $a2, $zero
    addu $a1, $v1, $a3
    addu $v1, $v1, $v0
    srl $v0, $a2, 8
    lui $a3, %hi(panel_sonar_step)
    addiu $a3, $a3, %lo(panel_sonar_step)
    addiu $a2, $v0, 0x1A
    lw $a0, 0x0($a3)
    lui $at, %hi(D_800ADD50)
    sb $a1, %lo(D_800ADD50)($at)
    lui $at, %hi(D_800ADD68)
    sb $a1, %lo(D_800ADD68)($at)
    lui $at, %hi(D_800ADD5C)
    sb $v1, %lo(D_800ADD5C)($at)
    lui $at, %hi(D_800ADD74)
    sb $v1, %lo(D_800ADD74)($at)
    lui $at, %hi(D_800ADD51)
    sb $v0, %lo(D_800ADD51)($at)
    lui $at, %hi(D_800ADD5D)
    sb $v0, %lo(D_800ADD5D)($at)
    lui $at, %hi(D_800ADD69)
    sb $a2, %lo(D_800ADD69)($at)
    lui $at, %hi(D_800ADD75)
    sb $a2, %lo(D_800ADD75)($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x7C
    bne $v0, $zero, .L800A6D18
     nop
    ori $a0, $zero, 0x56
.L800A6D18:
    sw $a0, 0x0($a3)
    addu $a3, $a0, $zero
    slti $v0, $a3, 0x29
    bne $v0, $zero, .L800A6D54
     addiu $v0, $a3, -0x7E
    addiu $a3, $a3, -0x29
    slti $v0, $a3, 0x29
    bne $v0, $zero, .L800A6D54
     addiu $v0, $a3, -0x7E
    addiu $a3, $a3, -0x29
    slti $v0, $a3, 0x29
    bne $v0, $zero, .L800A6D54
     addiu $v0, $a3, -0x7E
    addiu $a3, $a3, -0x29
    addiu $v0, $a3, -0x7E
.L800A6D54:
    addiu $v1, $a3, -0x7A
    addiu $a1, $a0, 0x70
    lui $t0, %hi(panel_run_one)
    addiu $t0, $t0, %lo(panel_run_one)
    lw $a2, 0x0($t0)
    addiu $a0, $a0, 0x74
    lui $at, %hi(D_800ADDBC)
    sh $v0, %lo(D_800ADDBC)($at)
    lui $at, %hi(D_800ADDD4)
    sh $v0, %lo(D_800ADDD4)($at)
    lui $at, %hi(D_800ADDC8)
    sh $v1, %lo(D_800ADDC8)($at)
    lui $at, %hi(D_800ADDE0)
    sh $v1, %lo(D_800ADDE0)($at)
    lui $at, %hi(D_800ADDC0)
    sb $a1, %lo(D_800ADDC0)($at)
    lui $at, %hi(D_800ADDD8)
    sb $a1, %lo(D_800ADDD8)($at)
    lui $at, %hi(D_800ADDCC)
    sb $a0, %lo(D_800ADDCC)($at)
    lui $at, %hi(D_800ADDE4)
    sb $a0, %lo(D_800ADDE4)($at)
    addiu $a3, $a2, 0x1
    slti $v0, $a3, 0x20
    bne $v0, $zero, .L800A6DC0
     nop
    addu $a3, $zero, $zero
.L800A6DC0:
    sw $a3, 0x0($t0)
    bgez $a3, .L800A6DD0
     addu $v0, $a3, $zero
    addiu $v0, $a3, 0x7
.L800A6DD0:
    sra $a3, $v0, 3
    sll $v0, $a3, 4
    lui $a0, %hi(panel_run_two)
    addiu $a0, $a0, %lo(panel_run_two)
    lw $v1, 0x0($a0)
    addiu $a3, $v0, 0x50
    lui $at, %hi(D_800ADE1C)
    sb $a3, %lo(D_800ADE1C)($at)
    addiu $a3, $v1, 0x1
    slti $v0, $a3, 0x20
    bne $v0, $zero, .L800A6E04
     nop
    addu $a3, $zero, $zero
.L800A6E04:
    sw $a3, 0x0($a0)
    bgez $a3, .L800A6E14
     addu $v0, $a3, $zero
    addiu $v0, $a3, 0x7
.L800A6E14:
    sra $a3, $v0, 3
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    lui $a0, %hi(panel_run_three)
    addiu $a0, $a0, %lo(panel_run_three)
    lw $v1, 0x0($a0)
    sll $a3, $v0, 3
    lui $at, %hi(D_800ADE45)
    sb $a3, %lo(D_800ADE45)($at)
    addiu $a3, $v1, 0x1
    slti $v0, $a3, 0x10
    bne $v0, $zero, .L800A6E4C
     nop
    addu $a3, $zero, $zero
.L800A6E4C:
    sw $a3, 0x0($a0)
    bgez $a3, .L800A6E5C
     addu $v0, $a3, $zero
    addiu $v0, $a3, 0x3
.L800A6E5C:
    sra $a3, $v0, 2
    sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 3
    addiu $a3, $v0, 0x81
    lui $at, %hi(D_800ADE6D)
    sb $a3, %lo(D_800ADE6D)($at)
    addu $t2, $zero, $zero
    lui $t6, 0x1
    lui $t5, %hi(tube_load_time)
    addiu $t5, $t5, %lo(tube_load_time)
    ori $t4, $zero, 0xFF
    lui $v0, %hi(D_800ADEC8)
    addiu $v0, $v0, %lo(D_800ADEC8)
    addiu $t3, $v0, -0x54
    ori $t1, $zero, 0x50
    addu $t0, $v0, $zero
    lui $a2, %hi(D_800AE984)
    addiu $a2, $a2, %lo(D_800AE984)
.L800A6EA8:
    ori $a1, $zero, 0x20
    lw $v1, 0x0($a2)
    lui $a0, 0x6600
    and $v0, $v1, $t6
    beq $v0, $zero, .L800A6F1C
     andi $a3, $v1, 0xFFFF
    sll $v0, $a3, 8
    lw $v1, 0x0($t5)
    subu $v0, $v0, $a3
    div $zero, $v0, $v1
    bne $v1, $zero, .L800A6EDC
     nop
    break 7
.L800A6EDC:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800A6EF4
     lui $at, 0x8000
    bne $v0, $at, .L800A6EF4
     nop
    break 6
.L800A6EF4:
    mflo $a3
    ori $a1, $zero, 0x18
    subu $v0, $t4, $a3
    andi $a3, $v0, 0xFF
    sll $v0, $a3, 8
    or $v0, $a3, $v0
    sll $v1, $a3, 16
    or $v0, $v0, $v1
    j .L800A6F38
     or $a0, $v0, $a0
.L800A6F1C:
    lui $v0, 0x2
    and $v0, $v1, $v0
    beq $v0, $zero, .L800A6F3C
     addu $v0, $t3, $t1
    lui $a0, 0x66FF
    ori $a0, $a0, 0xFFFF
    ori $a1, $zero, 0x10
.L800A6F38:
    addu $v0, $t3, $t1
.L800A6F3C:
    addiu $t1, $t1, 0x14
    sw $a0, 0x0($t0)
    addiu $t0, $t0, 0x14
    addiu $t2, $t2, 0x1
    sb $a1, 0xD($v0)
    slti $v0, $t2, 0x4
    bne $v0, $zero, .L800A6EA8
     addiu $a2, $a2, 0x4
    lui $a2, %hi(D_800AD3A8)
    lw $a2, %lo(D_800AD3A8)($a2)
    nop
    bgez $a2, .L800A6F74
     lui $a1, 0x8888
    addu $a2, $zero, $zero
.L800A6F74:
    ori $a1, $a1, 0x8889
    mult $a2, $a1
    lui $a0, 0x1B4E
    ori $a0, $a0, 0x81B5
    sra $v1, $a2, 31
    mfhi $t7
    addu $v0, $t7, $a2
    sra $v0, $v0, 5
    subu $a2, $v0, $v1
    mult $a2, $a0
    sra $v0, $a2, 31
    mfhi $t7
    sra $v1, $t7, 6
    subu $a3, $v1, $v0
    sll $v1, $a3, 2
    addu $v1, $v1, $a3
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $a2, $a2, $v0
    mult $a2, $a1
    lui $a1, 0x6666
    ori $a1, $a1, 0x6667
    sll $a0, $a3, 3
    sra $v1, $a2, 31
    mfhi $t7
    addu $v0, $t7, $a2
    sra $v0, $v0, 5
    subu $a3, $v0, $v1
    sll $v0, $a3, 4
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $a2, $a2, $v0
    mult $a2, $a1
    addiu $a0, $a0, 0x78
    lui $at, %hi(D_800AE2B8)
    sb $a0, %lo(D_800AE2B8)($at)
    sll $v0, $a3, 3
    addiu $a0, $v0, 0x78
    sra $v0, $a2, 31
    lui $at, %hi(D_800AE2CC)
    sb $a0, %lo(D_800AE2CC)($at)
    mfhi $t7
    sra $v1, $t7, 2
    subu $a3, $v1, $v0
    sll $v0, $a3, 3
    addiu $a0, $v0, 0x78
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 1
    subu $a2, $a2, $v0
    sll $v0, $a2, 3
    lui $at, %hi(D_800AE2E0)
    sb $a0, %lo(D_800AE2E0)($at)
    addiu $a0, $v0, 0x78
    lui $at, %hi(D_800AE2F4)
    sb $a0, %lo(D_800AE2F4)($at)
    jr $ra
     nop
