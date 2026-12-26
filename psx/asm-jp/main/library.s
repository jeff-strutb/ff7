# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @library main 800360D0 SpuInit
.section .text.SpuInit, "ax", @progbits
.globl SpuInit
SpuInit:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal _SpuInit
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800360F0 _SpuInit
.section .text._SpuInit, "ax", @progbits
.globl _SpuInit
_SpuInit:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal ResetCallback
     addu $s0, $a0, $zero
    jal _spu_init
     addu $a0, $s0, $zero
    bne $s0, $zero, .L80036130
     ori $a0, $zero, 0xC000
    ori $v1, $zero, 0x17
    lui $v0, %hi(D_8004A53A)
    addiu $v0, $v0, %lo(D_8004A53A)
.L80036120:
    sh $a0, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L80036120
     addiu $v0, $v0, -0x2
.L80036130:
    jal SpuStart
     nop
    ori $a0, $zero, 0xD1
    lui $a1, %hi(D_8004A9AC)
    lw $a1, %lo(D_8004A9AC)($a1)
    lui $at, %hi(D_8004A4E4)
    sw $zero, %lo(D_8004A4E4)($at)
    lui $at, %hi(D_8004A4E8)
    sw $zero, %lo(D_8004A4E8)($at)
    lui $at, %hi(D_8004A4F4)
    sw $zero, %lo(D_8004A4F4)($at)
    lui $at, %hi(D_8004A4F8)
    sh $zero, %lo(D_8004A4F8)($at)
    lui $at, %hi(D_8004A4FA)
    sh $zero, %lo(D_8004A4FA)($at)
    lui $at, %hi(D_8004A4FC)
    sw $zero, %lo(D_8004A4FC)($at)
    lui $at, %hi(D_8004A500)
    sw $zero, %lo(D_8004A500)($at)
    lui $at, %hi(D_8004A4EC)
    sw $a1, %lo(D_8004A4EC)($at)
    jal _spu_FsetRXX
     addu $a2, $zero, $zero
    lui $at, %hi(D_8004A9A0)
    sw $zero, %lo(D_8004A9A0)($at)
    lui $at, %hi(D_8004A9A4)
    sw $zero, %lo(D_8004A9A4)($at)
    lui $at, %hi(D_8004A9A8)
    sw $zero, %lo(D_8004A9A8)($at)
    lui $at, %hi(D_8004A4E0)
    sw $zero, %lo(D_8004A4E0)($at)
    lui $at, %hi(D_8004A960)
    sw $zero, %lo(D_8004A960)($at)
    lui $at, %hi(D_8004A4DC)
    sw $zero, %lo(D_8004A4DC)($at)
    lui $at, %hi(D_8004A508)
    sw $zero, %lo(D_8004A508)($at)
    lui $at, %hi(D_8004A504)
    sw $zero, %lo(D_8004A504)($at)
    lui $at, %hi(D_8004A93C)
    sw $zero, %lo(D_8004A93C)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800361E8 SpuStart
.section .text.SpuStart, "ax", @progbits
.globl SpuStart
SpuStart:
    lui $v0, %hi(D_8004A940)
    lw $v0, %lo(D_8004A940)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L80036254
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8004A940)
    sw $v0, %lo(D_8004A940)($at)
    jal EnterCriticalSection
     nop
    lui $a0, %hi(_spu_FiDMA)
    addiu $a0, $a0, %lo(_spu_FiDMA)
    jal _SpuDataCallback
     nop
    lui $a0, 0xF000
    ori $a0, $a0, 0x9
    ori $a1, $zero, 0x20
    ori $a2, $zero, 0x2000
    jal OpenEvent
     addu $a3, $zero, $zero
    addu $a0, $v0, $zero
    lui $at, %hi(D_8004A4D8)
    sw $a0, %lo(D_8004A4D8)($at)
    jal EnableEvent
     nop
    jal ExitCriticalSection
     nop
.L80036254:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80036264 _spu_init
.section .text._spu_init, "ax", @progbits
.globl _spu_init
_spu_init:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(D_8004A954)
    lw $a0, %lo(D_8004A954)($a0)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x0($a0)
    lui $v1, 0xB
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    lui $at, %hi(D_8004A960)
    sw $zero, %lo(D_8004A960)($at)
    lui $at, %hi(D_8004A964)
    sw $zero, %lo(D_8004A964)($at)
    lui $at, %hi(D_8004A95C)
    sh $zero, %lo(D_8004A95C)($at)
    sh $zero, 0x180($v0)
    sh $zero, 0x182($v0)
    sh $zero, 0x1AA($v0)
    jal _spu_Fw1ts
     nop
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    sh $zero, 0x180($v0)
    sh $zero, 0x182($v0)
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x7FF
    beq $v0, $zero, .L8003633C
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L800362F0:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L8003631C
     nop
    lui $a0, %hi(D_800104B4)
    addiu $a0, $a0, %lo(D_800104B4)
    lui $a1, %hi(D_800104C4)
    addiu $a1, $a1, %lo(D_800104C4)
    jal printf
     nop
    j .L80036340
     addu $a0, $zero, $zero
.L8003631C:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x7FF
    bne $v0, $zero, .L800362F0
     addiu $v1, $v1, 0x1
.L8003633C:
    addu $a0, $zero, $zero
.L80036340:
    lui $a1, %hi(D_80077D8C)
    addiu $a1, $a1, %lo(D_80077D8C)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8004A968)
    sw $v0, %lo(D_8004A968)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8004A96C)
    sw $v0, %lo(D_8004A96C)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_8004A970)
    sw $v0, %lo(D_8004A970)($at)
    ori $v0, $zero, 0x7
    lui $at, %hi(D_8004A974)
    sw $v0, %lo(D_8004A974)($at)
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    ori $v1, $zero, 0x4
    sh $v1, 0x1AC($v0)
    ori $v1, $zero, 0xFFFF
    sh $zero, 0x184($v0)
    sh $zero, 0x186($v0)
    sh $v1, 0x18C($v0)
    sh $v1, 0x18E($v0)
    sh $zero, 0x198($v0)
    sh $zero, 0x19A($v0)
.L800363A4:
    sh $zero, 0x0($a1)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L800363A4
     addiu $a1, $a1, 0x2
    bne $s0, $zero, .L800364B4
     addu $v0, $zero, $zero
    lui $a0, %hi(D_8004A984)
    addiu $a0, $a0, %lo(D_8004A984)
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    ori $v1, $zero, 0x200
    lui $at, %hi(D_8004A95C)
    sh $v1, %lo(D_8004A95C)($at)
    sh $zero, 0x190($v0)
    sh $zero, 0x192($v0)
    sh $zero, 0x194($v0)
    sh $zero, 0x196($v0)
    sh $zero, 0x1B0($v0)
    sh $zero, 0x1B2($v0)
    sh $zero, 0x1B4($v0)
    sh $zero, 0x1B6($v0)
    jal _spu_writeByIO
     ori $a1, $zero, 0x10
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x3FFF
    ori $a1, $zero, 0x200
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
.L80036418:
    nop
    sh $zero, 0x0($v1)
    sh $zero, 0x2($v1)
    sh $a2, 0x4($v1)
    sh $a1, 0x6($v1)
    sh $zero, 0x8($v1)
    sh $zero, 0xA($v1)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x18
    bne $v0, $zero, .L80036418
     addiu $v1, $v1, 0x10
    ori $s1, $zero, 0xFFFF
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    ori $s0, $zero, 0xFF
    sh $s1, 0x188($v0)
    sh $s0, 0x18A($v0)
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    sh $s1, 0x18C($v0)
    sh $s0, 0x18E($v0)
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
    addu $v0, $zero, $zero
.L800364B4:
    lui $a0, %hi(D_8004A944)
    lw $a0, %lo(D_8004A944)($a0)
    ori $v1, $zero, 0x1
    lui $at, %hi(D_8004A978)
    sw $v1, %lo(D_8004A978)($at)
    ori $v1, $zero, 0xC000
    sh $v1, 0x1AA($a0)
    lui $at, %hi(D_8004A97C)
    sw $zero, %lo(D_8004A97C)($at)
    lui $at, %hi(D_8004A980)
    sw $zero, %lo(D_8004A980)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800364F8 _spu_writeByIO
.section .text._spu_writeByIO, "ax", @progbits
.globl _spu_writeByIO
_spu_writeByIO:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    lui $v1, %hi(D_8004A95C)
    lhu $v1, %lo(D_8004A95C)($v1)
    addiu $sp, $sp, -0x30
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s0, 0x18($sp)
    lhu $a1, 0x1AE($v0)
    addu $s2, $a0, $zero
    sh $v1, 0x1A6($v0)
    jal _spu_Fw1ts
     andi $s3, $a1, 0x7FF
    beq $s1, $zero, .L80036628
     sltiu $v0, $s1, 0x41
.L80036540:
    bne $v0, $zero, .L8003654C
     addu $s0, $s1, $zero
    ori $s0, $zero, 0x40
.L8003654C:
    blez $s0, .L80036578
     addu $v1, $zero, $zero
    lui $a0, %hi(D_8004A944)
    lw $a0, %lo(D_8004A944)($a0)
.L8003655C:
    lhu $v0, 0x0($s2)
    addiu $s2, $s2, 0x2
    addiu $v1, $v1, 0x2
    sh $v0, 0x1A8($a0)
    slt $v0, $v1, $s0
    bne $v0, $zero, .L8003655C
     nop
.L80036578:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    nop
    lhu $a0, 0x1AA($v1)
    nop
    andi $v0, $a0, 0xFFCF
    ori $a0, $v0, 0x10
    sh $a0, 0x1AA($v1)
    jal _spu_Fw1ts
     nop
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L80036610
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L800365C4:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L800365F0
     nop
    lui $a0, %hi(D_800104B4)
    addiu $a0, $a0, %lo(D_800104B4)
    lui $a1, %hi(D_800104D4)
    addiu $a1, $a1, %lo(D_800104D4)
    jal printf
     nop
    j .L80036610
     nop
.L800365F0:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x400
    bne $v0, $zero, .L800365C4
     addiu $v1, $v1, 0x1
.L80036610:
    jal _spu_Fw1ts
     subu $s1, $s1, $s0
    jal _spu_Fw1ts
     nop
    bne $s1, $zero, .L80036540
     sltiu $v0, $s1, 0x41
.L80036628:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $a0, 0x1AA($v0)
    addu $v1, $zero, $zero
    andi $a0, $a0, 0xFFCF
    sh $a0, 0x1AA($v0)
    lhu $v0, 0x1AE($v0)
    andi $a1, $s3, 0xFFFF
    andi $v0, $v0, 0x7FF
    beq $v0, $a1, .L800366A4
     addiu $v1, $v1, 0x1
.L80036658:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L80036684
     nop
    lui $a0, %hi(D_800104B4)
    addiu $a0, $a0, %lo(D_800104B4)
    lui $a1, %hi(D_800104E8)
    addiu $a1, $a1, %lo(D_800104E8)
    jal printf
     nop
    j .L800366A4
     nop
.L80036684:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x7FF
    bne $v0, $a1, .L80036658
     addiu $v1, $v1, 0x1
.L800366A4:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 800366C4 _spu_FiDMA
.section .text._spu_FiDMA, "ax", @progbits
.globl _spu_FiDMA
_spu_FiDMA:
    lui $v0, %hi(D_8004A994)
    lw $v0, %lo(D_8004A994)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800366F0
     sw $ra, 0x10($sp)
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
.L800366F0:
    lui $a0, %hi(D_8004A944)
    lw $a0, %lo(D_8004A944)($a0)
    nop
    lhu $v0, 0x1AA($a0)
    nop
    andi $v0, $v0, 0xFFCF
    sh $v0, 0x1AA($a0)
    lhu $v0, 0x1AA($a0)
    nop
    andi $v0, $v0, 0x30
    beq $v0, $zero, .L80036748
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L80036724:
    sltiu $v0, $v1, 0xF01
    beq $v0, $zero, .L80036748
     nop
    lhu $v0, 0x1AA($a0)
    nop
    andi $v0, $v0, 0x30
    bne $v0, $zero, .L80036724
     addiu $v1, $v1, 0x1
    addiu $v1, $v1, -0x1
.L80036748:
    lui $v0, %hi(D_8004A97C)
    lw $v0, %lo(D_8004A97C)($v0)
    nop
    beq $v0, $zero, .L80036778
     lui $a0, 0xF000
    lui $v0, %hi(D_8004A97C)
    lw $v0, %lo(D_8004A97C)($v0)
    nop
    jalr $v0
     nop
    j .L80036784
     nop
.L80036778:
    ori $a0, $a0, 0x9
    jal DeliverEvent
     ori $a1, $zero, 0x20
.L80036784:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80036794 _spu_Fr_
.section .text._spu_Fr_, "ax", @progbits
.globl _spu_Fr_
_spu_Fr_:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    sw $ra, 0x18($sp)
    sh $a1, 0x1A6($v0)
    jal _spu_Fw1ts
     addu $s0, $a2, $zero
    jal _spu_Fw1ts
     nop
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    nop
    lhu $v0, 0x1AA($v1)
    nop
    ori $v0, $v0, 0x30
    sh $v0, 0x1AA($v1)
    jal _spu_Fw1ts
     sll $s0, $s0, 16
    jal _spu_Fw1ts
     nop
    jal _spu_FsetDelayR
     nop
    lui $a0, 0x100
    ori $a0, $a0, 0x200
    lui $v0, %hi(D_8004A948)
    lw $v0, %lo(D_8004A948)($v0)
    nop
    sw $s1, 0x0($v0)
    lui $v0, %hi(D_8004A94C)
    lw $v0, %lo(D_8004A94C)($v0)
    ori $s0, $s0, 0x10
    sw $s0, 0x0($v0)
    lui $v1, %hi(D_8004A950)
    lw $v1, %lo(D_8004A950)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8004A994)
    sw $v0, %lo(D_8004A994)($at)
    sw $a0, 0x0($v1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80036850 _spu_t
.section .text._spu_t, "ax", @progbits
.globl _spu_t
_spu_t:
    sw $a0, 0x0($sp)
    sw $a1, 0x4($sp)
    sw $a2, 0x8($sp)
    sw $a3, 0xC($sp)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addiu $s0, $sp, 0x1C
    ori $a2, $zero, 0x1
    sw $ra, 0x14($sp)
    beq $a0, $a2, .L800368E0
     sw $a0, 0x18($sp)
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L80036898
     nop
    beq $a0, $zero, .L80036950
     addu $v0, $zero, $zero
    j .L80036ACC
     nop
.L80036898:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L800368B4
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L800369BC
     addu $v0, $zero, $zero
    j .L80036ACC
     nop
.L800368B4:
    lw $a0, 0x1C($sp)
    lui $v0, %hi(D_8004A96C)
    lw $v0, %lo(D_8004A96C)($v0)
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    srlv $v0, $a0, $v0
    lui $at, %hi(D_8004A95C)
    sh $v0, %lo(D_8004A95C)($at)
    sh $v0, 0x1A6($v1)
    j .L80036ACC
     addu $v0, $zero, $zero
.L800368E0:
    lui $a1, %hi(D_8004A944)
    lw $a1, %lo(D_8004A944)($a1)
    lui $a0, %hi(D_8004A95C)
    lhu $a0, %lo(D_8004A95C)($a0)
    lhu $v0, 0x1A6($a1)
    lui $at, %hi(D_8004A994)
    sw $zero, %lo(D_8004A994)($at)
    andi $v0, $v0, 0xFFFF
    beq $v0, $a0, .L80036928
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L8003690C:
    sltiu $v0, $v1, 0xF01
    beq $v0, $zero, .L80036ACC
     addiu $v0, $zero, -0x2
    lhu $v0, 0x1A6($a1)
    nop
    bne $v0, $a0, .L8003690C
     addiu $v1, $v1, 0x1
.L80036928:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    nop
    lhu $a0, 0x1AA($v1)
    nop
    andi $v0, $a0, 0xFFCF
    ori $a0, $v0, 0x20
    sh $a0, 0x1AA($v1)
    j .L80036ACC
     addu $v0, $zero, $zero
.L80036950:
    lui $a1, %hi(D_8004A944)
    lw $a1, %lo(D_8004A944)($a1)
    lui $a0, %hi(D_8004A95C)
    lhu $a0, %lo(D_8004A95C)($a0)
    lhu $v0, 0x1A6($a1)
    lui $at, %hi(D_8004A994)
    sw $a2, %lo(D_8004A994)($at)
    andi $v0, $v0, 0xFFFF
    beq $v0, $a0, .L80036998
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L8003697C:
    sltiu $v0, $v1, 0xF01
    beq $v0, $zero, .L80036ACC
     addiu $v0, $zero, -0x2
    lhu $v0, 0x1A6($a1)
    nop
    bne $v0, $a0, .L8003697C
     addiu $v1, $v1, 0x1
.L80036998:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $a0, 0x1AA($v0)
    nop
    ori $a0, $a0, 0x30
    sh $a0, 0x1AA($v0)
    j .L80036ACC
     addu $v0, $zero, $zero
.L800369BC:
    lui $v0, %hi(D_8004A994)
    lw $v0, %lo(D_8004A994)($v0)
    nop
    bne $v0, $a2, .L800369D4
     ori $a0, $zero, 0x20
    ori $a0, $zero, 0x30
.L800369D4:
    lui $a1, %hi(D_8004A944)
    lw $a1, %lo(D_8004A944)($a1)
    addu $v1, $zero, $zero
    lhu $v0, 0x1AA($a1)
    andi $a0, $a0, 0xFFFF
    andi $v0, $v0, 0x30
    beq $v0, $a0, .L80036A14
     addiu $v1, $v1, 0x1
.L800369F4:
    sltiu $v0, $v1, 0xF01
    beq $v0, $zero, .L80036ACC
     addiu $v0, $zero, -0x2
    lhu $v0, 0x1AA($a1)
    nop
    andi $v0, $v0, 0x30
    bne $v0, $a0, .L800369F4
     addiu $v1, $v1, 0x1
.L80036A14:
    lui $v1, %hi(D_8004A994)
    lw $v1, %lo(D_8004A994)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80036A38
     nop
    jal _spu_FsetDelayR
     addiu $s0, $s0, 0x4
    j .L80036A44
     lui $a2, 0x100
.L80036A38:
    jal _spu_FsetDelayW
     addiu $s0, $s0, 0x4
    lui $a2, 0x100
.L80036A44:
    lw $a0, -0x4($s0)
    lui $at, %hi(D_8004A998)
    sw $a0, %lo(D_8004A998)($at)
    lw $a0, 0x0($s0)
    lui $a1, %hi(D_8004A948)
    lw $a1, %lo(D_8004A948)($a1)
    srl $v1, $a0, 6
    andi $v0, $a0, 0x3F
    sltu $v0, $zero, $v0
    lui $a0, %hi(D_8004A998)
    lw $a0, %lo(D_8004A998)($a0)
    addu $v1, $v1, $v0
    lui $at, %hi(D_8004A99C)
    sw $v1, %lo(D_8004A99C)($at)
    sw $a0, 0x0($a1)
    lui $v0, %hi(D_8004A99C)
    lw $v0, %lo(D_8004A99C)($v0)
    lui $v1, %hi(D_8004A94C)
    lw $v1, %lo(D_8004A94C)($v1)
    sll $v0, $v0, 16
    ori $v0, $v0, 0x10
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_8004A994)
    lw $v1, %lo(D_8004A994)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80036AB8
     ori $a2, $a2, 0x201
    lui $a2, 0x100
    ori $a2, $a2, 0x200
.L80036AB8:
    lui $v0, %hi(D_8004A950)
    lw $v0, %lo(D_8004A950)($v0)
    nop
    sw $a2, 0x0($v0)
    addu $v0, $zero, $zero
.L80036ACC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80036AE0 _spu_Fw
.section .text._spu_Fw, "ax", @progbits
.globl _spu_Fw
_spu_Fw:
    lui $v0, %hi(D_8004A960)
    lw $v0, %lo(D_8004A960)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    bne $v0, $zero, .L80036B40
     sw $ra, 0x18($sp)
    lui $v0, %hi(D_8004A95C)
    lhu $v0, %lo(D_8004A95C)($v0)
    lui $a1, %hi(D_8004A96C)
    lw $a1, %lo(D_8004A96C)($a1)
    ori $a0, $zero, 0x2
    jal _spu_t
     sllv $a1, $v0, $a1
    jal _spu_t
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x3
    addu $a1, $s1, $zero
    jal _spu_t
     addu $a2, $s0, $zero
    j .L80036B50
     addu $v0, $s0, $zero
.L80036B40:
    addu $a0, $s1, $zero
    jal _spu_writeByIO
     addu $a1, $s0, $zero
    addu $v0, $s0, $zero
.L80036B50:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80036B68 _spu_Fr
.section .text._spu_Fr, "ax", @progbits
.globl _spu_Fr
_spu_Fr:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $v0, %hi(D_8004A95C)
    lhu $v0, %lo(D_8004A95C)($v0)
    lui $a1, %hi(D_8004A96C)
    lw $a1, %lo(D_8004A96C)($a1)
    ori $a0, $zero, 0x2
    sw $ra, 0x18($sp)
    jal _spu_t
     sllv $a1, $v0, $a1
    jal _spu_t
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x3
    addu $a1, $s1, $zero
    jal _spu_t
     addu $a2, $s0, $zero
    addu $v0, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80036BD0 _spu_FsetRXX
.section .text._spu_FsetRXX, "ax", @progbits
.globl _spu_FsetRXX
_spu_FsetRXX:
    bne $a2, $zero, .L80036BF4
     sll $v0, $a0, 1
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    nop
    addu $v0, $v0, $v1
    sh $a1, 0x0($v0)
    j .L80036C10
     nop
.L80036BF4:
    lui $a0, %hi(D_8004A944)
    lw $a0, %lo(D_8004A944)($a0)
    lui $v1, %hi(D_8004A96C)
    lw $v1, %lo(D_8004A96C)($v1)
    addu $v0, $v0, $a0
    srlv $v1, $a1, $v1
    sh $v1, 0x0($v0)
.L80036C10:
    jr $ra
     nop

# @library main 80036C18 _spu_FsetRXXa
.section .text._spu_FsetRXXa, "ax", @progbits
.globl _spu_FsetRXXa
_spu_FsetRXXa:
    lui $v0, %hi(D_8004A968)
    lw $v0, %lo(D_8004A968)($v0)
    nop
    beq $v0, $zero, .L80036C6C
     addu $a2, $a0, $zero
    lui $a0, %hi(D_8004A970)
    lw $a0, %lo(D_8004A970)($a0)
    nop
    divu $zero, $a1, $a0
    bne $a0, $zero, .L80036C48
     nop
    break 7
.L80036C48:
    mfhi $v0
    nop
    beq $v0, $zero, .L80036C6C
     nop
    lui $v0, %hi(D_8004A974)
    lw $v0, %lo(D_8004A974)($v0)
    addu $a1, $a1, $a0
    nor $v0, $zero, $v0
    and $a1, $a1, $v0
.L80036C6C:
    lui $v0, %hi(D_8004A96C)
    lw $v0, %lo(D_8004A96C)($v0)
    nop
    srlv $a3, $a1, $v0
    addiu $v0, $zero, -0x2
    beq $a2, $v0, .L80036C98
     addiu $v0, $zero, -0x1
    bne $a2, $v0, .L80036CA0
     addu $v0, $a1, $zero
    j .L80036CB4
     andi $v0, $a3, 0xFFFF
.L80036C98:
    j .L80036CB4
     addu $v0, $a1, $zero
.L80036CA0:
    lui $a0, %hi(D_8004A944)
    lw $a0, %lo(D_8004A944)($a0)
    sll $v1, $a2, 1
    addu $v1, $v1, $a0
    sh $a3, 0x0($v1)
.L80036CB4:
    jr $ra
     nop

# @library main 80036CBC _spu_FgetRXXa
.section .text._spu_FgetRXXa, "ax", @progbits
.globl _spu_FgetRXXa
_spu_FgetRXXa:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    addiu $v0, $zero, -0x1
    lhu $a0, 0x0($a0)
    beq $a1, $v0, .L80036CEC
     nop
    lui $v0, %hi(D_8004A96C)
    lw $v0, %lo(D_8004A96C)($v0)
    j .L80036CF0
     sllv $v0, $a0, $v0
.L80036CEC:
    addu $v0, $a0, $zero
.L80036CF0:
    jr $ra
     nop

# @library main 80036CF8 _spu_FsetPCR
.section .text._spu_FsetPCR, "ax", @progbits
.globl _spu_FsetPCR
_spu_FsetPCR:
    lui $a1, %hi(D_8004A954)
    lw $a1, %lo(D_8004A954)($a1)
    lui $v1, 0xFFF8
    lw $v0, 0x0($a1)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x0($a1)
    beq $a0, $zero, .L80036D34
     nop
    lui $v0, %hi(D_8004A954)
    lw $v0, %lo(D_8004A954)($v0)
    nop
    lw $v1, 0x0($v0)
    j .L80036D48
     lui $a0, 0x3
.L80036D34:
    lui $v0, %hi(D_8004A954)
    lw $v0, %lo(D_8004A954)($v0)
    nop
    lw $v1, 0x0($v0)
    lui $a0, 0x5
.L80036D48:
    or $v1, $v1, $a0
    sw $v1, 0x0($v0)
    jr $ra
     nop

# @library main 80036D58 _spu_FsetDelayW
.section .text._spu_FsetDelayW, "ax", @progbits
.globl _spu_FsetDelayW
_spu_FsetDelayW:
    lui $a0, %hi(D_8004A958)
    lw $a0, %lo(D_8004A958)($a0)
    lui $v1, 0xF0FF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    lui $v1, 0x2000
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    jr $ra
     nop

# @library main 80036D84 _spu_FsetDelayR
.section .text._spu_FsetDelayR, "ax", @progbits
.globl _spu_FsetDelayR
_spu_FsetDelayR:
    lui $a0, %hi(D_8004A958)
    lw $a0, %lo(D_8004A958)($a0)
    lui $v1, 0xF0FF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    lui $v1, 0x2200
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    jr $ra
     nop

# @library main 80036DB0 _spu_Fw1ts
.section .text._spu_Fw1ts, "ax", @progbits
.globl _spu_Fw1ts
_spu_Fw1ts:
    addiu $sp, $sp, -0x8
    ori $v0, $zero, 0xD
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L80036DF0
     nop
.L80036DC8:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L80036DF0:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0xF0
    bne $v0, $zero, .L80036DC8
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80036E10 _SpuDataCallback
.section .text._SpuDataCallback, "ax", @progbits
.globl _SpuDataCallback
_SpuDataCallback:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    jal DMACallback
     ori $a0, $zero, 0x4
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80036E34 SpuInitMalloc
.section .text.SpuInitMalloc, "ax", @progbits
.globl SpuInitMalloc
SpuInitMalloc:
    addu $v0, $a0, $zero
    bgtz $v0, .L80036E48
     lui $v1, 0x4000
    j .L80036E80
     addu $v0, $zero, $zero
.L80036E48:
    lui $a0, %hi(D_8004A96C)
    lw $a0, %lo(D_8004A96C)($a0)
    ori $v1, $v1, 0x1010
    sw $v1, 0x0($a1)
    lui $v1, 0x1
    lui $at, %hi(D_8004A9A8)
    sw $a1, %lo(D_8004A9A8)($at)
    lui $at, %hi(D_8004A9A4)
    sw $zero, %lo(D_8004A9A4)($at)
    lui $at, %hi(D_8004A9A0)
    sw $v0, %lo(D_8004A9A0)($at)
    sllv $v1, $v1, $a0
    addiu $v1, $v1, -0x1010
    sw $v1, 0x4($a1)
.L80036E80:
    jr $ra
     nop

# @library main 80036E88 func_80036E88
.section .text.func_80036E88, "ax", @progbits
.globl func_80036E88
func_80036E88:
    addiu $sp, $sp, -0x18
    addu $t2, $a0, $zero
    lui $a0, 0xFFF
    ori $a0, $a0, 0xFFFF
    addu $t0, $a2, $zero
    lui $v1, %hi(D_8004A9A8)
    lw $v1, %lo(D_8004A9A8)($v1)
    sll $v0, $t2, 3
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x14($sp)
    addu $v0, $v0, $v1
    lw $t3, 0x0($v0)
    lui $v1, %hi(D_8004A4E8)
    lw $v1, %lo(D_8004A4E8)($v1)
    lw $t4, 0x4($v0)
    and $a0, $t3, $a0
    bne $v1, $zero, .L80036EDC
     subu $t1, $s0, $a0
    j .L80036EF8
     addu $v1, $zero, $zero
.L80036EDC:
    lui $v0, 0x1
    lui $v1, %hi(D_8004A4EC)
    lw $v1, %lo(D_8004A4EC)($v1)
    lui $a0, %hi(D_8004A96C)
    lw $a0, %lo(D_8004A96C)($a0)
    subu $v0, $v0, $v1
    sllv $v1, $v0, $a0
.L80036EF8:
    lui $v0, 0x4000
    and $v0, $t3, $v0
    beq $v0, $zero, .L80036F10
     subu $v0, $t4, $t1
    j .L80036F14
     subu $a3, $v0, $v1
.L80036F10:
    subu $a3, $t4, $t1
.L80036F14:
    slt $v0, $a3, $t0
    bne $v0, $zero, .L800371D0
     addiu $v0, $zero, -0x1
    lui $v0, 0x4000
    and $v0, $t3, $v0
    beq $v0, $zero, .L80037044
     nop
    blez $t1, .L80036FA8
     nop
    lui $v0, %hi(D_8004A9A0)
    lw $v0, %lo(D_8004A9A0)($v0)
    lui $a3, %hi(D_8004A9A4)
    lw $a3, %lo(D_8004A9A4)($a3)
    addiu $v0, $v0, -0x2
    slt $v0, $v0, $a3
    bne $v0, $zero, .L800371D0
     addiu $v0, $zero, -0x1
    lui $v1, 0xFFF
    ori $v1, $v1, 0xFFFF
    sll $a1, $a3, 3
    lui $a2, %hi(D_8004A9A8)
    lw $a2, %lo(D_8004A9A8)($a2)
    addiu $v0, $a3, 0x1
    lui $at, %hi(D_8004A9A4)
    sw $v0, %lo(D_8004A9A4)($at)
    sll $v0, $v0, 3
    addu $a1, $a1, $a2
    lw $a0, 0x0($a1)
    addu $v0, $v0, $a2
    sw $t1, 0x4($a1)
    and $a0, $a0, $v1
    lui $v1, 0x8000
    or $a0, $a0, $v1
    sw $a0, 0x0($a1)
    sw $s0, 0x0($v0)
    j .L80036FF0
     sw $t0, 0x4($v0)
.L80036FA8:
    lui $v0, %hi(D_8004A9A0)
    lw $v0, %lo(D_8004A9A0)($v0)
    lui $a1, %hi(D_8004A9A4)
    lw $a1, %lo(D_8004A9A4)($a1)
    addiu $v0, $v0, -0x1
    slt $v0, $v0, $a1
    bne $v0, $zero, .L800371D0
     addiu $v0, $zero, -0x1
    lui $a0, 0xFFF
    lui $v1, %hi(D_8004A9A8)
    lw $v1, %lo(D_8004A9A8)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x0($v0)
    ori $a0, $a0, 0xFFFF
    sw $t0, 0x4($v0)
    and $v1, $v1, $a0
    sw $v1, 0x0($v0)
.L80036FF0:
    lui $v0, 0xFFF
    ori $v0, $v0, 0xFFFF
    and $v0, $t3, $v0
    addu $v0, $v0, $t1
    addu $v0, $v0, $t0
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    lui $a0, %hi(D_8004A9A8)
    lw $a0, %lo(D_8004A9A8)($a0)
    addiu $v1, $v1, 0x1
    lui $at, %hi(D_8004A9A4)
    sw $v1, %lo(D_8004A9A4)($at)
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    lui $a0, 0x4000
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    subu $v0, $t4, $t1
    subu $v0, $v0, $t0
    j .L800371C4
     sw $v0, 0x4($v1)
.L80037044:
    blez $t1, .L80037128
     slt $v0, $t0, $a3
    bne $a3, $t0, .L8003706C
     nop
    lui $v0, %hi(D_8004A9A0)
    lw $v0, %lo(D_8004A9A0)($v0)
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    j .L80037080
     addiu $v0, $v0, -0x2
.L8003706C:
    lui $v0, %hi(D_8004A9A0)
    lw $v0, %lo(D_8004A9A0)($v0)
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    addiu $v0, $v0, -0x1
.L80037080:
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800371D0
     addiu $v0, $zero, -0x1
    sll $v0, $t2, 3
    lui $a1, %hi(D_8004A9A8)
    lw $a1, %lo(D_8004A9A8)($a1)
    lui $t2, %hi(D_8004A9A4)
    lw $t2, %lo(D_8004A9A4)($t2)
    addu $v0, $v0, $a1
    sw $t1, 0x4($v0)
    sll $v0, $t2, 3
    addu $v0, $v0, $a1
    lw $v1, 0x0($v0)
    lw $a0, 0x4($v0)
    addiu $a2, $t2, 0x1
    sw $s0, 0x0($v0)
    sw $t0, 0x4($v0)
    lui $at, %hi(D_8004A9A4)
    sw $a2, %lo(D_8004A9A4)($at)
    sw $v1, 0x8($v0)
    sw $a0, 0xC($v0)
    slt $v0, $a3, $t0
    bne $v0, $zero, .L800371C4
     lui $v0, 0xFFF
    ori $v0, $v0, 0xFFFF
    sll $v1, $a2, 3
    addu $v1, $v1, $a1
    and $v0, $t3, $v0
    addu $v0, $v0, $t1
    addu $v0, $v0, $t0
    lui $a0, 0x8000
    or $v0, $v0, $a0
    lw $a1, 0x0($v1)
    lw $a0, 0x4($v1)
    sw $v0, 0x0($v1)
    subu $v0, $a3, $t0
    sw $v0, 0x4($v1)
    addiu $v0, $t2, 0x2
    lui $at, %hi(D_8004A9A4)
    sw $v0, %lo(D_8004A9A4)($at)
    j .L800371C0
     sw $a1, 0x8($v1)
.L80037128:
    beq $v0, $zero, .L80037150
     lui $a2, 0xFFF
    lui $v0, %hi(D_8004A9A0)
    lw $v0, %lo(D_8004A9A0)($v0)
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    addiu $v0, $v0, -0x1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800371D0
     addiu $v0, $zero, -0x1
.L80037150:
    lui $a0, %hi(D_8004A9A8)
    lw $a0, %lo(D_8004A9A8)($a0)
    sll $v0, $t2, 3
    addu $v0, $v0, $a0
    lw $v1, 0x0($v0)
    ori $a2, $a2, 0xFFFF
    sw $t0, 0x4($v0)
    and $v1, $v1, $a2
    sw $v1, 0x0($v0)
    slt $v0, $t0, $a3
    beq $v0, $zero, .L800371C4
     and $v0, $t3, $a2
    lui $a1, %hi(D_8004A9A4)
    lw $a1, %lo(D_8004A9A4)($a1)
    addu $v0, $v0, $t0
    sll $v1, $a1, 3
    addu $v1, $v1, $a0
    lui $a0, 0x8000
    lw $a2, 0x0($v1)
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    subu $v0, $a3, $t0
    lw $a0, 0x4($v1)
    addiu $a1, $a1, 0x1
    sw $v0, 0x4($v1)
    lui $at, %hi(D_8004A9A4)
    sw $a1, %lo(D_8004A9A4)($at)
    sw $a2, 0x8($v1)
.L800371C0:
    sw $a0, 0xC($v1)
.L800371C4:
    jal _spu_gcSPU
     nop
    addu $v0, $s0, $zero
.L800371D0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800371E4 SpuMalloc
.section .text.SpuMalloc, "ax", @progbits
.globl SpuMalloc
SpuMalloc:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(D_8004A4E8)
    lw $v0, %lo(D_8004A4E8)($v0)
    addu $t0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    bne $v0, $zero, .L80037214
     sw $s0, 0x10($sp)
    j .L80037230
     addu $s2, $zero, $zero
.L80037214:
    lui $v0, 0x1
    lui $v1, %hi(D_8004A4EC)
    lw $v1, %lo(D_8004A4EC)($v1)
    lui $a0, %hi(D_8004A96C)
    lw $a0, %lo(D_8004A96C)($a0)
    subu $v0, $v0, $v1
    sllv $s2, $v0, $a0
.L80037230:
    lui $a0, %hi(D_8004A974)
    lw $a0, %lo(D_8004A974)($a0)
    nop
    nor $a3, $zero, $a0
    and $v0, $s1, $a3
    beq $v0, $zero, .L80037250
     addu $a2, $s1, $zero
    addu $a2, $s1, $a0
.L80037250:
    addu $s0, $t0, $zero
    lui $v1, %hi(D_8004A96C)
    lw $v1, %lo(D_8004A96C)($v1)
    addu $a1, $s0, $zero
    and $v0, $s0, $a3
    srav $s1, $a2, $v1
    beq $v0, $zero, .L80037274
     sllv $s1, $s1, $v1
    addu $a1, $s0, $a0
.L80037274:
    srav $s0, $a1, $v1
    sllv $s0, $s0, $v1
    slti $v0, $s0, 0x1010
    bne $v0, $zero, .L80037480
     addiu $v0, $zero, -0x1
    addu $a3, $s0, $s1
    lui $v0, 0x1
    sllv $v0, $v0, $v1
    subu $v0, $v0, $s2
    slt $v0, $v0, $a3
    bne $v0, $zero, .L80037480
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_8004A9A8)
    lw $a0, %lo(D_8004A9A8)($a0)
    nop
    lw $v0, 0x0($a0)
    lui $t0, 0x4000
    and $v0, $v0, $t0
    beq $v0, $zero, .L80037378
     addiu $a1, $s0, -0x1010
    lw $v0, 0x4($a0)
    nop
    addiu $v0, $v0, 0x1010
    subu $v0, $v0, $s0
    blez $a1, .L80037328
     subu $a2, $v0, $s1
    lui $v0, %hi(D_8004A9A0)
    lw $v0, %lo(D_8004A9A0)($v0)
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    addiu $v0, $v0, -0x2
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80037480
     addiu $v0, $zero, -0x1
    lui $v0, 0x8000
    ori $v0, $v0, 0x1010
    sw $v0, 0x0($a0)
    or $v0, $a3, $t0
    sw $v0, 0x10($a0)
    ori $v0, $zero, 0x2
    sw $a1, 0x4($a0)
    sw $s0, 0x8($a0)
    sw $s1, 0xC($a0)
    j .L80037360
     sw $a2, 0x14($a0)
.L80037328:
    lui $v0, %hi(D_8004A9A0)
    lw $v0, %lo(D_8004A9A0)($v0)
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    addiu $v0, $v0, -0x1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80037480
     addiu $v0, $zero, -0x1
    or $v0, $a3, $t0
    sw $v0, 0x8($a0)
    ori $v0, $zero, 0x1
    sw $s0, 0x0($a0)
    sw $s1, 0x4($a0)
    sw $a2, 0xC($a0)
.L80037360:
    lui $at, %hi(D_8004A9A4)
    sw $v0, %lo(D_8004A9A4)($at)
    j .L80037474
     nop
.L80037370:
    j .L80037480
     addiu $v0, $zero, -0x1
.L80037378:
    jal _spu_gcSPU
     nop
    addu $a0, $zero, $zero
    lui $a3, 0xFFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0x4000
.L80037390:
    lui $v1, %hi(D_8004A9A8)
    lw $v1, %lo(D_8004A9A8)($v1)
    sll $v0, $a0, 3
    addu $v1, $v0, $v1
    lw $a1, 0x0($v1)
    nop
    bgez $a1, .L80037440
     and $v0, $a1, $t0
    and $a1, $a1, $a3
    sltu $v0, $s0, $a1
    bne $v0, $zero, .L80037424
     nop
    lw $v0, 0x4($v1)
    nop
    addu $v0, $a1, $v0
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800373EC
     nop
    lw $v0, 0x8($v1)
    nop
    and $v0, $v0, $t0
    beq $v0, $zero, .L80037448
     nop
.L800373EC:
    lui $v0, %hi(D_8004A9A8)
    lw $v0, %lo(D_8004A9A8)($v0)
    sll $v1, $a0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    lw $v1, 0x4($v1)
    and $v0, $v0, $a3
    subu $v0, $s0, $v0
    subu $a2, $v1, $v0
    slt $v0, $a2, $s1
    bne $v0, $zero, .L80037448
     addu $a1, $s0, $zero
    j .L80037468
     nop
.L80037424:
    lw $a2, 0x4($v1)
    nop
    slt $v0, $a2, $s1
    beq $v0, $zero, .L80037468
     nop
    j .L80037390
     addiu $a0, $a0, 0x1
.L80037440:
    bne $v0, $zero, .L80037450
     nop
.L80037448:
    j .L80037390
     addiu $a0, $a0, 0x1
.L80037450:
    lw $v0, 0x4($v1)
    nop
    subu $a2, $v0, $s2
    slt $v0, $a2, $s1
    bne $v0, $zero, .L80037370
     and $a1, $a1, $a3
.L80037468:
    jal func_80036E88
     addu $a2, $s1, $zero
    addu $s0, $v0, $zero
.L80037474:
    jal _spu_gcSPU
     nop
    addu $v0, $s0, $zero
.L80037480:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003749C _spu_gcSPU
.section .text._spu_gcSPU, "ax", @progbits
.globl _spu_gcSPU
_spu_gcSPU:
    lui $v0, %hi(D_8004A9A4)
    lw $v0, %lo(D_8004A9A4)($v0)
    nop
    bltz $v0, .L8003757C
     addu $t1, $zero, $zero
    lui $t4, 0x8000
    lui $t2, 0x2FFF
    ori $t2, $t2, 0xFFFF
    lui $t3, 0xFFF
    lui $t0, %hi(D_8004A9A8)
    lw $t0, %lo(D_8004A9A8)($t0)
    ori $t3, $t3, 0xFFFF
    addu $a3, $t0, $zero
.L800374D0:
    lw $v0, 0x0($a3)
    nop
    and $v0, $v0, $t4
    beq $v0, $zero, .L80037554
     addiu $a2, $t1, 0x1
    sll $v0, $a2, 3
    addu $v1, $v0, $t0
.L800374EC:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $t2, .L80037504
     addiu $v1, $v1, 0x8
    j .L800374EC
     addiu $a2, $a2, 0x1
.L80037504:
    sll $v0, $a2, 3
    addu $a1, $v0, $t0
    lw $v1, 0x0($a1)
    nop
    and $v0, $v1, $t4
    beq $v0, $zero, .L80037554
     and $v0, $v1, $t3
    lw $v1, 0x0($a3)
    lw $a0, 0x4($a3)
    and $v1, $v1, $t3
    addu $v1, $v1, $a0
    bne $v0, $v1, .L80037554
     nop
    sw $t2, 0x0($a1)
    lw $v0, 0x4($a3)
    lw $v1, 0x4($a1)
    nop
    addu $v0, $v0, $v1
    j .L8003755C
     sw $v0, 0x4($a3)
.L80037554:
    addiu $a3, $a3, 0x8
    addiu $t1, $t1, 0x1
.L8003755C:
    lui $v0, %hi(D_8004A9A4)
    lw $v0, %lo(D_8004A9A4)($v0)
    nop
    slt $v0, $v0, $t1
    beq $v0, $zero, .L800374D0
     nop
    lui $v0, %hi(D_8004A9A4)
    lw $v0, %lo(D_8004A9A4)($v0)
.L8003757C:
    nop
    bltz $v0, .L800375C0
     addu $t1, $zero, $zero
    lui $a1, 0x2FFF
    ori $a1, $a1, 0xFFFF
    addu $a0, $v0, $zero
    lui $v1, %hi(D_8004A9A8)
    lw $v1, %lo(D_8004A9A8)($v1)
.L8003759C:
    nop
    lw $v0, 0x4($v1)
    nop
    bne $v0, $zero, .L800375B4
     addiu $t1, $t1, 0x1
    sw $a1, 0x0($v1)
.L800375B4:
    slt $v0, $a0, $t1
    beq $v0, $zero, .L8003759C
     addiu $v1, $v1, 0x8
.L800375C0:
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    nop
    bltz $v1, .L80037688
     addu $t1, $zero, $zero
    lui $t6, 0x4000
    lui $t4, 0xFFF
    lui $t5, %hi(D_8004A9A8)
    lw $t5, %lo(D_8004A9A8)($t5)
    ori $t4, $t4, 0xFFFF
    addu $t2, $t5, $zero
.L800375EC:
    lw $v0, 0x0($t2)
    nop
    and $v0, $v0, $t6
    bne $v0, $zero, .L80037688
     nop
    addiu $a2, $t1, 0x1
    slt $v0, $v1, $a2
    bne $v0, $zero, .L80037670
     sll $v0, $a2, 3
    addu $t0, $t2, $zero
    lui $t3, %hi(D_8004A9A4)
    lw $t3, %lo(D_8004A9A4)($t3)
    addu $a0, $v0, $t5
.L80037620:
    lw $a1, 0x0($a0)
    nop
    and $v0, $a1, $t6
    bne $v0, $zero, .L80037670
     and $v0, $a1, $t4
    lw $a3, 0x0($t0)
    nop
    and $v1, $a3, $t4
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L80037664
     addiu $a2, $a2, 0x1
    sw $a1, 0x0($t0)
    lw $v0, 0x4($a0)
    lw $v1, 0x4($t0)
    sw $v0, 0x4($t0)
    sw $a3, 0x0($a0)
    sw $v1, 0x4($a0)
.L80037664:
    slt $v0, $t3, $a2
    beq $v0, $zero, .L80037620
     addiu $a0, $a0, 0x8
.L80037670:
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    addiu $t1, $t1, 0x1
    slt $v0, $v1, $t1
    beq $v0, $zero, .L800375EC
     addiu $t2, $t2, 0x8
.L80037688:
    lui $a1, %hi(D_8004A9A4)
    lw $a1, %lo(D_8004A9A4)($a1)
    nop
    bltz $a1, .L8003770C
     addu $t1, $zero, $zero
    lui $t0, 0x4000
    lui $a3, 0x2FFF
    lui $a2, %hi(D_8004A9A8)
    lw $a2, %lo(D_8004A9A8)($a2)
    ori $a3, $a3, 0xFFFF
    addu $a0, $a2, $zero
.L800376B4:
    lw $v1, 0x0($a0)
    nop
    and $v0, $v1, $t0
    bne $v0, $zero, .L8003770C
     nop
    bne $v1, $a3, .L800376F4
     sll $v0, $a1, 3
    addu $v0, $v0, $a2
    lw $v1, 0x0($v0)
    nop
    sw $v1, 0x0($a0)
    lw $v0, 0x4($v0)
    lui $at, %hi(D_8004A9A4)
    sw $t1, %lo(D_8004A9A4)($at)
    j .L8003770C
     sw $v0, 0x4($a0)
.L800376F4:
    lui $a1, %hi(D_8004A9A4)
    lw $a1, %lo(D_8004A9A4)($a1)
    addiu $t1, $t1, 0x1
    slt $v0, $a1, $t1
    beq $v0, $zero, .L800376B4
     addiu $a0, $a0, 0x8
.L8003770C:
    lui $v0, %hi(D_8004A9A4)
    lw $v0, %lo(D_8004A9A4)($v0)
    nop
    addiu $t1, $v0, -0x1
    bltz $t1, .L80037794
     sll $v0, $t1, 3
    lui $t0, 0x8000
    lui $a2, 0xFFF
    ori $a2, $a2, 0xFFFF
    lui $a3, 0x4000
    lui $a1, %hi(D_8004A9A8)
    lw $a1, %lo(D_8004A9A8)($a1)
    nop
    addu $a0, $v0, $a1
.L80037744:
    lw $v1, 0x0($a0)
    nop
    and $v0, $v1, $t0
    beq $v0, $zero, .L80037794
     and $v0, $v1, $a2
    lui $v1, %hi(D_8004A9A4)
    lw $v1, %lo(D_8004A9A4)($v1)
    or $v0, $v0, $a3
    sw $v0, 0x0($a0)
    lw $v0, 0x4($a0)
    lui $at, %hi(D_8004A9A4)
    sw $t1, %lo(D_8004A9A4)($at)
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    lw $v1, 0x4($v1)
    addiu $t1, $t1, -0x1
    addu $v0, $v0, $v1
    sw $v0, 0x4($a0)
    bgez $t1, .L80037744
     addiu $a0, $a0, -0x8
.L80037794:
    jr $ra
     nop

# @library main 8003779C SpuSetNoiseVoice
.section .text.SpuSetNoiseVoice, "ax", @progbits
.globl SpuSetNoiseVoice
SpuSetNoiseVoice:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a2, $zero, 0xCA
    jal _SpuSetAnyVoice
     ori $a3, $zero, 0xCB
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800377C0 _SpuSetAnyVoice
.section .text._SpuSetAnyVoice, "ax", @progbits
.globl _SpuSetAnyVoice
_SpuSetAnyVoice:
    addu $t1, $a0, $zero
    lui $v0, %hi(D_8004A93C)
    lw $v0, %lo(D_8004A93C)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800377EC
     addu $t0, $a1, $zero
    lui $a0, %hi(D_80077C04)
    addiu $a0, $a0, %lo(D_80077C04)
    j .L800377F8
     sll $v0, $a3, 1
.L800377EC:
    lui $a0, %hi(D_8004A944)
    lw $a0, %lo(D_8004A944)($a0)
    sll $v0, $a3, 1
.L800377F8:
    addu $v0, $v0, $a0
    lhu $v1, 0x0($v0)
    sll $v0, $a2, 1
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    andi $v1, $v1, 0xFF
    sll $v1, $v1, 16
    beq $t1, $zero, .L800378E4
     or $t2, $v0, $v1
    ori $v0, $zero, 0x1
    bne $t1, $v0, .L800379BC
     lui $v0, 0xFF
    lui $v0, %hi(D_8004A93C)
    lw $v0, %lo(D_8004A93C)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L8003789C
     sll $v1, $a2, 1
    lui $a1, %hi(D_80077C04)
    addiu $a1, $a1, %lo(D_80077C04)
    addu $v1, $v1, $a1
    sll $a0, $a3, 1
    lhu $v0, 0x0($v1)
    addu $a0, $a0, $a1
    or $v0, $v0, $t0
    sh $v0, 0x0($v1)
    srl $v0, $t0, 16
    lhu $v1, 0x0($a0)
    andi $v0, $v0, 0xFF
    or $v1, $v1, $v0
    addiu $v0, $a2, -0xC6
    sra $v0, $v0, 1
    sh $v1, 0x0($a0)
    lui $v1, %hi(D_8004A508)
    lw $v1, %lo(D_8004A508)($v1)
    sllv $v0, $t1, $v0
    or $v0, $v0, $v1
    lui $at, %hi(D_8004A508)
    sw $v0, %lo(D_8004A508)($at)
    j .L800378D4
     lui $v0, 0xFF
.L8003789C:
    lui $a1, %hi(D_8004A944)
    lw $a1, %lo(D_8004A944)($a1)
    sll $a0, $a3, 1
    addu $v1, $v1, $a1
    lhu $v0, 0x0($v1)
    addu $a0, $a0, $a1
    or $v0, $v0, $t0
    sh $v0, 0x0($v1)
    srl $v0, $t0, 16
    lhu $v1, 0x0($a0)
    andi $v0, $v0, 0xFF
    or $v1, $v1, $v0
    sh $v1, 0x0($a0)
    lui $v0, 0xFF
.L800378D4:
    ori $v0, $v0, 0xFFFF
    and $v0, $t0, $v0
    j .L800379B8
     or $t2, $t2, $v0
.L800378E4:
    lui $v0, %hi(D_8004A93C)
    lw $v0, %lo(D_8004A93C)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80037964
     sll $v1, $a2, 1
    lui $a1, %hi(D_80077C04)
    addiu $a1, $a1, %lo(D_80077C04)
    addu $v1, $v1, $a1
    lhu $v0, 0x0($v1)
    nor $a0, $zero, $t0
    and $v0, $v0, $a0
    sll $a0, $a3, 1
    addu $a0, $a0, $a1
    sh $v0, 0x0($v1)
    srl $v0, $t0, 16
    andi $v0, $v0, 0xFF
    lhu $v1, 0x0($a0)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sh $v1, 0x0($a0)
    addiu $v1, $a2, -0xC6
    sra $v1, $v1, 1
    ori $v0, $zero, 0x1
    lui $a0, %hi(D_8004A508)
    lw $a0, %lo(D_8004A508)($a0)
    sllv $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $at, %hi(D_8004A508)
    sw $v0, %lo(D_8004A508)($at)
    j .L800379A8
     lui $v0, 0xFF
.L80037964:
    lui $a1, %hi(D_8004A944)
    lw $a1, %lo(D_8004A944)($a1)
    nop
    addu $v1, $v1, $a1
    lhu $v0, 0x0($v1)
    nor $a0, $zero, $t0
    and $v0, $v0, $a0
    sll $a0, $a3, 1
    addu $a0, $a0, $a1
    sh $v0, 0x0($v1)
    srl $v0, $t0, 16
    andi $v0, $v0, 0xFF
    lhu $v1, 0x0($a0)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sh $v1, 0x0($a0)
    lui $v0, 0xFF
.L800379A8:
    ori $v0, $v0, 0xFFFF
    and $v0, $t0, $v0
    nor $v0, $zero, $v0
    and $t2, $t2, $v0
.L800379B8:
    lui $v0, 0xFF
.L800379BC:
    ori $v0, $v0, 0xFFFF
    jr $ra
     and $v0, $t2, $v0

# @library main 800379C8 SpuSetNoiseClock
.section .text.SpuSetNoiseClock, "ax", @progbits
.globl SpuSetNoiseClock
SpuSetNoiseClock:
    addu $v0, $a0, $zero
    bgez $v0, .L800379DC
     addu $a1, $v0, $zero
    j .L800379EC
     addu $a1, $zero, $zero
.L800379DC:
    slti $v0, $a1, 0x40
    bne $v0, $zero, .L800379EC
     nop
    ori $a1, $zero, 0x3F
.L800379EC:
    lui $a0, %hi(D_8004A944)
    lw $a0, %lo(D_8004A944)($a0)
    andi $v0, $a1, 0x3F
    lhu $v1, 0x1AA($a0)
    sll $v0, $v0, 8
    andi $v1, $v1, 0xC0FF
    or $v1, $v1, $v0
    addu $v0, $a1, $zero
    sh $v1, 0x1AA($a0)
    jr $ra
     nop

# @library main 80037A18 SpuRead
.section .text.SpuRead, "ax", @progbits
.globl SpuRead
SpuRead:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $v0, 0x7
    ori $v0, $v0, 0xEFF0
    sltu $v0, $v0, $s0
    beq $v0, $zero, .L80037A40
     sw $ra, 0x14($sp)
    lui $s0, 0x7
    ori $s0, $s0, 0xEFF0
.L80037A40:
    jal _spu_Fr
     addu $a1, $s0, $zero
    lui $v0, %hi(D_8004A97C)
    lw $v0, %lo(D_8004A97C)($v0)
    nop
    bne $v0, $zero, .L80037A64
     addu $v0, $s0, $zero
    lui $at, %hi(D_8004A978)
    sw $zero, %lo(D_8004A978)($at)
.L80037A64:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80037A78 SpuSetReverb
.section .text.SpuSetReverb, "ax", @progbits
.globl SpuSetReverb
SpuSetReverb:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $s0, $zero, .L80037AA0
     sw $ra, 0x14($sp)
    ori $v0, $zero, 0x1
    beq $s0, $v0, .L80037AC0
     nop
    j .L80037B2C
     nop
.L80037AA0:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    lui $at, %hi(D_8004A4E4)
    sw $zero, %lo(D_8004A4E4)($at)
    j .L80037B28
     andi $v1, $v1, 0xFF7F
.L80037AC0:
    lui $v0, %hi(D_8004A4E8)
    lw $v0, %lo(D_8004A4E8)($v0)
    nop
    beq $v0, $s0, .L80037B0C
     nop
    lui $a0, %hi(D_8004A4EC)
    lw $a0, %lo(D_8004A4EC)($a0)
    jal _SpuIsInAllocateArea_
     nop
    beq $v0, $zero, .L80037B0C
     nop
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    lui $at, %hi(D_8004A4E4)
    sw $zero, %lo(D_8004A4E4)($at)
    j .L80037B28
     andi $v1, $v1, 0xFF7F
.L80037B0C:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    lui $at, %hi(D_8004A4E4)
    sw $s0, %lo(D_8004A4E4)($at)
    ori $v1, $v1, 0x80
.L80037B28:
    sh $v1, 0x1AA($v0)
.L80037B2C:
    lui $v0, %hi(D_8004A4E4)
    lw $v0, %lo(D_8004A4E4)($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80037B48 _SpuIsInAllocateArea
.section .text._SpuIsInAllocateArea, "ax", @progbits
.globl _SpuIsInAllocateArea
_SpuIsInAllocateArea:
    lui $v0, %hi(D_8004A9A8)
    lw $v0, %lo(D_8004A9A8)($v0)
    nop
    bne $v0, $zero, .L80037B64
     lui $t0, 0x8000
    j .L80037BC0
     addu $v0, $zero, $zero
.L80037B64:
    lui $a3, 0x4000
    lui $a2, 0xFFF
    ori $a2, $a2, 0xFFFF
    addu $a1, $v0, $zero
.L80037B74:
    lw $v1, 0x0($a1)
    nop
    and $v0, $v1, $t0
    bne $v0, $zero, .L80037BB4
     and $v0, $v1, $a3
    bne $v0, $zero, .L80037BBC
     and $v1, $v1, $a2
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L80037BC0
     ori $v0, $zero, 0x1
    lw $v0, 0x4($a1)
    nop
    addu $v0, $v1, $v0
    sltu $v0, $a0, $v0
    bne $v0, $zero, .L80037BC0
     ori $v0, $zero, 0x1
.L80037BB4:
    j .L80037B74
     addiu $a1, $a1, 0x8
.L80037BBC:
    addu $v0, $zero, $zero
.L80037BC0:
    jr $ra
     nop

# @library main 80037BC8 _SpuIsInAllocateArea_
.section .text._SpuIsInAllocateArea_, "ax", @progbits
.globl _SpuIsInAllocateArea_
_SpuIsInAllocateArea_:
    lui $v0, %hi(D_8004A96C)
    lw $v0, %lo(D_8004A96C)($v0)
    lui $v1, %hi(D_8004A9A8)
    lw $v1, %lo(D_8004A9A8)($v1)
    nop
    bne $v1, $zero, .L80037BEC
     sllv $a0, $a0, $v0
    j .L80037C4C
     addu $v0, $zero, $zero
.L80037BEC:
    lui $t0, 0x8000
    lui $a3, 0x4000
    lui $a2, 0xFFF
    ori $a2, $a2, 0xFFFF
    addu $a1, $v1, $zero
.L80037C00:
    lw $v1, 0x0($a1)
    nop
    and $v0, $v1, $t0
    bne $v0, $zero, .L80037C40
     and $v0, $v1, $a3
    bne $v0, $zero, .L80037C48
     and $v1, $v1, $a2
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L80037C4C
     ori $v0, $zero, 0x1
    lw $v0, 0x4($a1)
    nop
    addu $v0, $v1, $v0
    sltu $v0, $a0, $v0
    bne $v0, $zero, .L80037C4C
     ori $v0, $zero, 0x1
.L80037C40:
    j .L80037C00
     addiu $a1, $a1, 0x8
.L80037C48:
    addu $v0, $zero, $zero
.L80037C4C:
    jr $ra
     nop

# @library main 80037C54 SpuSetReverbModeParam
.section .text.SpuSetReverbModeParam, "ax", @progbits
.globl SpuSetReverbModeParam
SpuSetReverbModeParam:
    addiu $sp, $sp, -0x90
    sw $s2, 0x70($sp)
    addu $s2, $a0, $zero
    sw $s7, 0x84($sp)
    addu $s7, $zero, $zero
    sw $s4, 0x78($sp)
    addu $s4, $zero, $zero
    sw $s6, 0x80($sp)
    addu $s6, $zero, $zero
    sw $ra, 0x8C($sp)
    sw $fp, 0x88($sp)
    sw $s5, 0x7C($sp)
    sw $s3, 0x74($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sw $zero, 0x58($sp)
    lw $s3, 0x0($s2)
    addu $fp, $zero, $zero
    sltiu $s5, $s3, 0x1
    bne $s5, $zero, .L80037CB4
     sw $zero, 0x10($sp)
    andi $v0, $s3, 0x1
    beq $v0, $zero, .L80037DD4
     nop
.L80037CB4:
    lw $s0, 0x4($s2)
    nop
    andi $v0, $s0, 0x100
    beq $v0, $zero, .L80037CD4
     addiu $v0, $zero, -0x101
    and $s0, $s0, $v0
    ori $t0, $zero, 0x1
    sw $t0, 0x58($sp)
.L80037CD4:
    sltiu $v0, $s0, 0xA
    beq $v0, $zero, .L80037D04
     sll $v0, $s0, 2
    lui $at, %hi(D_8004A9AC)
    addu $at, $at, $v0
    lw $a0, %lo(D_8004A9AC)($at)
    lui $s1, %hi(D_8004A9AC)
    addiu $s1, $s1, %lo(D_8004A9AC)
    jal _SpuIsInAllocateArea_
     nop
    beq $v0, $zero, .L80037D0C
     ori $s4, $zero, 0x1
.L80037D04:
    j .L80038130
     addiu $v0, $zero, -0x1
.L80037D0C:
    addiu $a2, $sp, 0x10
    ori $a1, $zero, 0x43
    lui $at, %hi(D_8004A4F4)
    sw $s0, %lo(D_8004A4F4)($at)
    lui $v1, %hi(D_8004A4F4)
    lw $v1, %lo(D_8004A4F4)($v1)
    addiu $a3, $zero, -0x1
    sll $a0, $v1, 2
    addu $a0, $a0, $s1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8004A9FC)
    addiu $v1, $v1, %lo(D_8004A9FC)
    lw $a0, 0x0($a0)
    addu $v1, $v0, $v1
    lui $at, %hi(D_8004A4EC)
    sw $a0, %lo(D_8004A4EC)($at)
.L80037D54:
    lbu $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a1, $a1, -0x1
    sb $v0, 0x0($a2)
    bne $a1, $a3, .L80037D54
     addiu $a2, $a2, 0x1
    lui $v1, %hi(D_8004A4F4)
    lw $v1, %lo(D_8004A4F4)($v1)
    ori $v0, $zero, 0x7
    beq $v1, $v0, .L80037D90
     ori $v0, $zero, 0x8
    beq $v1, $v0, .L80037DAC
     ori $v0, $zero, 0x7F
    j .L80037DC4
     nop
.L80037D90:
    ori $v0, $zero, 0x7F
    lui $at, %hi(D_8004A500)
    sw $v0, %lo(D_8004A500)($at)
    lui $at, %hi(D_8004A4FC)
    sw $v0, %lo(D_8004A4FC)($at)
    j .L80037DD4
     nop
.L80037DAC:
    lui $at, %hi(D_8004A500)
    sw $zero, %lo(D_8004A500)($at)
    lui $at, %hi(D_8004A4FC)
    sw $v0, %lo(D_8004A4FC)($at)
    j .L80037DD4
     nop
.L80037DC4:
    lui $at, %hi(D_8004A500)
    sw $zero, %lo(D_8004A500)($at)
    lui $at, %hi(D_8004A4FC)
    sw $zero, %lo(D_8004A4FC)($at)
.L80037DD4:
    bne $s5, $zero, .L80037DE4
     andi $v0, $s3, 0x8
    beq $v0, $zero, .L80037F00
     nop
.L80037DE4:
    lui $v1, %hi(D_8004A4F4)
    lw $v1, %lo(D_8004A4F4)($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L80037EF8
     slti $v0, $v1, 0x7
    bne $v0, $zero, .L80037EF8
     nop
    bne $s4, $zero, .L80037E5C
     ori $s6, $zero, 0x1
    addiu $a1, $sp, 0x10
    ori $a0, $zero, 0x43
    lui $v0, %hi(D_8004A4F4)
    lw $v0, %lo(D_8004A4F4)($v0)
    addiu $a2, $zero, -0x1
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_8004A9FC)
    addiu $v0, $v0, %lo(D_8004A9FC)
    addu $v1, $v1, $v0
.L80037E38:
    lbu $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($a1)
    bne $a0, $a2, .L80037E38
     addiu $a1, $a1, 0x1
    lui $v0, 0xC01
    ori $v0, $v0, 0x1C00
    sw $v0, 0x10($sp)
.L80037E5C:
    lui $a2, 0x8102
    lw $a0, 0xC($s2)
    ori $a2, $a2, 0x409
    sll $v1, $a0, 13
    mult $v1, $a2
    mfhi $v0
    sll $a1, $a0, 12
    nop
    mult $a1, $a2
    lui $at, %hi(D_8004A4FC)
    sw $a0, %lo(D_8004A4FC)($at)
    lhu $a0, 0x14($sp)
    addu $v0, $v0, $v1
    sra $v0, $v0, 6
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x28($sp)
    lhu $v0, 0x16($sp)
    lhu $a0, 0x36($sp)
    mfhi $v1
    addu $v1, $v1, $a1
    sra $v1, $v1, 6
    sra $a1, $a1, 31
    subu $v1, $v1, $a1
    subu $v0, $v1, $v0
    sh $v0, 0x2A($sp)
    lhu $v0, 0x2E($sp)
    addu $a0, $v1, $a0
    sh $a0, 0x34($sp)
    addu $v0, $v1, $v0
    sh $v0, 0x2C($sp)
    lhu $v0, 0x4C($sp)
    lhu $a0, 0x4E($sp)
    addu $v0, $v1, $v0
    addu $v1, $v1, $a0
    sh $v0, 0x48($sp)
    j .L80037F00
     sh $v1, 0x4A($sp)
.L80037EF8:
    lui $at, %hi(D_8004A4FC)
    sw $zero, %lo(D_8004A4FC)($at)
.L80037F00:
    bne $s5, $zero, .L80037F10
     andi $v0, $s3, 0x10
    beq $v0, $zero, .L80037FE0
     nop
.L80037F10:
    lui $v1, %hi(D_8004A4F4)
    lw $v1, %lo(D_8004A4F4)($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L80037FD8
     slti $v0, $v1, 0x7
    bne $v0, $zero, .L80037FD8
     nop
    bne $s4, $zero, .L80037F98
     ori $fp, $zero, 0x1
    bne $s6, $zero, .L80037F88
     addiu $a1, $sp, 0x10
    ori $a0, $zero, 0x43
    lui $v0, %hi(D_8004A4F4)
    lw $v0, %lo(D_8004A4F4)($v0)
    addiu $a2, $zero, -0x1
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_8004A9FC)
    addiu $v0, $v0, %lo(D_8004A9FC)
    addu $v1, $v1, $v0
.L80037F68:
    lbu $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($a1)
    bne $a0, $a2, .L80037F68
     addiu $a1, $a1, 0x1
    j .L80037F94
     ori $v0, $zero, 0x80
.L80037F88:
    lw $v0, 0x10($sp)
    nop
    ori $v0, $v0, 0x80
.L80037F94:
    sw $v0, 0x10($sp)
.L80037F98:
    lui $a0, 0x8102
    lw $v0, 0x10($s2)
    ori $a0, $a0, 0x409
    sll $v1, $v0, 7
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    lui $at, %hi(D_8004A500)
    sw $v0, %lo(D_8004A500)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 6
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    j .L80037FE0
     sh $v0, 0x22($sp)
.L80037FD8:
    lui $at, %hi(D_8004A500)
    sw $zero, %lo(D_8004A500)($at)
.L80037FE0:
    beq $s4, $zero, .L80038024
     nop
    lui $a0, %hi(D_8004A944)
    lw $a0, %lo(D_8004A944)($a0)
    nop
    lhu $v0, 0x1AA($a0)
    nop
    srl $v0, $v0, 7
    andi $s7, $v0, 0x1
    beq $s7, $zero, .L8003808C
     nop
    lhu $v1, 0x1AA($a0)
    nop
    andi $v1, $v1, 0xFF7F
    sh $v1, 0x1AA($a0)
    j .L8003808C
     nop
.L80038024:
    bne $s5, $zero, .L80038034
     andi $v0, $s3, 0x2
    beq $v0, $zero, .L80038054
     nop
.L80038034:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    lhu $v1, 0x8($s2)
    nop
    sh $v1, 0x184($v0)
    lhu $v0, 0x8($s2)
    lui $at, %hi(D_8004A4F8)
    sh $v0, %lo(D_8004A4F8)($at)
.L80038054:
    bne $s5, $zero, .L80038064
     andi $v0, $s3, 0x4
    beq $v0, $zero, .L800380B0
     nop
.L80038064:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    lhu $v1, 0xA($s2)
    nop
    sh $v1, 0x186($v0)
    lhu $v0, 0xA($s2)
    lui $at, %hi(D_8004A4FA)
    sh $v0, %lo(D_8004A4FA)($at)
    j .L800380B0
     nop
.L8003808C:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    sh $zero, 0x184($v0)
    sh $zero, 0x186($v0)
    lui $at, %hi(D_8004A4F8)
    sh $zero, %lo(D_8004A4F8)($at)
    lui $at, %hi(D_8004A4FA)
    sh $zero, %lo(D_8004A4FA)($at)
.L800380B0:
    bne $s4, $zero, .L800380C8
     nop
    bne $s6, $zero, .L800380C8
     nop
    beq $fp, $zero, .L800380D0
     nop
.L800380C8:
    jal _spu_setReverbAttr
     addiu $a0, $sp, 0x10
.L800380D0:
    lw $t0, 0x58($sp)
    nop
    beq $t0, $zero, .L800380F0
     nop
    lui $a0, %hi(D_8004A4F4)
    lw $a0, %lo(D_8004A4F4)($a0)
    jal SpuClearReverbWorkArea
     nop
.L800380F0:
    beq $s4, $zero, .L8003812C
     ori $a0, $zero, 0xD1
    lui $a1, %hi(D_8004A4EC)
    lw $a1, %lo(D_8004A4EC)($a1)
    jal _spu_FsetRXX
     addu $a2, $zero, $zero
    beq $s7, $zero, .L80038130
     addu $v0, $zero, $zero
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x80
    sh $v1, 0x1AA($v0)
.L8003812C:
    addu $v0, $zero, $zero
.L80038130:
    lw $ra, 0x8C($sp)
    lw $fp, 0x88($sp)
    lw $s7, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @library main 80038164 _spu_setReverbAttr
.section .text._spu_setReverbAttr, "ax", @progbits
.globl _spu_setReverbAttr
_spu_setReverbAttr:
    lw $a1, 0x0($a0)
    nop
    sltiu $a2, $a1, 0x1
    bne $a2, $zero, .L80038180
     andi $v0, $a1, 0x1
    beq $v0, $zero, .L80038194
     nop
.L80038180:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x4($a0)
    nop
    sh $v0, 0x1C0($v1)
.L80038194:
    bne $a2, $zero, .L800381A4
     andi $v0, $a1, 0x2
    beq $v0, $zero, .L800381B8
     nop
.L800381A4:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x6($a0)
    nop
    sh $v0, 0x1C2($v1)
.L800381B8:
    bne $a2, $zero, .L800381C8
     andi $v0, $a1, 0x4
    beq $v0, $zero, .L800381DC
     nop
.L800381C8:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x8($a0)
    nop
    sh $v0, 0x1C4($v1)
.L800381DC:
    bne $a2, $zero, .L800381EC
     andi $v0, $a1, 0x8
    beq $v0, $zero, .L80038200
     nop
.L800381EC:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0xA($a0)
    nop
    sh $v0, 0x1C6($v1)
.L80038200:
    bne $a2, $zero, .L80038210
     andi $v0, $a1, 0x10
    beq $v0, $zero, .L80038224
     nop
.L80038210:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0xC($a0)
    nop
    sh $v0, 0x1C8($v1)
.L80038224:
    bne $a2, $zero, .L80038234
     andi $v0, $a1, 0x20
    beq $v0, $zero, .L80038248
     nop
.L80038234:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0xE($a0)
    nop
    sh $v0, 0x1CA($v1)
.L80038248:
    bne $a2, $zero, .L80038258
     andi $v0, $a1, 0x40
    beq $v0, $zero, .L8003826C
     nop
.L80038258:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x1CC($v1)
.L8003826C:
    bne $a2, $zero, .L8003827C
     andi $v0, $a1, 0x80
    beq $v0, $zero, .L80038290
     nop
.L8003827C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x1CE($v1)
.L80038290:
    bne $a2, $zero, .L800382A0
     andi $v0, $a1, 0x100
    beq $v0, $zero, .L800382B4
     nop
.L800382A0:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x14($a0)
    nop
    sh $v0, 0x1D0($v1)
.L800382B4:
    bne $a2, $zero, .L800382C4
     andi $v0, $a1, 0x200
    beq $v0, $zero, .L800382D8
     nop
.L800382C4:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x16($a0)
    nop
    sh $v0, 0x1D2($v1)
.L800382D8:
    bne $a2, $zero, .L800382E8
     andi $v0, $a1, 0x400
    beq $v0, $zero, .L800382FC
     nop
.L800382E8:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x18($a0)
    nop
    sh $v0, 0x1D4($v1)
.L800382FC:
    bne $a2, $zero, .L8003830C
     andi $v0, $a1, 0x800
    beq $v0, $zero, .L80038320
     nop
.L8003830C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x1A($a0)
    nop
    sh $v0, 0x1D6($v1)
.L80038320:
    bne $a2, $zero, .L80038330
     andi $v0, $a1, 0x1000
    beq $v0, $zero, .L80038344
     nop
.L80038330:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x1C($a0)
    nop
    sh $v0, 0x1D8($v1)
.L80038344:
    bne $a2, $zero, .L80038354
     andi $v0, $a1, 0x2000
    beq $v0, $zero, .L80038368
     nop
.L80038354:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x1E($a0)
    nop
    sh $v0, 0x1DA($v1)
.L80038368:
    bne $a2, $zero, .L80038378
     andi $v0, $a1, 0x4000
    beq $v0, $zero, .L8003838C
     nop
.L80038378:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x20($a0)
    nop
    sh $v0, 0x1DC($v1)
.L8003838C:
    bne $a2, $zero, .L8003839C
     andi $v0, $a1, 0x8000
    beq $v0, $zero, .L800383B0
     nop
.L8003839C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x22($a0)
    nop
    sh $v0, 0x1DE($v1)
.L800383B0:
    bne $a2, $zero, .L800383C4
     lui $v0, 0x1
    and $v0, $a1, $v0
    beq $v0, $zero, .L800383D8
     nop
.L800383C4:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x24($a0)
    nop
    sh $v0, 0x1E0($v1)
.L800383D8:
    bne $a2, $zero, .L800383EC
     lui $v0, 0x2
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038400
     nop
.L800383EC:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x26($a0)
    nop
    sh $v0, 0x1E2($v1)
.L80038400:
    bne $a2, $zero, .L80038414
     lui $v0, 0x4
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038428
     nop
.L80038414:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x28($a0)
    nop
    sh $v0, 0x1E4($v1)
.L80038428:
    bne $a2, $zero, .L8003843C
     lui $v0, 0x8
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038450
     nop
.L8003843C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x2A($a0)
    nop
    sh $v0, 0x1E6($v1)
.L80038450:
    bne $a2, $zero, .L80038464
     lui $v0, 0x10
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038478
     nop
.L80038464:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x2C($a0)
    nop
    sh $v0, 0x1E8($v1)
.L80038478:
    bne $a2, $zero, .L8003848C
     lui $v0, 0x20
    and $v0, $a1, $v0
    beq $v0, $zero, .L800384A0
     nop
.L8003848C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x2E($a0)
    nop
    sh $v0, 0x1EA($v1)
.L800384A0:
    bne $a2, $zero, .L800384B4
     lui $v0, 0x40
    and $v0, $a1, $v0
    beq $v0, $zero, .L800384C8
     nop
.L800384B4:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x30($a0)
    nop
    sh $v0, 0x1EC($v1)
.L800384C8:
    bne $a2, $zero, .L800384DC
     lui $v0, 0x80
    and $v0, $a1, $v0
    beq $v0, $zero, .L800384F0
     nop
.L800384DC:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x32($a0)
    nop
    sh $v0, 0x1EE($v1)
.L800384F0:
    bne $a2, $zero, .L80038504
     lui $v0, 0x100
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038518
     nop
.L80038504:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x34($a0)
    nop
    sh $v0, 0x1F0($v1)
.L80038518:
    bne $a2, $zero, .L8003852C
     lui $v0, 0x200
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038540
     nop
.L8003852C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x36($a0)
    nop
    sh $v0, 0x1F2($v1)
.L80038540:
    bne $a2, $zero, .L80038554
     lui $v0, 0x400
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038568
     nop
.L80038554:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x38($a0)
    nop
    sh $v0, 0x1F4($v1)
.L80038568:
    bne $a2, $zero, .L8003857C
     lui $v0, 0x800
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038590
     nop
.L8003857C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x3A($a0)
    nop
    sh $v0, 0x1F6($v1)
.L80038590:
    bne $a2, $zero, .L800385A4
     lui $v0, 0x1000
    and $v0, $a1, $v0
    beq $v0, $zero, .L800385B8
     nop
.L800385A4:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x3C($a0)
    nop
    sh $v0, 0x1F8($v1)
.L800385B8:
    bne $a2, $zero, .L800385CC
     lui $v0, 0x2000
    and $v0, $a1, $v0
    beq $v0, $zero, .L800385E0
     nop
.L800385CC:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x3E($a0)
    nop
    sh $v0, 0x1FA($v1)
.L800385E0:
    bne $a2, $zero, .L800385F4
     lui $v0, 0x4000
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038608
     nop
.L800385F4:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x40($a0)
    nop
    sh $v0, 0x1FC($v1)
.L80038608:
    bne $a2, $zero, .L80038618
     nop
    bgez $a1, .L8003862C
     nop
.L80038618:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x42($a0)
    nop
    sh $v0, 0x1FE($v1)
.L8003862C:
    jr $ra
     nop

# @library main 80038634 SpuGetReverbModeParam
.section .text.SpuGetReverbModeParam, "ax", @progbits
.globl SpuGetReverbModeParam
SpuGetReverbModeParam:
    lui $v0, %hi(D_8004A4F4)
    lw $v0, %lo(D_8004A4F4)($v0)
    nop
    sw $v0, 0x4($a0)
    lui $v0, %hi(D_8004A4FC)
    lw $v0, %lo(D_8004A4FC)($v0)
    nop
    sw $v0, 0xC($a0)
    lui $v0, %hi(D_8004A500)
    lw $v0, %lo(D_8004A500)($v0)
    nop
    sw $v0, 0x10($a0)
    lui $v0, %hi(D_8004A4F8)
    lhu $v0, %lo(D_8004A4F8)($v0)
    nop
    sh $v0, 0x8($a0)
    lui $v0, %hi(D_8004A4FA)
    lhu $v0, %lo(D_8004A4FA)($v0)
    jr $ra
     sh $v0, 0xA($a0)

# @library main 80038684 SpuSetReverbDepth
.section .text.SpuSetReverbDepth, "ax", @progbits
.globl SpuSetReverbDepth
SpuSetReverbDepth:
    lw $a1, 0x0($a0)
    nop
    sltiu $a2, $a1, 0x1
    bne $a2, $zero, .L800386A0
     andi $v0, $a1, 0x2
    beq $v0, $zero, .L800386C0
     nop
.L800386A0:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    lhu $v1, 0x8($a0)
    nop
    sh $v1, 0x184($v0)
    lhu $v0, 0x8($a0)
    lui $at, %hi(D_8004A4F8)
    sh $v0, %lo(D_8004A4F8)($at)
.L800386C0:
    bne $a2, $zero, .L800386D4
     nop
    andi $v0, $a1, 0x4
    beq $v0, $zero, .L800386F4
     nop
.L800386D4:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    lhu $v1, 0xA($a0)
    nop
    sh $v1, 0x186($v0)
    lhu $v0, 0xA($a0)
    lui $at, %hi(D_8004A4FA)
    sh $v0, %lo(D_8004A4FA)($at)
.L800386F4:
    jr $ra
     addu $v0, $zero, $zero

# @library main 800386FC SpuSetReverbVoice
.section .text.SpuSetReverbVoice, "ax", @progbits
.globl SpuSetReverbVoice
SpuSetReverbVoice:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a2, $zero, 0xCC
    jal _SpuSetAnyVoice
     ori $a3, $zero, 0xCD
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038720 SpuClearReverbWorkArea
.section .text.SpuClearReverbWorkArea, "ax", @progbits
.globl SpuClearReverbWorkArea
SpuClearReverbWorkArea:
    addiu $sp, $sp, -0x38
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s5, 0x2C($sp)
    sltiu $v0, $s0, 0xA
    sw $ra, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $zero, 0x10($sp)
    beq $v0, $zero, .L80038778
     addu $s5, $zero, $zero
    lui $v1, %hi(D_8004A9AC)
    addiu $v1, $v1, %lo(D_8004A9AC)
    sll $v0, $s0, 2
    addu $s1, $v0, $v1
    lw $a0, 0x0($s1)
    jal _SpuIsInAllocateArea_
     nop
    beq $v0, $zero, .L80038780
     nop
.L80038778:
    j .L80038894
     addiu $v0, $zero, -0x1
.L80038780:
    bne $s0, $zero, .L800387A4
     lui $v0, 0x1
    lui $v0, %hi(D_8004A96C)
    lw $v0, %lo(D_8004A96C)($v0)
    ori $v1, $zero, 0x10
    sllv $s1, $v1, $v0
    ori $v1, $zero, 0xFFF0
    j .L800387BC
     sllv $s2, $v1, $v0
.L800387A4:
    lw $a0, 0x0($s1)
    lui $v1, %hi(D_8004A96C)
    lw $v1, %lo(D_8004A96C)($v1)
    subu $v0, $v0, $a0
    sllv $s1, $v0, $v1
    sllv $s2, $a0, $v1
.L800387BC:
    lui $s4, %hi(D_8004A960)
    lw $s4, %lo(D_8004A960)($s4)
    ori $v0, $zero, 0x1
    bne $s4, $v0, .L800387DC
     nop
    lui $at, %hi(D_8004A960)
    sw $zero, %lo(D_8004A960)($at)
    ori $s5, $zero, 0x1
.L800387DC:
    lui $v0, %hi(D_8004A97C)
    lw $v0, %lo(D_8004A97C)($v0)
    nop
    beq $v0, $zero, .L80038808
     ori $s3, $zero, 0x1
    lui $v0, %hi(D_8004A97C)
    lw $v0, %lo(D_8004A97C)($v0)
    nop
    sw $v0, 0x10($sp)
    lui $at, %hi(D_8004A97C)
    sw $zero, %lo(D_8004A97C)($at)
.L80038808:
    sltiu $v0, $s1, 0x401
.L8003880C:
    bne $v0, $zero, .L8003881C
     addu $s0, $s1, $zero
    j .L80038820
     ori $s0, $zero, 0x400
.L8003881C:
    addu $s3, $zero, $zero
.L80038820:
    ori $a0, $zero, 0x2
    jal _spu_t
     addu $a1, $s2, $zero
    jal _spu_t
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x3
    lui $a1, %hi(D_8004A53C)
    addiu $a1, $a1, %lo(D_8004A53C)
    jal _spu_t
     addu $a2, $s0, $zero
    lui $a0, %hi(D_8004A4D8)
    lw $a0, %lo(D_8004A4D8)($a0)
    addiu $s1, $s1, -0x400
    jal WaitEvent
     addiu $s2, $s2, 0x400
    bne $s3, $zero, .L8003880C
     sltiu $v0, $s1, 0x401
    beq $s5, $zero, .L80038874
     nop
    lui $at, %hi(D_8004A960)
    sw $s4, %lo(D_8004A960)($at)
.L80038874:
    lw $v0, 0x10($sp)
    nop
    beq $v0, $zero, .L80038894
     addu $v0, $zero, $zero
    lw $v0, 0x10($sp)
    lui $at, %hi(D_8004A97C)
    sw $v0, %lo(D_8004A97C)($at)
    addu $v0, $zero, $zero
.L80038894:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @library main 800388BC SpuSetIRQ
.section .text.SpuSetIRQ, "ax", @progbits
.globl SpuSetIRQ
SpuSetIRQ:
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L800388D4
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x3
    bne $a0, $v0, .L80038954
     ori $v0, $zero, 0x1
.L800388D4:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    andi $v1, $v1, 0xFFBF
    sh $v1, 0x1AA($v0)
    lhu $v0, 0x1AA($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L80038950
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L80038908:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L8003892C
     nop
    lui $a0, %hi(D_800104FC)
    addiu $a0, $a0, %lo(D_800104FC)
    lui $a1, %hi(D_8001050C)
    addiu $a1, $a1, %lo(D_8001050C)
    j .L800389B4
     nop
.L8003892C:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v0, 0x1AA($v0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L80038908
     addiu $v1, $v1, 0x1
    addiu $v1, $v1, -0x1
.L80038950:
    ori $v0, $zero, 0x1
.L80038954:
    beq $a0, $v0, .L80038964
     ori $v0, $zero, 0x3
    bne $a0, $v0, .L800389EC
     addu $v0, $a0, $zero
.L80038964:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x40
    sh $v1, 0x1AA($v0)
    lhu $v0, 0x1AA($v0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800389E8
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L80038998:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L800389C4
     nop
    lui $a0, %hi(D_800104FC)
    addiu $a0, $a0, %lo(D_800104FC)
    lui $a1, %hi(D_8001051C)
    addiu $a1, $a1, %lo(D_8001051C)
.L800389B4:
    jal printf
     nop
    j .L800389EC
     addiu $v0, $zero, -0x1
.L800389C4:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v0, 0x1AA($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L80038998
     addiu $v1, $v1, 0x1
    addiu $v1, $v1, -0x1
.L800389E8:
    addu $v0, $a0, $zero
.L800389EC:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800389FC SpuSetIRQAddr
.section .text.SpuSetIRQAddr, "ax", @progbits
.globl SpuSetIRQAddr
SpuSetIRQAddr:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    lui $v0, 0x7
    ori $v0, $v0, 0xFFF8
    sltu $v0, $v0, $a1
    bne $v0, $zero, .L80038A28
     sw $ra, 0x10($sp)
    jal _spu_FsetRXXa
     ori $a0, $zero, 0xD2
    j .L80038A2C
     nop
.L80038A28:
    addu $v0, $zero, $zero
.L80038A2C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038A3C SpuSetIRQCallback
.section .text.SpuSetIRQCallback, "ax", @progbits
.globl SpuSetIRQCallback
SpuSetIRQCallback:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_8004A980)
    lw $s0, %lo(D_8004A980)($s0)
    nop
    beq $a0, $s0, .L80038A68
     sw $ra, 0x14($sp)
    lui $at, %hi(D_8004A980)
    sw $a0, %lo(D_8004A980)($at)
    jal _SpuCallback
     nop
.L80038A68:
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038A80 _SpuCallback
.section .text._SpuCallback, "ax", @progbits
.globl _SpuCallback
_SpuCallback:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    jal InterruptCallback
     ori $a0, $zero, 0x9
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038AA4 SpuSetKey
.section .text.SpuSetKey, "ax", @progbits
.globl SpuSetKey
SpuSetKey:
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    and $a1, $a1, $v0
    addu $a2, $a1, $zero
    srl $t0, $a1, 16
    beq $a0, $zero, .L80038BB4
     addu $a3, $t0, $zero
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L80038CA0
     nop
    lui $v0, %hi(D_8004A93C)
    lw $v0, %lo(D_8004A93C)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80038B90
     nop
    lui $v0, %hi(D_80077D8C)
    addiu $v0, $v0, %lo(D_80077D8C)
    sh $a2, 0x0($v0)
    lui $at, %hi(D_80077D8E)
    sh $a3, %lo(D_80077D8E)($at)
    lui $v0, %hi(D_8004A508)
    lw $v0, %lo(D_8004A508)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_8004A508)
    sw $v0, %lo(D_8004A508)($at)
    lui $v0, %hi(D_8004A504)
    lw $v0, %lo(D_8004A504)($v0)
    nop
    or $v0, $a1, $v0
    lui $at, %hi(D_8004A504)
    sw $v0, %lo(D_8004A504)($at)
    lui $v0, %hi(D_80077D90)
    lhu $v0, %lo(D_80077D90)($v0)
    nop
    and $v0, $v0, $a1
    beq $v0, $zero, .L80038B58
     nop
    lui $v0, %hi(D_80077D90)
    lhu $v0, %lo(D_80077D90)($v0)
    nor $v1, $zero, $a1
    and $v0, $v0, $v1
    lui $at, %hi(D_80077D90)
    sh $v0, %lo(D_80077D90)($at)
.L80038B58:
    lui $v0, %hi(D_80077D92)
    lhu $v0, %lo(D_80077D92)($v0)
    nop
    and $v0, $v0, $t0
    beq $v0, $zero, .L80038CA0
     nop
    lui $v0, %hi(D_80077D92)
    lhu $v0, %lo(D_80077D92)($v0)
    nor $v1, $zero, $t0
    and $v0, $v0, $v1
    lui $at, %hi(D_80077D92)
    sh $v0, %lo(D_80077D92)($at)
    j .L80038CA0
     nop
.L80038B90:
    lui $v0, %hi(D_8004A4DC)
    lw $v0, %lo(D_8004A4DC)($v0)
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    or $v0, $a1, $v0
    sh $a2, 0x188($v1)
    sh $a3, 0x18A($v1)
    j .L80038C98
     nop
.L80038BB4:
    lui $v0, %hi(D_8004A93C)
    lw $v0, %lo(D_8004A93C)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80038C78
     nop
    lui $v0, %hi(D_80077D90)
    addiu $v0, $v0, %lo(D_80077D90)
    sh $a2, 0x0($v0)
    lui $at, %hi(D_80077D92)
    sh $a3, %lo(D_80077D92)($at)
    lui $v0, %hi(D_8004A508)
    lw $v0, %lo(D_8004A508)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_8004A508)
    sw $v0, %lo(D_8004A508)($at)
    lui $v0, %hi(D_8004A504)
    lw $v0, %lo(D_8004A504)($v0)
    nor $v1, $zero, $a1
    and $v0, $v1, $v0
    lui $at, %hi(D_8004A504)
    sw $v0, %lo(D_8004A504)($at)
    lui $v0, %hi(D_80077D8C)
    lhu $v0, %lo(D_80077D8C)($v0)
    nop
    and $v0, $v0, $a1
    beq $v0, $zero, .L80038C40
     nop
    lui $v0, %hi(D_80077D8C)
    lhu $v0, %lo(D_80077D8C)($v0)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_80077D8C)
    sh $v0, %lo(D_80077D8C)($at)
.L80038C40:
    lui $v0, %hi(D_80077D8E)
    lhu $v0, %lo(D_80077D8E)($v0)
    nop
    and $v0, $v0, $t0
    beq $v0, $zero, .L80038CA0
     nop
    lui $v0, %hi(D_80077D8E)
    lhu $v0, %lo(D_80077D8E)($v0)
    nor $v1, $zero, $t0
    and $v0, $v0, $v1
    lui $at, %hi(D_80077D8E)
    sh $v0, %lo(D_80077D8E)($at)
    j .L80038CA0
     nop
.L80038C78:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    lui $v1, %hi(D_8004A4DC)
    lw $v1, %lo(D_8004A4DC)($v1)
    sh $a2, 0x18C($v0)
    sh $a3, 0x18E($v0)
    nor $v0, $zero, $a1
    and $v0, $v0, $v1
.L80038C98:
    lui $at, %hi(D_8004A4DC)
    sw $v0, %lo(D_8004A4DC)($at)
.L80038CA0:
    jr $ra
     nop

# @library main 80038CA8 SpuGetKeyStatus
.section .text.SpuGetKeyStatus, "ax", @progbits
.globl SpuGetKeyStatus
SpuGetKeyStatus:
    addiu $a1, $zero, -0x1
    addu $v1, $zero, $zero
    ori $a2, $zero, 0x1
    sllv $v0, $a2, $v1
.L80038CB8:
    and $v0, $a0, $v0
    bne $v0, $zero, .L80038CE8
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x18
    bne $v0, $zero, .L80038CB8
     sllv $v0, $a2, $v1
.L80038CD4:
    addiu $v0, $zero, -0x1
    bne $a1, $v0, .L80038CF0
     sll $v1, $a1, 4
    j .L80038D34
     nop
.L80038CE8:
    j .L80038CD4
     addu $a1, $v1, $zero
.L80038CF0:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    lui $a0, %hi(D_8004A4DC)
    lw $a0, %lo(D_8004A4DC)($a0)
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $a1
    and $v0, $v0, $a0
    lhu $v1, 0xC($v1)
    beq $v0, $zero, .L80038D2C
     nop
    beq $v1, $zero, .L80038D34
     ori $v0, $zero, 0x3
    j .L80038D34
     ori $v0, $zero, 0x1
.L80038D2C:
    sltu $v0, $zero, $v1
    sll $v0, $v0, 1
.L80038D34:
    jr $ra
     nop

# @library main 80038D3C SpuWrite
.section .text.SpuWrite, "ax", @progbits
.globl SpuWrite
SpuWrite:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $v0, 0x7
    ori $v0, $v0, 0xEFF0
    sltu $v0, $v0, $s0
    beq $v0, $zero, .L80038D64
     sw $ra, 0x14($sp)
    lui $s0, 0x7
    ori $s0, $s0, 0xEFF0
.L80038D64:
    jal _spu_Fw
     addu $a1, $s0, $zero
    lui $v0, %hi(D_8004A97C)
    lw $v0, %lo(D_8004A97C)($v0)
    nop
    bne $v0, $zero, .L80038D88
     addu $v0, $s0, $zero
    lui $at, %hi(D_8004A978)
    sw $zero, %lo(D_8004A978)($at)
.L80038D88:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038D9C SpuSetTransferStartAddr
.section .text.SpuSetTransferStartAddr, "ax", @progbits
.globl SpuSetTransferStartAddr
SpuSetTransferStartAddr:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    lui $v0, 0x7
    ori $v0, $v0, 0xEFE8
    addiu $v1, $a1, -0x1010
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L80038DDC
     sw $ra, 0x10($sp)
    jal _spu_FsetRXXa
     addiu $a0, $zero, -0x1
    lui $at, %hi(D_8004A95C)
    sh $v0, %lo(D_8004A95C)($at)
    lui $v0, %hi(D_8004A95C)
    lhu $v0, %lo(D_8004A95C)($v0)
    j .L80038DE0
     nop
.L80038DDC:
    addu $v0, $zero, $zero
.L80038DE0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038DF0 SpuSetTransferMode
.section .text.SpuSetTransferMode, "ax", @progbits
.globl SpuSetTransferMode
SpuSetTransferMode:
    beq $a0, $zero, .L80038E08
     ori $v0, $zero, 0x1
    bne $a0, $v0, .L80038E0C
     addu $v0, $zero, $zero
    j .L80038E0C
     ori $v0, $zero, 0x1
.L80038E08:
    addu $v0, $zero, $zero
.L80038E0C:
    lui $at, %hi(D_8004A4E0)
    sw $a0, %lo(D_8004A4E0)($at)
    lui $at, %hi(D_8004A960)
    sw $v0, %lo(D_8004A960)($at)
    jr $ra
     nop

# @library main 80038E24 SpuSetTransferCallback
.section .text.SpuSetTransferCallback, "ax", @progbits
.globl SpuSetTransferCallback
SpuSetTransferCallback:
    lui $v0, %hi(D_8004A97C)
    lw $v0, %lo(D_8004A97C)($v0)
    nop
    beq $a0, $v0, .L80038E40
     nop
    lui $at, %hi(D_8004A97C)
    sw $a0, %lo(D_8004A97C)($at)
.L80038E40:
    jr $ra
     nop

# @library main 80038E48 SpuSetPitchLFOVoice
.section .text.SpuSetPitchLFOVoice, "ax", @progbits
.globl SpuSetPitchLFOVoice
SpuSetPitchLFOVoice:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a2, $zero, 0xC8
    jal _SpuSetAnyVoice
     ori $a3, $zero, 0xC9
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038E6C SpuSetCommonAttr
.section .text.SpuSetCommonAttr, "ax", @progbits
.globl SpuSetCommonAttr
SpuSetCommonAttr:
    addiu $sp, $sp, -0x10
    addu $a2, $zero, $zero
    lw $t1, 0x0($a0)
    nop
    sltiu $t2, $t1, 0x1
    bne $t2, $zero, .L80038E9C
     addu $t0, $zero, $zero
    andi $v0, $t1, 0x1
    beq $v0, $zero, .L80038F4C
     andi $v0, $t1, 0x4
    beq $v0, $zero, .L80038F00
     nop
.L80038E9C:
    lh $v1, 0x8($a0)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L80038F00
     sll $v0, $v1, 2
    lui $at, %hi(D_8001052C)
    addu $at, $at, $v0
    lw $v0, %lo(D_8001052C)($at)
    nop
    jr $v0
     nop
.L80038EC8:
    j .L80038F08
     ori $a1, $zero, 0x8000
.L80038ED0:
    j .L80038F08
     ori $a1, $zero, 0x9000
.L80038ED8:
    j .L80038F08
     ori $a1, $zero, 0xA000
.L80038EE0:
    j .L80038F08
     ori $a1, $zero, 0xB000
.L80038EE8:
    j .L80038F08
     ori $a1, $zero, 0xC000
.L80038EF0:
    j .L80038F08
     ori $a1, $zero, 0xD000
.L80038EF8:
    j .L80038F08
     ori $a1, $zero, 0xE000
.L80038F00:
    lhu $a2, 0x4($a0)
    addu $a1, $zero, $zero
.L80038F08:
    beq $a1, $zero, .L80038F3C
     andi $v0, $a2, 0x7FFF
    lh $a3, 0x4($a0)
    nop
    slti $v0, $a3, 0x80
    bne $v0, $zero, .L80038F2C
     addu $v1, $a3, $zero
    j .L80038F38
     ori $a2, $zero, 0x7F
.L80038F2C:
    bgez $a3, .L80038F38
     addu $a2, $v1, $zero
    addu $a2, $zero, $zero
.L80038F38:
    andi $v0, $a2, 0x7FFF
.L80038F3C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    or $v0, $v0, $a1
    sh $v0, 0x180($v1)
.L80038F4C:
    bne $t2, $zero, .L80038F64
     andi $v0, $t1, 0x2
    beq $v0, $zero, .L80039014
     andi $v0, $t1, 0x8
    beq $v0, $zero, .L80038FC8
     nop
.L80038F64:
    lh $v1, 0xA($a0)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L80038FC8
     sll $v0, $v1, 2
    lui $at, %hi(D_8001054C)
    addu $at, $at, $v0
    lw $v0, %lo(D_8001054C)($at)
    nop
    jr $v0
     nop
.L80038F90:
    j .L80038FD0
     ori $a1, $zero, 0x8000
.L80038F98:
    j .L80038FD0
     ori $a1, $zero, 0x9000
.L80038FA0:
    j .L80038FD0
     ori $a1, $zero, 0xA000
.L80038FA8:
    j .L80038FD0
     ori $a1, $zero, 0xB000
.L80038FB0:
    j .L80038FD0
     ori $a1, $zero, 0xC000
.L80038FB8:
    j .L80038FD0
     ori $a1, $zero, 0xD000
.L80038FC0:
    j .L80038FD0
     ori $a1, $zero, 0xE000
.L80038FC8:
    lhu $t0, 0x6($a0)
    addu $a1, $zero, $zero
.L80038FD0:
    beq $a1, $zero, .L80039004
     andi $v0, $t0, 0x7FFF
    lh $a2, 0x6($a0)
    nop
    slti $v0, $a2, 0x80
    bne $v0, $zero, .L80038FF4
     addu $v1, $a2, $zero
    j .L80039000
     ori $t0, $zero, 0x7F
.L80038FF4:
    bgez $a2, .L80039000
     addu $t0, $v1, $zero
    addu $t0, $zero, $zero
.L80039000:
    andi $v0, $t0, 0x7FFF
.L80039004:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    or $v0, $v0, $a1
    sh $v0, 0x182($v1)
.L80039014:
    bne $t2, $zero, .L80039024
     andi $v0, $t1, 0x40
    beq $v0, $zero, .L80039038
     nop
.L80039024:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x1B0($v1)
.L80039038:
    bne $t2, $zero, .L80039048
     andi $v0, $t1, 0x80
    beq $v0, $zero, .L8003905C
     nop
.L80039048:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x1B2($v1)
.L8003905C:
    bne $t2, $zero, .L8003906C
     andi $v0, $t1, 0x400
    beq $v0, $zero, .L80039080
     nop
.L8003906C:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x1C($a0)
    nop
    sh $v0, 0x1B4($v1)
.L80039080:
    bne $t2, $zero, .L80039090
     andi $v0, $t1, 0x800
    beq $v0, $zero, .L800390A4
     nop
.L80039090:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    lhu $v0, 0x1E($a0)
    nop
    sh $v0, 0x1B6($v1)
.L800390A4:
    bne $t2, $zero, .L800390B4
     andi $v0, $t1, 0x100
    beq $v0, $zero, .L800390F8
     nop
.L800390B4:
    lw $v0, 0x14($a0)
    nop
    bne $v0, $zero, .L800390DC
     nop
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    j .L800390F4
     andi $v1, $v1, 0xFFFB
.L800390DC:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x4
.L800390F4:
    sh $v1, 0x1AA($v0)
.L800390F8:
    bne $t2, $zero, .L80039108
     andi $v0, $t1, 0x200
    beq $v0, $zero, .L8003914C
     nop
.L80039108:
    lw $v0, 0x18($a0)
    nop
    bne $v0, $zero, .L80039130
     nop
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    j .L80039148
     andi $v1, $v1, 0xFFFE
.L80039130:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x1
.L80039148:
    sh $v1, 0x1AA($v0)
.L8003914C:
    bne $t2, $zero, .L8003915C
     andi $v0, $t1, 0x1000
    beq $v0, $zero, .L800391A0
     nop
.L8003915C:
    lw $v0, 0x20($a0)
    nop
    bne $v0, $zero, .L80039184
     nop
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    j .L8003919C
     andi $v1, $v1, 0xFFF7
.L80039184:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x8
.L8003919C:
    sh $v1, 0x1AA($v0)
.L800391A0:
    bne $t2, $zero, .L800391B0
     andi $v0, $t1, 0x2000
    beq $v0, $zero, .L800391F4
     nop
.L800391B0:
    lw $v0, 0x24($a0)
    nop
    bne $v0, $zero, .L800391D8
     nop
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    j .L800391F0
     andi $v1, $v1, 0xFFFD
.L800391D8:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x2
.L800391F0:
    sh $v1, 0x1AA($v0)
.L800391F4:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @table main 8001052C D_8001052C
.section .rodata.D_8001052C, "a", @progbits
.globl D_8001052C
D_8001052C:
    .word .L80038F00
    .word .L80038EC8
    .word .L80038ED0
    .word .L80038ED8
    .word .L80038EE0
    .word .L80038EE8
    .word .L80038EF0
    .word .L80038EF8

# @table main 8001054C D_8001054C
.section .rodata.D_8001054C, "a", @progbits
.globl D_8001054C
D_8001054C:
    .word .L80038FC8
    .word .L80038F90
    .word .L80038F98
    .word .L80038FA0
    .word .L80038FA8
    .word .L80038FB0
    .word .L80038FB8
    .word .L80038FC0

# @library main 80039200 SpuSetVoiceVolume
.section .text.SpuSetVoiceVolume, "ax", @progbits
.globl SpuSetVoiceVolume
SpuSetVoiceVolume:
    addiu $sp, $sp, -0x8
    andi $a1, $a1, 0x7FFF
    andi $a2, $a2, 0x7FFF
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    ori $v0, $zero, 0x1
    sh $a1, 0x0($a0)
    sh $a2, 0x2($a0)
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L80039268
     nop
.L80039238:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L80039268:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039238
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039288 SpuSetVoiceVolumeAttr
.section .text.SpuSetVoiceVolumeAttr, "ax", @progbits
.globl SpuSetVoiceVolumeAttr
SpuSetVoiceVolumeAttr:
    addiu $sp, $sp, -0x8
    andi $a1, $a1, 0x7FFF
    addu $t0, $zero, $zero
    lhu $t1, 0x18($sp)
    addiu $a3, $a3, -0x1
    sll $a3, $a3, 16
    sra $a3, $a3, 16
    sltiu $v0, $a3, 0x7
    beq $v0, $zero, .L80039300
     sll $a0, $a0, 3
    sll $v0, $a3, 2
    lui $at, %hi(D_8001056C)
    addu $at, $at, $v0
    lw $v0, %lo(D_8001056C)($at)
    nop
    jr $v0
     nop
.L800392CC:
    j .L80039300
     ori $t0, $zero, 0x8000
.L800392D4:
    j .L80039300
     ori $t0, $zero, 0x9000
.L800392DC:
    j .L80039300
     ori $t0, $zero, 0xA000
.L800392E4:
    j .L80039300
     ori $t0, $zero, 0xB000
.L800392EC:
    j .L80039300
     ori $t0, $zero, 0xC000
.L800392F4:
    j .L80039300
     ori $t0, $zero, 0xD000
.L800392FC:
    ori $t0, $zero, 0xE000
.L80039300:
    andi $a3, $a2, 0x7FFF
    addu $a2, $zero, $zero
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    sll $v0, $a0, 1
    addu $v0, $v0, $v1
    or $v1, $a1, $t0
    sh $v1, 0x0($v0)
    addiu $v0, $t1, -0x1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L80039384
     sll $v0, $v1, 2
    lui $at, %hi(D_8001058C)
    addu $at, $at, $v0
    lw $v0, %lo(D_8001058C)($at)
    nop
    jr $v0
     nop
.L80039350:
    j .L80039384
     ori $a2, $zero, 0x8000
.L80039358:
    j .L80039384
     ori $a2, $zero, 0x9000
.L80039360:
    j .L80039384
     ori $a2, $zero, 0xA000
.L80039368:
    j .L80039384
     ori $a2, $zero, 0xB000
.L80039370:
    j .L80039384
     ori $a2, $zero, 0xC000
.L80039378:
    j .L80039384
     ori $a2, $zero, 0xD000
.L80039380:
    ori $a2, $zero, 0xE000
.L80039384:
    lui $v1, %hi(D_8004A944)
    lw $v1, %lo(D_8004A944)($v1)
    sll $v0, $a0, 1
    addu $v0, $v0, $v1
    or $v1, $a3, $a2
    sh $v1, 0x2($v0)
    ori $v0, $zero, 0x1
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L800393E0
     nop
.L800393B0:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L800393E0:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800393B0
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @table main 8001056C D_8001056C
.section .rodata.D_8001056C, "a", @progbits
.globl D_8001056C
D_8001056C:
    .word .L800392CC
    .word .L800392D4
    .word .L800392DC
    .word .L800392E4
    .word .L800392EC
    .word .L800392F4
    .word .L800392FC

# @table main 8001058C D_8001058C
.section .rodata.D_8001058C, "a", @progbits
.globl D_8001058C
D_8001058C:
    .word .L80039350
    .word .L80039358
    .word .L80039360
    .word .L80039368
    .word .L80039370
    .word .L80039378
    .word .L80039380

# @library main 80039400 SpuSetVoicePitch
.section .text.SpuSetVoicePitch, "ax", @progbits
.globl SpuSetVoicePitch
SpuSetVoicePitch:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    ori $v0, $zero, 0x1
    sh $a1, 0x4($a0)
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L8003945C
     nop
.L8003942C:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L8003945C:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003942C
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003947C SpuSetVoiceStartAddr
.section .text.SpuSetVoiceStartAddr, "ax", @progbits
.globl SpuSetVoiceStartAddr
SpuSetVoiceStartAddr:
    addiu $sp, $sp, -0x20
    sll $a0, $a0, 3
    sw $ra, 0x18($sp)
    jal _spu_FsetRXXa
     ori $a0, $a0, 0x3
    ori $v0, $zero, 0x1
    sw $v0, 0x14($sp)
    sw $zero, 0x10($sp)
    j .L800394D4
     nop
.L800394A4:
    lw $v1, 0x14($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lw $v0, 0x10($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
.L800394D4:
    lw $v0, 0x10($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800394A4
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800394F8 SpuSetVoiceLoopStartAddr
.section .text.SpuSetVoiceLoopStartAddr, "ax", @progbits
.globl SpuSetVoiceLoopStartAddr
SpuSetVoiceLoopStartAddr:
    addiu $sp, $sp, -0x20
    sll $a0, $a0, 3
    sw $ra, 0x18($sp)
    jal _spu_FsetRXXa
     ori $a0, $a0, 0x7
    ori $v0, $zero, 0x1
    sw $v0, 0x14($sp)
    sw $zero, 0x10($sp)
    j .L80039550
     nop
.L80039520:
    lw $v1, 0x14($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lw $v0, 0x10($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
.L80039550:
    lw $v0, 0x10($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039520
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80039574 SpuSetVoiceDR
.section .text.SpuSetVoiceDR, "ax", @progbits
.globl SpuSetVoiceDR
SpuSetVoiceDR:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    lhu $v0, 0x8($a0)
    sll $a1, $a1, 4
    andi $v0, $v0, 0xFF0F
    or $v0, $v0, $a1
    sh $v0, 0x8($a0)
    ori $v0, $zero, 0x1
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L800395E0
     nop
.L800395B0:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L800395E0:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800395B0
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039600 SpuSetVoiceSL
.section .text.SpuSetVoiceSL, "ax", @progbits
.globl SpuSetVoiceSL
SpuSetVoiceSL:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    lhu $v0, 0x8($a0)
    addiu $sp, $sp, -0x8
    andi $v0, $v0, 0xFFF0
    or $v0, $v0, $a1
    sh $v0, 0x8($a0)
    ori $v0, $zero, 0x1
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L80039668
     nop
.L80039638:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L80039668:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039638
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039688 SpuSetVoiceARAttr
.section .text.SpuSetVoiceARAttr, "ax", @progbits
.globl SpuSetVoiceARAttr
SpuSetVoiceARAttr:
    addiu $sp, $sp, -0x8
    sll $a0, $a0, 4
    xori $a2, $a2, 0x5
    sltiu $a2, $a2, 0x1
    sll $a2, $a2, 7
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    or $a1, $a1, $a2
    addu $a0, $a0, $v0
    lhu $v0, 0x8($a0)
    sll $a1, $a1, 8
    andi $v0, $v0, 0xFF
    or $v0, $v0, $a1
    sh $v0, 0x8($a0)
    ori $v0, $zero, 0x1
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L80039704
     nop
.L800396D4:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L80039704:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800396D4
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039724 SpuSetVoiceSRAttr
.section .text.SpuSetVoiceSRAttr, "ax", @progbits
.globl SpuSetVoiceSRAttr
SpuSetVoiceSRAttr:
    addiu $sp, $sp, -0x8
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0x5
    beq $a2, $v0, .L80039770
     sll $v1, $a0, 3
    slti $v0, $a2, 0x6
    beq $v0, $zero, .L80039754
     ori $v0, $zero, 0x1
    beq $a2, $v0, .L80039768
     nop
    j .L8003977C
     nop
.L80039754:
    ori $v0, $zero, 0x7
    beq $a2, $v0, .L80039778
     nop
    j .L8003977C
     nop
.L80039768:
    j .L8003977C
     addu $a3, $zero, $zero
.L80039770:
    j .L8003977C
     ori $a3, $zero, 0x200
.L80039778:
    ori $a3, $zero, 0x300
.L8003977C:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    or $v0, $a1, $a3
    lhu $a0, 0xA($v1)
    sll $v0, $v0, 6
    andi $a0, $a0, 0x3F
    or $a0, $a0, $v0
    ori $v0, $zero, 0x1
    sh $a0, 0xA($v1)
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L800397E8
     nop
.L800397B8:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L800397E8:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800397B8
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039808 SpuSetVoiceRRAttr
.section .text.SpuSetVoiceRRAttr, "ax", @progbits
.globl SpuSetVoiceRRAttr
SpuSetVoiceRRAttr:
    addiu $sp, $sp, -0x8
    ori $v0, $zero, 0x3
    beq $a2, $v0, .L80039824
     addu $a3, $zero, $zero
    xori $v0, $a2, 0x7
    sltiu $v0, $v0, 0x1
    sll $a3, $v0, 5
.L80039824:
    lui $v0, %hi(D_8004A944)
    lw $v0, %lo(D_8004A944)($v0)
    sll $v1, $a0, 4
    addu $v1, $v1, $v0
    lhu $a0, 0xA($v1)
    or $v0, $a1, $a3
    andi $a0, $a0, 0xFFC0
    or $a0, $a0, $v0
    ori $v0, $zero, 0x1
    sh $a0, 0xA($v1)
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L8003988C
     nop
.L8003985C:
    lw $v1, 0x4($sp)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x4($sp)
    lw $v0, 0x0($sp)
    nop
    addiu $v0, $v0, 0x1
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
.L8003988C:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003985C
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 800398AC rsin
.section .text.rsin, "ax", @progbits
.globl rsin
rsin:
    addiu $sp, $sp, -0x18
    bltz $a0, .L800398C8
     sw $ra, 0x10($sp)
    jal sin_1
     andi $a0, $a0, 0xFFF
    j .L800398D8
     nop
.L800398C8:
    subu $a0, $zero, $a0
    jal sin_1
     andi $a0, $a0, 0xFFF
    subu $v0, $zero, $v0
.L800398D8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800398E8 sin_1
.section .text.sin_1, "ax", @progbits
.globl sin_1
sin_1:
    slti $v0, $a0, 0x801
    beq $v0, $zero, .L80039930
     slti $v0, $a0, 0x401
    beq $v0, $zero, .L80039910
     sll $v0, $a0, 1
    lui $at, %hi(D_8004ACA4)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004ACA4)($at)
    j .L80039970
     nop
.L80039910:
    ori $v0, $zero, 0x800
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_8004ACA4)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004ACA4)($at)
    j .L80039970
     nop
.L80039930:
    slti $v0, $a0, 0xC01
    bne $v0, $zero, .L8003995C
     sll $v0, $a0, 1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_8004ACA4)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004ACA4)($at)
    j .L80039970
     subu $v0, $zero, $v0
.L8003995C:
    lui $at, %hi(D_80049CA4)
    addu $at, $at, $v0
    lh $v0, %lo(D_80049CA4)($at)
    nop
    subu $v0, $zero, $v0
.L80039970:
    jr $ra
     nop

# @library main 80039978 rcos
.section .text.rcos, "ax", @progbits
.globl rcos
rcos:
    bgez $a0, .L80039984
     nop
    subu $a0, $zero, $a0
.L80039984:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x801
    beq $v0, $zero, .L800399D0
     slti $v0, $a0, 0x401
    beq $v0, $zero, .L800399B8
     ori $v0, $zero, 0x400
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_8004ACA4)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004ACA4)($at)
    j .L80039A10
     nop
.L800399B8:
    sll $v0, $a0, 1
    lui $at, %hi(D_8004A4A4)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004A4A4)($at)
    j .L80039A10
     subu $v0, $zero, $v0
.L800399D0:
    slti $v0, $a0, 0xC01
    bne $v0, $zero, .L800399F4
     ori $v0, $zero, 0xC00
    sll $v0, $a0, 1
    lui $at, %hi(D_800494A4)
    addu $at, $at, $v0
    lh $v0, %lo(D_800494A4)($at)
    j .L80039A10
     nop
.L800399F4:
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_8004ACA4)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004ACA4)($at)
    nop
    subu $v0, $zero, $v0
.L80039A10:
    jr $ra
     nop

# @library main 80039A18 SetFogNearFar
.section .text.SetFogNearFar, "ax", @progbits
.globl SetFogNearFar
SetFogNearFar:
    addiu $sp, $sp, -0x18
    subu $a3, $a1, $a0
    slti $v0, $a3, 0x64
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L80039B10
     sw $s0, 0x10($sp)
    subu $v0, $zero, $a0
    mult $v0, $a1
    mflo $v0
    nop
    nop
    div $zero, $v0, $a3
    bne $a3, $zero, .L80039A54
     nop
    break 7
.L80039A54:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L80039A6C
     lui $at, 0x8000
    bne $v0, $at, .L80039A6C
     nop
    break 6
.L80039A6C:
    mflo $v0
    sll $v1, $a1, 12
    nop
    div $zero, $v1, $a3
    bne $a3, $zero, .L80039A88
     nop
    break 7
.L80039A88:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L80039AA0
     lui $at, 0x8000
    bne $v1, $at, .L80039AA0
     nop
    break 6
.L80039AA0:
    mflo $v1
    sll $v0, $v0, 8
    nop
    div $zero, $v0, $a2
    bne $a2, $zero, .L80039ABC
     nop
    break 7
.L80039ABC:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L80039AD4
     lui $at, 0x8000
    bne $v0, $at, .L80039AD4
     nop
    break 6
.L80039AD4:
    mflo $a0
    nop
    slti $v0, $a0, -0x8000
    beq $v0, $zero, .L80039AEC
     sll $s0, $v1, 12
    addiu $a0, $zero, -0x8000
.L80039AEC:
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a0
    beq $v0, $zero, .L80039B00
     nop
    ori $a0, $zero, 0x7FFF
.L80039B00:
    jal SetDQA
     nop
    jal SetDQB
     addu $a0, $s0, $zero
.L80039B10:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80039B24 func_80039B24
.section .text.func_80039B24, "ax", @progbits
.globl func_80039B24
func_80039B24:
    addiu $sp, $sp, -0x40
    lui $v1, 0x5D
    ori $v1, $v1, 0x50AD
    ori $a3, $zero, 0x1
    addiu $t0, $sp, 0x24
    addiu $a2, $sp, 0x4
    addu $v0, $a0, $v1
    subu $a0, $a0, $v1
    sw $v0, 0x4($sp)
    sw $a0, 0x24($sp)
.L80039B4C:
    ori $v0, $zero, 0x4
    beq $a3, $v0, .L80039BC0
     nop
    lw $a0, 0x20($a2)
    nop
    bltz $a0, .L80039B94
     sll $a1, $a3, 2
    srav $v1, $a0, $a3
    lw $v0, 0x0($a2)
    addu $a0, $t0, $a1
    subu $v0, $v0, $v1
    sw $v0, 0x4($a2)
    lw $v0, 0x0($a2)
    lw $v1, 0x20($a2)
    srav $v0, $v0, $a3
    subu $v1, $v1, $v0
    j .L80039C58
     sw $v1, 0x0($a0)
.L80039B94:
    srav $v0, $a0, $a3
    lw $v1, 0x0($a2)
    addu $a0, $t0, $a1
    addu $v0, $v0, $v1
    sw $v0, 0x4($a2)
    lw $v0, 0x0($a2)
    lw $v1, 0x20($a2)
    srav $v0, $v0, $a3
    addu $v0, $v0, $v1
    j .L80039C58
     sw $v0, 0x0($a0)
.L80039BC0:
    lw $a0, 0x30($sp)
    nop
    bltz $a0, .L80039C08
     sra $v0, $a0, 4
    lw $v1, 0x10($sp)
    nop
    subu $a1, $v1, $v0
    sra $v0, $v1, 4
    subu $v1, $a0, $v0
    sw $a1, 0x10($sp)
    bltz $v1, .L80039C40
     sw $v1, 0x30($sp)
    sra $v0, $v1, 4
    subu $v0, $a1, $v0
    sw $v0, 0x14($sp)
    sra $v0, $a1, 4
    j .L80039C54
     subu $v0, $v1, $v0
.L80039C08:
    lw $v1, 0x10($sp)
    nop
    addu $a1, $v0, $v1
    sra $v0, $v1, 4
    addu $v1, $v0, $a0
    sw $a1, 0x10($sp)
    bltz $v1, .L80039C40
     sw $v1, 0x30($sp)
    sra $v0, $v1, 4
    subu $v0, $a1, $v0
    sw $v0, 0x14($sp)
    sra $v0, $a1, 4
    j .L80039C54
     subu $v0, $v1, $v0
.L80039C40:
    sra $v0, $v1, 4
    addu $v0, $v0, $a1
    sw $v0, 0x14($sp)
    sra $v0, $a1, 4
    addu $v0, $v0, $v1
.L80039C54:
    sw $v0, 0x34($sp)
.L80039C58:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x7
    bne $v0, $zero, .L80039B4C
     addiu $a2, $a2, 0x4
    lw $v0, 0x1C($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @library main 80039C78 csqrt
.section .text.csqrt, "ax", @progbits
.globl csqrt
csqrt:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    bne $s1, $zero, .L80039C98
     sw $s0, 0x10($sp)
    j .L80039CFC
     addu $v0, $zero, $zero
.L80039C98:
    jal Lzc
     addu $a0, $s1, $zero
    ori $v1, $zero, 0x8
    subu $v0, $v1, $v0
    bltz $v0, .L80039CBC
     sra $s0, $v0, 1
    sll $v0, $s0, 1
    j .L80039CD0
     srav $a0, $s1, $v0
.L80039CBC:
    sra $v0, $v0, 1
    addiu $s0, $v0, 0x1
    sll $v0, $s0, 1
    subu $v0, $zero, $v0
    sllv $a0, $s1, $v0
.L80039CD0:
    addiu $s0, $s0, -0x6
    bgez $s0, .L80039CF0
     nop
    jal func_80039B24
     nop
    subu $v1, $zero, $s0
    j .L80039CFC
     srav $v0, $v0, $v1
.L80039CF0:
    jal func_80039B24
     nop
    sllv $v0, $v0, $s0
.L80039CFC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80039D14 InitGeom
.section .text.InitGeom, "ax", @progbits
.globl InitGeom
InitGeom:
    lui $at, %hi(D_8004B4A8)
    sw $ra, %lo(D_8004B4A8)($at)
    jal _patch_gte
     nop
    lui $ra, %hi(D_8004B4A8)
    lw $ra, %lo(D_8004B4A8)($ra)
    nop
    mfc0 $v0, $12
    lui $v1, 0x4000
    or $v0, $v0, $v1
    mtc0 $v0, $12
    nop
    addiu $t0, $zero, 0x155
    .word 0x48C8E800         # ctc2 $t0, $29
    nop
    addiu $t0, $zero, 0x100
    .word 0x48C8F000         # ctc2 $t0, $30
    nop
    addiu $t0, $zero, 0x3E8
    .word 0x48C8D000         # ctc2 $t0, $26
    nop
    addiu $t0, $zero, -0x1062
    .word 0x48C8D800         # ctc2 $t0, $27
    nop
    lui $t0, 0x140
    .word 0x48C8E000         # ctc2 $t0, $28
    nop
    .word 0x48C0C000         # ctc2 $zero, $24
    .word 0x48C0C800         # ctc2 $zero, $25
    nop
    jr $ra
     nop

# @library main 80039D94 SquareRoot0
.section .text.SquareRoot0, "ax", @progbits
.globl SquareRoot0
SquareRoot0:
    mtc2 $a0, $30
    nop
    nop
    mfc2 $v0, $31
    addiu $at, $zero, 0x20
    beq $v0, $at, .L80039E10
     nop
    andi $t0, $v0, 0x1
    addiu $t2, $zero, -0x2
    and $t2, $v0, $t2
    addiu $t1, $zero, 0x1F
    sub $t1, $t1, $t2
    sra $t1, $t1, 1
    addi $t3, $t2, -0x18
    bltz $t3, .L80039DDC
     nop
    sllv $t4, $a0, $t3
    b .L80039DE8
.L80039DDC:
     addiu $t3, $zero, 0x18
    sub $t3, $t3, $t2
    srav $t4, $a0, $t3
.L80039DE8:
    addi $t4, $t4, -0x40
    sll $t4, $t4, 1
    lui $t5, %hi(D_8004B4B8)
    addu $t5, $t5, $t4
    lh $t5, %lo(D_8004B4B8)($t5)
    nop
    sllv $t5, $t5, $t1
    srl $v0, $t5, 12
    jr $ra
     nop
.L80039E10:
    jr $ra
     addiu $v0, $zero, 0x0

# @library main 80039E24 InvSquareRoot
.section .text.InvSquareRoot, "ax", @progbits
.globl InvSquareRoot
InvSquareRoot:
    mtc2 $a0, $30
    nop
    nop
    mfc2 $v0, $31
    addiu $at, $zero, 0x20
    beq $v0, $at, .L80039EA8
     nop
    beq $v0, $zero, .L80039EA8
     nop
    andi $t0, $v0, 0x1
    addiu $t2, $zero, -0x2
    and $t2, $v0, $t2
    addiu $t1, $zero, 0x1F
    sub $t1, $t1, $t2
    sra $t1, $t1, 1
    addi $t3, $t2, -0x18
    bltz $t3, .L80039E74
     nop
    sllv $t4, $a0, $t3
    b .L80039E80
.L80039E74:
     addiu $t3, $zero, 0x18
    sub $t3, $t3, $t2
    srav $t4, $a0, $t3
.L80039E80:
    addi $t4, $t4, -0x40
    sll $t4, $t4, 1
    lui $t5, %hi(D_8004B64C)
    addu $t5, $t5, $t4
    lh $t5, %lo(D_8004B64C)($t5)
    sw $t1, 0x0($a2)
    sw $t5, 0x0($a1)
    addiu $v0, $zero, 0x1
    jr $ra
     nop
.L80039EA8:
    jr $ra
     addiu $v0, $zero, -0x1

# @library main 80039EB0 VectorNormalS
.section .text.VectorNormalS, "ax", @progbits
.globl VectorNormalS
VectorNormalS:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    b .L80039F04
     addu $a3, $ra, $zero
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    addu $a3, $ra, $zero
    jal func_80039F20
     nop
    addu $ra, $a3, $zero
    sw $t0, 0x0($a1)
    sw $t1, 0x4($a1)
    jr $ra
     sw $t2, 0x8($a1)
    lh $t0, 0x0($a0)
    lh $t1, 0x2($a0)
    lh $t2, 0x4($a0)
    nop
    addu $a3, $ra, $zero
.L80039F04:
    jal func_80039F20
     nop
    addu $ra, $a3, $zero
    sh $t0, 0x0($a1)
    sh $t1, 0x2($a1)
    jr $ra
     sh $t2, 0x4($a1)

# @library main 80039F20 func_80039F20
.section .text.func_80039F20, "ax", @progbits
.globl func_80039F20
func_80039F20:
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    mfc2 $t3, $25
    mfc2 $t4, $26
    mfc2 $t5, $27
    add $t3, $t3, $t4
    add $v0, $t3, $t5
    mtc2 $v0, $30
    nop
    nop
    mfc2 $v1, $31
    addiu $at, $zero, -0x2
    and $v1, $v1, $at
    addiu $t6, $zero, 0x1F
    sub $t6, $t6, $v1
    addi $t3, $v1, -0x18
    bltz $t3, .L80039F7C
     sra $t6, $t6, 1
    b .L80039F88
     sllv $t4, $v0, $t3
.L80039F7C:
    addiu $t3, $zero, 0x18
    sub $t3, $t3, $v1
    srav $t4, $v0, $t3
.L80039F88:
    addi $t4, $t4, -0x40
    sll $t4, $t4, 1
    lui $t5, %hi(D_8004B64C)
    addu $t5, $t5, $t4
    lh $t5, %lo(D_8004B64C)($t5)
    nop
    mtc2 $t5, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    nop
    .word 0x4B90003D         # cop2 0x190003D
    mfc2 $t0, $25
    mfc2 $t1, $26
    mfc2 $t2, $27
    srav $t0, $t0, $t6
    srav $t1, $t1, $t6
    srav $t2, $t2, $t6
    jr $ra
     nop

# @library main 80039FDC func_80039FDC
.section .text.func_80039FDC, "ax", @progbits
.globl func_80039FDC
func_80039FDC:
    lh $t0, 0x0($a0)
    lh $t1, 0x2($a0)
    lh $t2, 0x4($a0)
    lh $t3, 0x6($a0)
    lh $t4, 0x8($a0)
    lh $t5, 0xA($a0)
    .word 0x48420000         # cfc2 $v0, $0
    .word 0x48431000         # cfc2 $v1, $2
    .word 0x48462000         # cfc2 $a2, $4
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C91000         # ctc2 $t1, $2
    .word 0x48CA2000         # ctc2 $t2, $4
    mtc2 $t5, $11
    mtc2 $t3, $9
    mtc2 $t4, $10
    nop
    .word 0x4B78000C         # cop2 0x178000C
    mfc2 $t7, $25
    mfc2 $t8, $26
    mfc2 $t9, $27
    .word 0x48CB0000         # ctc2 $t3, $0
    .word 0x48CC1000         # ctc2 $t4, $2
    .word 0x48CD2000         # ctc2 $t5, $4
    nop
    .word 0x4B78000C         # cop2 0x178000C
    mtc2 $t3, $0
    mtc2 $t4, $1
    mtc2 $t5, $2
    mfc2 $t0, $25
    mfc2 $t1, $26
    mfc2 $t2, $27
    .word 0x48C20000         # ctc2 $v0, $0
    .word 0x48C31000         # ctc2 $v1, $2
    .word 0x48C62000         # ctc2 $a2, $4
    addu $a3, $ra, $zero
    jal func_80039F20
     nop
    sh $t0, 0x0($a1)
    sh $t1, 0x2($a1)
    sh $t2, 0x4($a1)
    mfc2 $t0, $0
    mfc2 $t1, $1
    mfc2 $t2, $2
    jal func_80039F20
     nop
    sh $t0, 0x6($a1)
    sh $t1, 0x8($a1)
    sh $t2, 0xA($a1)
    addu $t0, $t7, $zero
    addu $t1, $t8, $zero
    jal func_80039F20
     addu $t2, $t9, $zero
    addu $ra, $a3, $zero
    sh $t0, 0xC($a1)
    sh $t1, 0xE($a1)
    jr $ra
     sh $t2, 0x10($a1)

# @library main 8003A0C4 gteMIMefunc
.section .text.gteMIMefunc, "ax", @progbits
.globl gteMIMefunc
gteMIMefunc:
    sll $a2, $a2, 3
    add $a2, $a2, $a1
    mtc2 $a3, $8
.L8003A0D0:
    lw $t0, 0x0($a1)
    lh $t2, 0x4($a1)
    sra $t1, $t0, 16
    andi $t0, $t0, 0xFFFF
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    nop
    .word 0x4B98003D         # cop2 0x198003D
    lw $v0, 0x0($a0)
    lh $a3, 0x4($a0)
    sra $v1, $v0, 16
    andi $v0, $v0, 0xFFFF
    addi $a1, $a1, 0x8
    mfc2 $t0, $9
    mfc2 $t1, $10
    mfc2 $t2, $11
    add $v0, $v0, $t0
    add $v1, $v1, $t1
    add $a3, $a3, $t2
    sh $v0, 0x0($a0)
    sh $v1, 0x2($a0)
    sh $a3, 0x4($a0)
    addi $a0, $a0, 0x8
    bne $a1, $a2, .L8003A0D0
     nop
    jr $ra
     nop

# @library main 8003A144 LoadAverage12
.section .text.LoadAverage12, "ax", @progbits
.globl LoadAverage12
LoadAverage12:
    mtc2 $a2, $8
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    nop
    .word 0x4B98003D         # cop2 0x198003D
    mfc2 $v0, $31
    mtc2 $a3, $8
    lwc2 $9, 0x0($a1)
    lwc2 $10, 0x4($a1)
    lwc2 $11, 0x8($a1)
    nop
    .word 0x4BA8003E         # cop2 0x1A8003E
    lw $t0, 0x10($sp)
    nop
    swc2 $9, 0x0($t0)
    swc2 $10, 0x4($t0)
    swc2 $11, 0x8($t0)
    jr $ra
     nop

# @library main 8003A194 LoadAverage0
.section .text.LoadAverage0, "ax", @progbits
.globl LoadAverage0
LoadAverage0:
    mtc2 $a2, $8
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    nop
    .word 0x4B90003D         # cop2 0x190003D
    mfc2 $v0, $31
    mtc2 $a3, $8
    lwc2 $9, 0x0($a1)
    lwc2 $10, 0x4($a1)
    lwc2 $11, 0x8($a1)
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    lw $t0, 0x10($sp)
    nop
    swc2 $9, 0x0($t0)
    swc2 $10, 0x4($t0)
    swc2 $11, 0x8($t0)
    jr $ra
     nop

# @library main 8003A1E4 LoadAverageShort12
.section .text.LoadAverageShort12, "ax", @progbits
.globl LoadAverageShort12
LoadAverageShort12:
    lw $t0, 0x0($a0)
    lw $t2, 0x4($a0)
    sra $t1, $t0, 16
    andi $t0, $t0, 0xFFFF
    andi $t2, $t2, 0xFFFF
    mtc2 $a2, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    .word 0x4B98003D         # cop2 0x198003D
    lw $t0, 0x0($a1)
    lw $t2, 0x4($a1)
    sra $t1, $t0, 16
    andi $t0, $t0, 0xFFFF
    andi $t2, $t2, 0xFFFF
    mfc2 $v0, $31
    mtc2 $a3, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    .word 0x4BA8003E         # cop2 0x1A8003E
    mfc2 $t0, $9
    mfc2 $t1, $10
    andi $t0, $t0, 0xFFFF
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    lw $t5, 0x10($sp)
    mfc2 $t2, $11
    sw $t0, 0x0($t5)
    sw $t2, 0x4($t5)
    jr $ra
     nop

# @library main 8003A26C LoadAverageShort0
.section .text.LoadAverageShort0, "ax", @progbits
.globl LoadAverageShort0
LoadAverageShort0:
    lw $t0, 0x0($a0)
    lw $t2, 0x4($a0)
    sra $t1, $t0, 16
    andi $t0, $t0, 0xFFFF
    andi $t2, $t2, 0xFFFF
    mtc2 $a2, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    .word 0x4B90003D         # cop2 0x190003D
    lw $t0, 0x0($a1)
    lw $t2, 0x4($a1)
    sra $t1, $t0, 16
    andi $t0, $t0, 0xFFFF
    andi $t2, $t2, 0xFFFF
    mfc2 $v0, $31
    mtc2 $a3, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    .word 0x4BA0003E         # cop2 0x1A0003E
    mfc2 $t0, $9
    mfc2 $t1, $10
    andi $t0, $t0, 0xFFFF
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    lw $t5, 0x10($sp)
    mfc2 $t2, $11
    sw $t0, 0x0($t5)
    sw $t2, 0x4($t5)
    jr $ra
     nop

# @library main 8003A2F4 LoadAverageByte
.section .text.LoadAverageByte, "ax", @progbits
.globl LoadAverageByte
LoadAverageByte:
    lbu $t0, 0x0($a0)
    lbu $t1, 0x1($a0)
    mtc2 $a2, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    nop
    .word 0x4B90003D         # cop2 0x190003D
    lbu $t0, 0x0($a1)
    lbu $t1, 0x1($a1)
    mfc2 $v0, $31
    mtc2 $a3, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    addiu $t3, $zero, 0xC
    .word 0x4BA0003E         # cop2 0x1A0003E
    lw $t5, 0x10($sp)
    mfc2 $t0, $25
    mfc2 $t1, $26
    srav $t0, $t0, $t3
    srav $t1, $t1, $t3
    sb $t0, 0x0($t5)
    sb $t1, 0x1($t5)
    jr $ra
     nop

# @library main 8003A354 LoadAverageCol
.section .text.LoadAverageCol, "ax", @progbits
.globl LoadAverageCol
LoadAverageCol:
    lbu $t0, 0x0($a0)
    lbu $t1, 0x1($a0)
    lbu $t2, 0x2($a0)
    mtc2 $a2, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    .word 0x4B90003D         # cop2 0x190003D
    lbu $t0, 0x0($a1)
    lbu $t1, 0x1($a1)
    lbu $t2, 0x2($a1)
    mfc2 $v0, $31
    mtc2 $a3, $8
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    addiu $t3, $zero, 0xC
    .word 0x4BA0003E         # cop2 0x1A0003E
    lw $t5, 0x10($sp)
    mfc2 $t0, $25
    mfc2 $t1, $26
    mfc2 $t2, $27
    srav $t0, $t0, $t3
    srav $t1, $t1, $t3
    srav $t2, $t2, $t3
    sb $t0, 0x0($t5)
    sb $t1, 0x1($t5)
    sb $t2, 0x2($t5)
    jr $ra
     nop

# @library main 8003A3D4 SquareRoot12
.section .text.SquareRoot12, "ax", @progbits
.globl SquareRoot12
SquareRoot12:
    mtc2 $a0, $30
    nop
    nop
    mfc2 $v0, $31
    addiu $at, $zero, 0x20
    beq $v0, $at, .L8003A460
     nop
    andi $t0, $v0, 0x1
    addiu $t2, $zero, -0x2
    and $t2, $v0, $t2
    addiu $t1, $zero, 0x13
    sub $t1, $t1, $t2
    sra $t1, $t1, 1
    addi $t3, $t2, -0x18
    bltz $t3, .L8003A41C
     nop
    sllv $t4, $a0, $t3
    b .L8003A428
.L8003A41C:
     addiu $t3, $zero, 0x18
    sub $t3, $t3, $t2
    srav $t4, $a0, $t3
.L8003A428:
    addi $t4, $t4, -0x40
    sll $t4, $t4, 1
    lui $t5, %hi(D_8004B4B8)
    addu $t5, $t5, $t4
    lh $t5, %lo(D_8004B4B8)($t5)
    nop
    bltz $t1, .L8003A454
     nop
    sllv $v0, $t5, $t1
    jr $ra
     nop
.L8003A454:
    sub $t1, $zero, $t1
    jr $ra
     srlv $v0, $t5, $t1
.L8003A460:
    jr $ra
     addiu $v0, $zero, 0x0

# @library main 8003A474 CompMatrix
.section .text.CompMatrix, "ax", @progbits
.globl CompMatrix
CompMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    lhu $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0xC($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x2($a1)
    lw $t1, 0x8($a1)
    lh $t2, 0xE($a1)
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    mfc2 $t3, $9
    mfc2 $t4, $10
    mfc2 $t5, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x4($a1)
    lw $t1, 0x8($a1)
    lw $t2, 0x10($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mfc2 $t6, $9
    mfc2 $t7, $10
    mfc2 $t8, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    andi $t3, $t3, 0xFFFF
    sll $t6, $t6, 16
    or $t6, $t6, $t3
    sw $t6, 0x0($a2)
    andi $t5, $t5, 0xFFFF
    sll $t8, $t8, 16
    or $t8, $t8, $t5
    sw $t8, 0xC($a2)
    mfc2 $t0, $9
    mfc2 $t1, $10
    swc2 $11, 0x10($a2)
    lhu $t5, 0x14($a1)
    lw $t6, 0x18($a1)
    lw $t2, 0x1C($a1)
    sll $t6, $t6, 16
    or $t5, $t5, $t6
    mtc2 $t5, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    sll $t4, $t4, 16
    andi $t0, $t0, 0xFFFF
    or $t0, $t0, $t4
    sw $t0, 0x4($a2)
    andi $t7, $t7, 0xFFFF
    sll $t1, $t1, 16
    or $t1, $t1, $t7
    sw $t1, 0x8($a2)
    mfc2 $t0, $25
    mfc2 $t1, $26
    mfc2 $t2, $27
    lw $t3, 0x14($a0)
    lw $t4, 0x18($a0)
    lw $t5, 0x1C($a0)
    add $t0, $t0, $t3
    add $t1, $t1, $t4
    add $t2, $t2, $t5
    sw $t0, 0x14($a2)
    sw $t1, 0x18($a2)
    sw $t2, 0x1C($a2)
    addu $v0, $a2, $zero
    jr $ra
     nop

# @library main 8003A5D4 MulMatrix0
.section .text.MulMatrix0, "ax", @progbits
.globl MulMatrix0
MulMatrix0:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    lhu $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0xC($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x2($a1)
    lw $t1, 0x8($a1)
    lh $t2, 0xE($a1)
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    mfc2 $t3, $9
    mfc2 $t4, $10
    mfc2 $t5, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x4($a1)
    lw $t1, 0x8($a1)
    lw $t2, 0x10($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mfc2 $t6, $9
    mfc2 $t7, $10
    mfc2 $t8, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    andi $t3, $t3, 0xFFFF
    sll $t6, $t6, 16
    or $t6, $t6, $t3
    sw $t6, 0x0($a2)
    andi $t5, $t5, 0xFFFF
    sll $t8, $t8, 16
    or $t8, $t8, $t5
    sw $t8, 0xC($a2)
    mfc2 $t0, $9
    mfc2 $t1, $10
    andi $t0, $t0, 0xFFFF
    sll $t4, $t4, 16
    or $t0, $t0, $t4
    sw $t0, 0x4($a2)
    andi $t7, $t7, 0xFFFF
    sll $t1, $t1, 16
    or $t1, $t1, $t7
    sw $t1, 0x8($a2)
    swc2 $11, 0x10($a2)
    addu $v0, $a2, $zero
    jr $ra
     nop

# @library main 8003A6E0 MulRotMatrix0
.section .text.MulRotMatrix0, "ax", @progbits
.globl MulRotMatrix0
MulRotMatrix0:
    lhu $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0xC($a0)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x2($a0)
    lw $t1, 0x8($a0)
    lh $t2, 0xE($a0)
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    mfc2 $t3, $9
    mfc2 $t4, $10
    mfc2 $t5, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x4($a0)
    lw $t1, 0x8($a0)
    lw $t2, 0x10($a0)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mfc2 $t6, $9
    mfc2 $t7, $10
    mfc2 $t8, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    andi $t3, $t3, 0xFFFF
    sll $t6, $t6, 16
    or $t6, $t6, $t3
    sw $t6, 0x0($a1)
    andi $t5, $t5, 0xFFFF
    sll $t8, $t8, 16
    or $t8, $t8, $t5
    sw $t8, 0xC($a1)
    mfc2 $t0, $9
    mfc2 $t1, $10
    andi $t0, $t0, 0xFFFF
    sll $t4, $t4, 16
    or $t0, $t0, $t4
    sw $t0, 0x4($a1)
    andi $t7, $t7, 0xFFFF
    sll $t1, $t1, 16
    or $t1, $t1, $t7
    sw $t1, 0x8($a1)
    swc2 $11, 0x10($a1)
    addu $v0, $a1, $zero
    jr $ra
     nop

# @library main 8003A7C4 MulRotMatrix
.section .text.MulRotMatrix, "ax", @progbits
.globl MulRotMatrix
MulRotMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0xC($a0)
    andi $t0, $t0, 0xFFFF
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x2($a0)
    lw $t1, 0x8($a0)
    lh $t2, 0xE($a0)
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    mfc2 $t3, $9
    mfc2 $t4, $10
    mfc2 $t5, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x4($a0)
    lw $t1, 0x8($a0)
    lw $t2, 0x10($a0)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mfc2 $t6, $9
    mfc2 $t7, $10
    mfc2 $t8, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    andi $t3, $t3, 0xFFFF
    sll $t6, $t6, 16
    or $t6, $t6, $t3
    sw $t6, 0x0($a0)
    andi $t5, $t5, 0xFFFF
    sll $t8, $t8, 16
    or $t8, $t8, $t5
    sw $t8, 0xC($a0)
    mfc2 $t0, $9
    mfc2 $t1, $10
    andi $t0, $t0, 0xFFFF
    sll $t4, $t4, 16
    or $t0, $t0, $t4
    sw $t0, 0x4($a0)
    andi $t7, $t7, 0xFFFF
    sll $t1, $t1, 16
    or $t1, $t1, $t7
    sw $t1, 0x8($a0)
    swc2 $11, 0x10($a0)
    addu $v0, $a0, $zero
    jr $ra
     nop

# @library main 8003A8AC SetMulMatrix
.section .text.SetMulMatrix, "ax", @progbits
.globl SetMulMatrix
SetMulMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    lhu $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0xC($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x2($a1)
    lw $t1, 0x8($a1)
    lh $t2, 0xE($a1)
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    mfc2 $t3, $9
    mfc2 $t4, $10
    mfc2 $t5, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x4($a1)
    lw $t1, 0x8($a1)
    lw $t2, 0x10($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mfc2 $t6, $9
    mfc2 $t7, $10
    mfc2 $t8, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    andi $t3, $t3, 0xFFFF
    sll $t6, $t6, 16
    or $t6, $t6, $t3
    andi $t5, $t5, 0xFFFF
    sll $t8, $t8, 16
    or $t8, $t8, $t5
    mfc2 $t0, $9
    mfc2 $t1, $10
    mfc2 $t2, $11
    andi $t0, $t0, 0xFFFF
    sll $t4, $t4, 16
    or $t0, $t0, $t4
    andi $t7, $t7, 0xFFFF
    sll $t1, $t1, 16
    or $t1, $t1, $t7
    .word 0x48CE0000         # ctc2 $t6, $0
    .word 0x48C80800         # ctc2 $t0, $1
    .word 0x48C91000         # ctc2 $t1, $2
    .word 0x48D81800         # ctc2 $t8, $3
    .word 0x48CA2000         # ctc2 $t2, $4
    addu $v0, $a0, $zero
    jr $ra
     nop

# @library main 8003A9BC ApplyMatrixLV
.section .text.ApplyMatrixLV, "ax", @progbits
.globl ApplyMatrixLV
ApplyMatrixLV:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    lw $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0x8($a1)
    bgez $t0, .L8003AA14
     sra $t3, $t0, 15
    subu $t0, $zero, $t0
    sra $t3, $t0, 15
    andi $t0, $t0, 0x7FFF
    subu $t3, $zero, $t3
    b .L8003AA18
     subu $t0, $zero, $t0
    sra $t3, $t0, 15
.L8003AA14:
    andi $t0, $t0, 0x7FFF
.L8003AA18:
    bgez $t1, .L8003AA3C
     sra $t4, $t1, 15
    subu $t1, $zero, $t1
    sra $t4, $t1, 15
    andi $t1, $t1, 0x7FFF
    subu $t4, $zero, $t4
    b .L8003AA40
     subu $t1, $zero, $t1
    sra $t4, $t1, 15
.L8003AA3C:
    andi $t1, $t1, 0x7FFF
.L8003AA40:
    bgez $t2, .L8003AA64
     sra $t5, $t2, 15
    subu $t2, $zero, $t2
    sra $t5, $t2, 15
    andi $t2, $t2, 0x7FFF
    subu $t5, $zero, $t5
    b .L8003AA68
     subu $t2, $zero, $t2
    sra $t5, $t2, 15
.L8003AA64:
    andi $t2, $t2, 0x7FFF
.L8003AA68:
    mtc2 $t3, $9
    mtc2 $t4, $10
    mtc2 $t5, $11
    nop
    .word 0x4A41E012         # cop2 0x041E012
    mfc2 $t3, $25
    mfc2 $t4, $26
    mfc2 $t5, $27
    mtc2 $t0, $9
    mtc2 $t1, $10
    mtc2 $t2, $11
    nop
    .word 0x4A49E012         # cop2 0x049E012
    bgez $t3, .L8003AAB4
     nop
    subu $t3, $zero, $t3
    sll $t3, $t3, 3
    b .L8003AAB8
     subu $t3, $zero, $t3
.L8003AAB4:
    sll $t3, $t3, 3
.L8003AAB8:
    bgez $t4, .L8003AAD0
     nop
    subu $t4, $zero, $t4
    sll $t4, $t4, 3
    b .L8003AAD4
     subu $t4, $zero, $t4
.L8003AAD0:
    sll $t4, $t4, 3
.L8003AAD4:
    bgez $t5, .L8003AAEC
     nop
    subu $t5, $zero, $t5
    sll $t5, $t5, 3
    b .L8003AAF0
     subu $t5, $zero, $t5
.L8003AAEC:
    sll $t5, $t5, 3
.L8003AAF0:
    mfc2 $t0, $25
    mfc2 $t1, $26
    mfc2 $t2, $27
    addu $t0, $t0, $t3
    addu $t1, $t1, $t4
    addu $t2, $t2, $t5
    sw $t0, 0x0($a2)
    sw $t1, 0x4($a2)
    sw $t2, 0x8($a2)
    jr $ra
     addu $v0, $a2, $zero

# @library main 8003AB1C ApplyRotMatrix
.section .text.ApplyRotMatrix, "ax", @progbits
.globl ApplyRotMatrix
ApplyRotMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    mtc2 $t0, $0
    mtc2 $t1, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    swc2 $9, 0x0($a1)
    swc2 $10, 0x4($a1)
    swc2 $11, 0x8($a1)
    addu $v0, $a2, $zero
    jr $ra
     nop

# @library main 8003AB4C ScaleMatrixL
.section .text.ScaleMatrixL, "ax", @progbits
.globl ScaleMatrixL
ScaleMatrixL:
    lw $t0, 0x0($a0)
    lw $t3, 0x0($a1)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t3
    sra $t2, $t0, 16
    lw $t4, 0x4($a1)
    lw $t5, 0x8($a1)
    lw $t0, 0x4($a0)
    addu $v0, $a0, $zero
    mflo $t1
    sra $t1, $t1, 12
    andi $t1, $t1, 0xFFFF
    multu $t2, $t3
    mflo $t2
    sra $t2, $t2, 12
    sll $t2, $t2, 16
    or $t1, $t1, $t2
    sw $t1, 0x0($a0)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t3
    sra $t2, $t0, 16
    lw $t0, 0x8($a0)
    mflo $t1
    sra $t1, $t1, 12
    andi $t1, $t1, 0xFFFF
    multu $t2, $t4
    mflo $t2
    sra $t2, $t2, 12
    sll $t2, $t2, 16
    or $t1, $t1, $t2
    sw $t1, 0x4($a0)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t4
    sra $t2, $t0, 16
    lw $t0, 0xC($a0)
    mflo $t1
    sra $t1, $t1, 12
    andi $t1, $t1, 0xFFFF
    multu $t2, $t4
    mflo $t2
    sra $t2, $t2, 12
    sll $t2, $t2, 16
    or $t1, $t1, $t2
    sw $t1, 0x8($a0)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t5
    sra $t2, $t0, 16
    lw $t0, 0x10($a0)
    mflo $t1
    sra $t1, $t1, 12
    andi $t1, $t1, 0xFFFF
    multu $t2, $t5
    mflo $t2
    sra $t2, $t2, 12
    sll $t2, $t2, 16
    or $t1, $t1, $t2
    sw $t1, 0xC($a0)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t5
    mflo $t1
    sra $t1, $t1, 12
    jr $ra
     sw $t1, 0x10($a0)

# @library main 8003AC70 PushMatrix
.section .text.PushMatrix, "ax", @progbits
.globl PushMatrix
PushMatrix:
    lui $t6, %hi(D_8004B7E4)
    lw $t6, %lo(D_8004B7E4)($t6)
    nop
    slti $at, $t6, 0x280
    bne $at, $zero, .L8003ACAC
     lui $at, %hi(D_8004B7D8)
    sw $ra, %lo(D_8004B7D8)($at)
    lui $a0, %hi(D_8004BA68)
    jal printf
     addiu $a0, $a0, %lo(D_8004BA68)
    lui $ra, %hi(D_8004B7D8)
    lw $ra, %lo(D_8004B7D8)($ra)
    nop
    jr $ra
     nop
.L8003ACAC:
    lui $t7, %hi(D_8004B7E8)
    addu $t7, $t7, $t6
    addiu $t7, $t7, %lo(D_8004B7E8)
    .word 0x48480000         # cfc2 $t0, $0
    .word 0x48490800         # cfc2 $t1, $1
    sw $t0, 0x0($t7)
    sw $t1, 0x4($t7)
    .word 0x48481000         # cfc2 $t0, $2
    .word 0x48491800         # cfc2 $t1, $3
    sw $t0, 0x8($t7)
    sw $t1, 0xC($t7)
    .word 0x48482000         # cfc2 $t0, $4
    nop
    sw $t0, 0x10($t7)
    .word 0x48482800         # cfc2 $t0, $5
    .word 0x48493000         # cfc2 $t1, $6
    .word 0x484A3800         # cfc2 $t2, $7
    sw $t0, 0x14($t7)
    sw $t1, 0x18($t7)
    sw $t2, 0x1C($t7)
    addi $t6, $t6, 0x20
    lui $at, %hi(D_8004B7E4)
    sw $t6, %lo(D_8004B7E4)($at)
    jr $ra
     nop

# @library main 8003AD10 PopMatrix
.section .text.PopMatrix, "ax", @progbits
.globl PopMatrix
PopMatrix:
    lui $t6, %hi(D_8004B7E4)
    lw $t6, %lo(D_8004B7E4)($t6)
    nop
    bgtz $t6, .L8003AD48
     lui $at, %hi(D_8004B7D8)
    sw $ra, %lo(D_8004B7D8)($at)
    lui $a0, %hi(D_8004BA99)
    jal printf
     addiu $a0, $a0, %lo(D_8004BA99)
    lui $ra, %hi(D_8004B7D8)
    lw $ra, %lo(D_8004B7D8)($ra)
    nop
    jr $ra
     nop
.L8003AD48:
    addi $t6, $t6, -0x20
    lui $at, %hi(D_8004B7E4)
    sw $t6, %lo(D_8004B7E4)($at)
    lui $t7, %hi(D_8004B7E8)
    addu $t7, $t7, $t6
    addiu $t7, $t7, %lo(D_8004B7E8)
    lw $t0, 0x0($t7)
    lw $t1, 0x4($t7)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    lw $t0, 0x8($t7)
    lw $t1, 0xC($t7)
    .word 0x48C81000         # ctc2 $t0, $2
    .word 0x48C91800         # ctc2 $t1, $3
    lw $t0, 0x10($t7)
    nop
    .word 0x48C82000         # ctc2 $t0, $4
    nop
    lw $t0, 0x14($t7)
    lw $t1, 0x18($t7)
    lw $t2, 0x1C($t7)
    .word 0x48C82800         # ctc2 $t0, $5
    .word 0x48C93000         # ctc2 $t1, $6
    .word 0x48CA3800         # ctc2 $t2, $7
    jr $ra
     nop

# @library main 8003ADB0 ReadRotMatrix
.section .text.ReadRotMatrix, "ax", @progbits
.globl ReadRotMatrix
ReadRotMatrix:
    .word 0x48480000         # cfc2 $t0, $0
    .word 0x48490800         # cfc2 $t1, $1
    .word 0x484A1000         # cfc2 $t2, $2
    .word 0x484B1800         # cfc2 $t3, $3
    .word 0x484C2000         # cfc2 $t4, $4
    sw $t0, 0x0($a0)
    sw $t1, 0x4($a0)
    sw $t2, 0x8($a0)
    sw $t3, 0xC($a0)
    sw $t4, 0x10($a0)
    .word 0x48482800         # cfc2 $t0, $5
    .word 0x48493000         # cfc2 $t1, $6
    .word 0x484A3800         # cfc2 $t2, $7
    sw $t0, 0x14($a0)
    sw $t1, 0x18($a0)
    sw $t2, 0x1C($a0)
    jr $ra
     nop

# @library main 8003ADF8 ReadLightMatrix
.section .text.ReadLightMatrix, "ax", @progbits
.globl ReadLightMatrix
ReadLightMatrix:
    .word 0x48484000         # cfc2 $t0, $8
    .word 0x48494800         # cfc2 $t1, $9
    .word 0x484A5000         # cfc2 $t2, $10
    .word 0x484B5800         # cfc2 $t3, $11
    .word 0x484C6000         # cfc2 $t4, $12
    sw $t0, 0x0($a0)
    sw $t1, 0x4($a0)
    sw $t2, 0x8($a0)
    sw $t3, 0xC($a0)
    sw $t4, 0x10($a0)
    .word 0x48486800         # cfc2 $t0, $13
    .word 0x48497000         # cfc2 $t1, $14
    .word 0x484A7800         # cfc2 $t2, $15
    sw $t0, 0x14($a0)
    sw $t1, 0x18($a0)
    sw $t2, 0x1C($a0)
    jr $ra
     nop

# @library main 8003AE40 ReadColorMatrix
.section .text.ReadColorMatrix, "ax", @progbits
.globl ReadColorMatrix
ReadColorMatrix:
    .word 0x48488000         # cfc2 $t0, $16
    .word 0x48498800         # cfc2 $t1, $17
    .word 0x484A9000         # cfc2 $t2, $18
    .word 0x484B9800         # cfc2 $t3, $19
    .word 0x484CA000         # cfc2 $t4, $20
    sw $t0, 0x0($a0)
    sw $t1, 0x4($a0)
    sw $t2, 0x8($a0)
    sw $t3, 0xC($a0)
    sw $t4, 0x10($a0)
    .word 0x4848A800         # cfc2 $t0, $21
    .word 0x4849B000         # cfc2 $t1, $22
    .word 0x484AB800         # cfc2 $t2, $23
    sw $t0, 0x14($a0)
    sw $t1, 0x18($a0)
    sw $t2, 0x1C($a0)
    jr $ra
     nop

# @library main 8003AE94 MulMatrix
.section .text.MulMatrix, "ax", @progbits
.globl MulMatrix
MulMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    lhu $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0xC($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x2($a1)
    lw $t1, 0x8($a1)
    lh $t2, 0xE($a1)
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    mfc2 $t3, $9
    mfc2 $t4, $10
    mfc2 $t5, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x4($a1)
    lw $t1, 0x8($a1)
    lw $t2, 0x10($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mfc2 $t6, $9
    mfc2 $t7, $10
    mfc2 $t8, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    andi $t3, $t3, 0xFFFF
    sll $t6, $t6, 16
    or $t6, $t6, $t3
    sw $t6, 0x0($a0)
    andi $t5, $t5, 0xFFFF
    sll $t8, $t8, 16
    or $t8, $t8, $t5
    sw $t8, 0xC($a0)
    mfc2 $t0, $9
    mfc2 $t1, $10
    andi $t0, $t0, 0xFFFF
    sll $t4, $t4, 16
    or $t0, $t0, $t4
    sw $t0, 0x4($a0)
    andi $t7, $t7, 0xFFFF
    sll $t1, $t1, 16
    or $t1, $t1, $t7
    sw $t1, 0x8($a0)
    swc2 $11, 0x10($a0)
    addu $v0, $a0, $zero
    jr $ra
     nop

# @library main 8003AFA4 MulMatrix2
.section .text.MulMatrix2, "ax", @progbits
.globl MulMatrix2
MulMatrix2:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    lhu $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0xC($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x2($a1)
    lw $t1, 0x8($a1)
    lh $t2, 0xE($a1)
    sll $t1, $t1, 16
    or $t0, $t0, $t1
    mfc2 $t3, $9
    mfc2 $t4, $10
    mfc2 $t5, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    lhu $t0, 0x4($a1)
    lw $t1, 0x8($a1)
    lw $t2, 0x10($a1)
    lui $at, 0xFFFF
    and $t1, $t1, $at
    or $t0, $t0, $t1
    mfc2 $t6, $9
    mfc2 $t7, $10
    mfc2 $t8, $11
    mtc2 $t0, $0
    mtc2 $t2, $1
    nop
    .word 0x4A486012         # cop2 0x0486012
    andi $t3, $t3, 0xFFFF
    sll $t6, $t6, 16
    or $t6, $t6, $t3
    sw $t6, 0x0($a1)
    andi $t5, $t5, 0xFFFF
    sll $t8, $t8, 16
    or $t8, $t8, $t5
    sw $t8, 0xC($a1)
    mfc2 $t0, $9
    mfc2 $t1, $10
    andi $t0, $t0, 0xFFFF
    sll $t4, $t4, 16
    or $t0, $t0, $t4
    sw $t0, 0x4($a1)
    andi $t7, $t7, 0xFFFF
    sll $t1, $t1, 16
    or $t1, $t1, $t7
    sw $t1, 0x8($a1)
    swc2 $11, 0x10($a1)
    addu $v0, $a1, $zero
    jr $ra
     nop

# @library main 8003B0B4 ApplyMatrix
.section .text.ApplyMatrix, "ax", @progbits
.globl ApplyMatrix
ApplyMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    lwc2 $0, 0x0($a1)
    lwc2 $1, 0x4($a1)
    nop
    .word 0x4A486012         # cop2 0x0486012
    swc2 $25, 0x0($a2)
    swc2 $26, 0x4($a2)
    swc2 $27, 0x8($a2)
    addu $v0, $a2, $zero
    jr $ra
     nop

# @library main 8003B104 ApplyMatrixSV
.section .text.ApplyMatrixSV, "ax", @progbits
.globl ApplyMatrixSV
ApplyMatrixSV:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    lwc2 $0, 0x0($a1)
    lwc2 $1, 0x4($a1)
    nop
    .word 0x4A486012         # cop2 0x0486012
    mfc2 $t0, $9
    mfc2 $t1, $10
    mfc2 $t2, $11
    sh $t0, 0x0($a2)
    sh $t1, 0x2($a2)
    sh $t2, 0x4($a2)
    addu $v0, $a2, $zero
    jr $ra
     nop

# @library main 8003B164 TransMatrix
.section .text.TransMatrix, "ax", @progbits
.globl TransMatrix
TransMatrix:
    lw $t0, 0x0($a1)
    lw $t1, 0x4($a1)
    lw $t2, 0x8($a1)
    sw $t0, 0x14($a0)
    sw $t1, 0x18($a0)
    sw $t2, 0x1C($a0)
    addu $v0, $a0, $zero
    jr $ra
     nop

# @library main 8003B194 ScaleMatrix
.section .text.ScaleMatrix, "ax", @progbits
.globl ScaleMatrix
ScaleMatrix:
    lw $t0, 0x0($a0)
    lw $t3, 0x0($a1)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t3
    lw $t4, 0x4($a1)
    sra $t2, $t0, 16
    lw $t5, 0x8($a1)
    lw $t0, 0x4($a0)
    addu $v0, $a0, $zero
    mflo $t1
    sra $t1, $t1, 12
    andi $t1, $t1, 0xFFFF
    multu $t2, $t4
    mflo $t2
    sra $t2, $t2, 12
    sll $t2, $t2, 16
    or $t1, $t1, $t2
    sw $t1, 0x0($a0)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t5
    sra $t2, $t0, 16
    lw $t0, 0x8($a0)
    mflo $t1
    sra $t1, $t1, 12
    andi $t1, $t1, 0xFFFF
    multu $t2, $t3
    mflo $t2
    sra $t2, $t2, 12
    sll $t2, $t2, 16
    or $t1, $t1, $t2
    sw $t1, 0x4($a0)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t4
    sra $t2, $t0, 16
    lw $t0, 0xC($a0)
    mflo $t1
    sra $t1, $t1, 12
    andi $t1, $t1, 0xFFFF
    multu $t2, $t5
    mflo $t2
    sra $t2, $t2, 12
    sll $t2, $t2, 16
    or $t1, $t1, $t2
    sw $t1, 0x8($a0)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t3
    sra $t2, $t0, 16
    lw $t0, 0x10($a0)
    mflo $t1
    sra $t1, $t1, 12
    andi $t1, $t1, 0xFFFF
    multu $t2, $t4
    mflo $t2
    sra $t2, $t2, 12
    sll $t2, $t2, 16
    or $t1, $t1, $t2
    sw $t1, 0xC($a0)
    andi $t1, $t0, 0xFFFF
    sll $t1, $t1, 16
    sra $t1, $t1, 16
    multu $t1, $t5
    mflo $t1
    sra $t1, $t1, 12
    jr $ra
     sw $t1, 0x10($a0)

# @library main 8003B2C4 SetRotMatrix
.section .text.SetRotMatrix, "ax", @progbits
.globl SetRotMatrix
SetRotMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C90800         # ctc2 $t1, $1
    .word 0x48CA1000         # ctc2 $t2, $2
    .word 0x48CB1800         # ctc2 $t3, $3
    .word 0x48CC2000         # ctc2 $t4, $4
    jr $ra
     nop

# @library main 8003B2F4 SetLightMatrix
.section .text.SetLightMatrix, "ax", @progbits
.globl SetLightMatrix
SetLightMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C84000         # ctc2 $t0, $8
    .word 0x48C94800         # ctc2 $t1, $9
    .word 0x48CA5000         # ctc2 $t2, $10
    .word 0x48CB5800         # ctc2 $t3, $11
    .word 0x48CC6000         # ctc2 $t4, $12
    jr $ra
     nop

# @library main 8003B324 SetColorMatrix
.section .text.SetColorMatrix, "ax", @progbits
.globl SetColorMatrix
SetColorMatrix:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    lw $t3, 0xC($a0)
    lw $t4, 0x10($a0)
    .word 0x48C88000         # ctc2 $t0, $16
    .word 0x48C98800         # ctc2 $t1, $17
    .word 0x48CA9000         # ctc2 $t2, $18
    .word 0x48CB9800         # ctc2 $t3, $19
    .word 0x48CCA000         # ctc2 $t4, $20
    jr $ra
     nop

# @library main 8003B354 SetTransMatrix
.section .text.SetTransMatrix, "ax", @progbits
.globl SetTransMatrix
SetTransMatrix:
    lw $t0, 0x14($a0)
    lw $t1, 0x18($a0)
    lw $t2, 0x1C($a0)
    .word 0x48C82800         # ctc2 $t0, $5
    .word 0x48C93000         # ctc2 $t1, $6
    .word 0x48CA3800         # ctc2 $t2, $7
    jr $ra
     nop

# @library main 8003B374 SetVertex0
.section .text.SetVertex0, "ax", @progbits
.globl SetVertex0
SetVertex0:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    jr $ra
     nop

# @library main 8003B384 SetVertex1
.section .text.SetVertex1, "ax", @progbits
.globl SetVertex1
SetVertex1:
    lwc2 $2, 0x0($a0)
    lwc2 $3, 0x4($a0)
    jr $ra
     nop

# @library main 8003B394 SetVertex2
.section .text.SetVertex2, "ax", @progbits
.globl SetVertex2
SetVertex2:
    lwc2 $4, 0x0($a0)
    lwc2 $5, 0x4($a0)
    jr $ra
     nop

# @library main 8003B3A4 SetVertexTri
.section .text.SetVertexTri, "ax", @progbits
.globl SetVertexTri
SetVertexTri:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    jr $ra
     nop

# @library main 8003B3C4 SetRGBfifo
.section .text.SetRGBfifo, "ax", @progbits
.globl SetRGBfifo
SetRGBfifo:
    lwc2 $20, 0x0($a0)
    lwc2 $21, 0x0($a1)
    lwc2 $22, 0x0($a2)
    jr $ra
     nop

# @library main 8003B3D8 SetIR123
.section .text.SetIR123, "ax", @progbits
.globl SetIR123
SetIR123:
    mtc2 $a0, $9
    mtc2 $a1, $10
    mtc2 $a2, $11
    jr $ra
     nop

# @library main 8003B3EC SetIR0
.section .text.SetIR0, "ax", @progbits
.globl SetIR0
SetIR0:
    mtc2 $a0, $8
    jr $ra
     nop

# @library main 8003B3F8 SetSZfifo3
.section .text.SetSZfifo3, "ax", @progbits
.globl SetSZfifo3
SetSZfifo3:
    mtc2 $a0, $17
    mtc2 $a1, $18
    mtc2 $a2, $19
    jr $ra
     nop

# @library main 8003B40C SetSZfifo4
.section .text.SetSZfifo4, "ax", @progbits
.globl SetSZfifo4
SetSZfifo4:
    mtc2 $a0, $16
    mtc2 $a1, $17
    mtc2 $a2, $18
    mtc2 $a3, $19
    jr $ra
     nop

# @library main 8003B424 SetSXSYfifo
.section .text.SetSXSYfifo, "ax", @progbits
.globl SetSXSYfifo
SetSXSYfifo:
    mtc2 $a0, $12
    mtc2 $a1, $13
    mtc2 $a2, $14
    jr $ra
     nop

# @library main 8003B438 SetRii
.section .text.SetRii, "ax", @progbits
.globl SetRii
SetRii:
    .word 0x48C40000         # ctc2 $a0, $0
    .word 0x48C51000         # ctc2 $a1, $2
    .word 0x48C62000         # ctc2 $a2, $4
    jr $ra
     nop

# @library main 8003B44C SetMAC123
.section .text.SetMAC123, "ax", @progbits
.globl SetMAC123
SetMAC123:
    mtc2 $a0, $25
    mtc2 $a1, $26
    mtc2 $a2, $27
    jr $ra
     nop

# @library main 8003B460 SetData32
.section .text.SetData32, "ax", @progbits
.globl SetData32
SetData32:
    mtc2 $a0, $30
    jr $ra
     nop

# @library main 8003B46C SetDQA
.section .text.SetDQA, "ax", @progbits
.globl SetDQA
SetDQA:
    .word 0x48C4D800         # ctc2 $a0, $27
    jr $ra
     nop

# @library main 8003B478 SetDQB
.section .text.SetDQB, "ax", @progbits
.globl SetDQB
SetDQB:
    .word 0x48C4E000         # ctc2 $a0, $28
    jr $ra
     nop

# @library main 8003B484 ReadGeomOffset
.section .text.ReadGeomOffset, "ax", @progbits
.globl ReadGeomOffset
ReadGeomOffset:
    .word 0x4848C000         # cfc2 $t0, $24
    .word 0x4849C800         # cfc2 $t1, $25
    sra $t0, $t0, 16
    sra $t1, $t1, 16
    sw $t0, 0x0($a0)
    sw $t1, 0x0($a1)
    jr $ra
     nop

# @library main 8003B4A4 ReadGeomScreen
.section .text.ReadGeomScreen, "ax", @progbits
.globl ReadGeomScreen
ReadGeomScreen:
    .word 0x4842D000         # cfc2 $v0, $26
    jr $ra
     nop

# @library main 8003B4B4 SetBackColor
.section .text.SetBackColor, "ax", @progbits
.globl SetBackColor
SetBackColor:
    sll $a0, $a0, 4
    sll $a1, $a1, 4
    sll $a2, $a2, 4
    .word 0x48C46800         # ctc2 $a0, $13
    .word 0x48C57000         # ctc2 $a1, $14
    .word 0x48C67800         # ctc2 $a2, $15
    jr $ra
     nop

# @library main 8003B4D4 SetFarColor
.section .text.SetFarColor, "ax", @progbits
.globl SetFarColor
SetFarColor:
    sll $a0, $a0, 4
    sll $a1, $a1, 4
    sll $a2, $a2, 4
    .word 0x48C4A800         # ctc2 $a0, $21
    .word 0x48C5B000         # ctc2 $a1, $22
    .word 0x48C6B800         # ctc2 $a2, $23
    jr $ra
     nop

# @library main 8003B4F4 SetGeomOffset
.section .text.SetGeomOffset, "ax", @progbits
.globl SetGeomOffset
SetGeomOffset:
    sll $a0, $a0, 16
    sll $a1, $a1, 16
    .word 0x48C4C000         # ctc2 $a0, $24
    .word 0x48C5C800         # ctc2 $a1, $25
    jr $ra
     nop

# @library main 8003B514 SetGeomScreen
.section .text.SetGeomScreen, "ax", @progbits
.globl SetGeomScreen
SetGeomScreen:
    .word 0x48C4D000         # ctc2 $a0, $26
    jr $ra
     nop

# @library main 8003B524 LocalLight
.section .text.LocalLight, "ax", @progbits
.globl LocalLight
LocalLight:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    nop
    .word 0x4A4A6412         # cop2 0x04A6412
    swc2 $9, 0x0($a1)
    swc2 $10, 0x4($a1)
    swc2 $11, 0x8($a1)
    jr $ra
     nop

# @library main 8003B548 DpqColor
.section .text.DpqColor, "ax", @progbits
.globl DpqColor
DpqColor:
    lwc2 $6, 0x0($a0)
    mtc2 $a1, $8
    nop
    .word 0x4A780010         # cop2 0x0780010
    swc2 $22, 0x0($a2)
    jr $ra
     nop

# @library main 8003B564 NormalColor
.section .text.NormalColor, "ax", @progbits
.globl NormalColor
NormalColor:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    nop
    .word 0x4AC8041E         # cop2 0x0C8041E
    swc2 $22, 0x0($a1)
    jr $ra
     nop

# @library main 8003B580 NormalColor3
.section .text.NormalColor3, "ax", @progbits
.globl NormalColor3
NormalColor3:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    nop
    .word 0x4AD80420         # cop2 0x0D80420
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    swc2 $20, 0x0($a3)
    swc2 $21, 0x0($t0)
    swc2 $22, 0x0($t1)
    jr $ra
     nop

# @library main 8003B5BC NormalColorDpq
.section .text.NormalColorDpq, "ax", @progbits
.globl NormalColorDpq
NormalColorDpq:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $6, 0x0($a1)
    mtc2 $a2, $8
    nop
    .word 0x4AE80413         # cop2 0x0E80413
    swc2 $22, 0x0($a3)
    jr $ra
     nop

# @library main 8003B5E0 NormalColorDpq3
.section .text.NormalColorDpq3, "ax", @progbits
.globl NormalColorDpq3
NormalColorDpq3:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    lwc2 $6, 0x0($a3)
    lwc2 $8, 0x10($sp)
    nop
    .word 0x4AF80416         # cop2 0x0F80416
    lw $t0, 0x14($sp)
    lw $t1, 0x18($sp)
    lw $t2, 0x1C($sp)
    swc2 $20, 0x0($t0)
    swc2 $21, 0x0($t1)
    swc2 $22, 0x0($t2)
    jr $ra
     nop

# @library main 8003B628 NormalColorCol
.section .text.NormalColorCol, "ax", @progbits
.globl NormalColorCol
NormalColorCol:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $6, 0x0($a1)
    nop
    .word 0x4B08041B         # cop2 0x108041B
    swc2 $22, 0x0($a2)
    jr $ra
     nop

# @library main 8003B648 NormalColorCol3
.section .text.NormalColorCol3, "ax", @progbits
.globl NormalColorCol3
NormalColorCol3:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    lwc2 $6, 0x0($a3)
    nop
    .word 0x4B18043F         # cop2 0x118043F
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    lw $t2, 0x18($sp)
    swc2 $20, 0x0($t0)
    swc2 $21, 0x0($t1)
    swc2 $22, 0x0($t2)
    jr $ra
     nop

# @library main 8003B68C ColorDpq
.section .text.ColorDpq, "ax", @progbits
.globl ColorDpq
ColorDpq:
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    lwc2 $6, 0x0($a1)
    mtc2 $a2, $8
    nop
    .word 0x4B280414         # cop2 0x1280414
    swc2 $22, 0x0($a3)
    jr $ra
     nop

# @library main 8003B6B4 ColorCol
.section .text.ColorCol, "ax", @progbits
.globl ColorCol
ColorCol:
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    lwc2 $6, 0x0($a1)
    nop
    .word 0x4B38041C         # cop2 0x138041C
    swc2 $22, 0x0($a2)
    jr $ra
     nop

# @library main 8003B6D8 func_8003B6D8
.section .text.func_8003B6D8, "ax", @progbits
.globl func_8003B6D8
func_8003B6D8:
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $v0, $7
    jr $ra
     nop

# @library main 8003B6E8 func_8003B6E8
.section .text.func_8003B6E8, "ax", @progbits
.globl func_8003B6E8
func_8003B6E8:
    .word 0x4B68002E         # cop2 0x168002E
    mfc2 $v0, $7
    jr $ra
     nop

# @library main 8003B704 LightColor
.section .text.LightColor, "ax", @progbits
.globl LightColor
LightColor:
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    nop
    .word 0x4A4DA412         # cop2 0x04DA412
    swc2 $9, 0x0($a1)
    swc2 $10, 0x4($a1)
    swc2 $11, 0x8($a1)
    jr $ra
     nop

# @library main 8003B72C DpqColorLight
.section .text.DpqColorLight, "ax", @progbits
.globl DpqColorLight
DpqColorLight:
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    lwc2 $6, 0x0($a1)
    mtc2 $a2, $8
    nop
    .word 0x4A680029         # cop2 0x0680029
    swc2 $22, 0x0($a3)
    jr $ra
     nop

# @library main 8003B754 DpqColor3
.section .text.DpqColor3, "ax", @progbits
.globl DpqColor3
DpqColor3:
    lwc2 $20, 0x0($a0)
    lwc2 $21, 0x0($a1)
    lwc2 $22, 0x0($a2)
    lwc2 $6, 0x0($a2)
    mtc2 $a3, $8
    nop
    .word 0x4AF8002A         # cop2 0x0F8002A
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    lw $t2, 0x18($sp)
    swc2 $20, 0x0($t0)
    swc2 $21, 0x0($t1)
    swc2 $22, 0x0($t2)
    jr $ra
     nop

# @library main 8003B790 Intpl
.section .text.Intpl, "ax", @progbits
.globl Intpl
Intpl:
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    mtc2 $a1, $8
    nop
    .word 0x4A980011         # cop2 0x0980011
    swc2 $22, 0x0($a2)
    jr $ra
     nop

# @library main 8003B7B4 Square12
.section .text.Square12, "ax", @progbits
.globl Square12
Square12:
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    nop
    .word 0x4AA80428         # cop2 0x0A80428
    swc2 $25, 0x0($a1)
    swc2 $26, 0x4($a1)
    swc2 $27, 0x8($a1)
    jr $ra
     addu $v0, $a1, $zero

# @library main 8003B7DC Square0
.section .text.Square0, "ax", @progbits
.globl Square0
Square0:
    lwc2 $9, 0x0($a0)
    lwc2 $10, 0x4($a0)
    lwc2 $11, 0x8($a0)
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    swc2 $25, 0x0($a1)
    swc2 $26, 0x4($a1)
    swc2 $27, 0x8($a1)
    jr $ra
     addu $v0, $a1, $zero

# @library main 8003B804 AverageZ3
.section .text.AverageZ3, "ax", @progbits
.globl AverageZ3
AverageZ3:
    mtc2 $a0, $17
    mtc2 $a1, $18
    mtc2 $a2, $19
    nop
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $v0, $7
    jr $ra
     nop

# @library main 8003B824 AverageZ4
.section .text.AverageZ4, "ax", @progbits
.globl AverageZ4
AverageZ4:
    mtc2 $a0, $16
    mtc2 $a1, $17
    mtc2 $a2, $18
    mtc2 $a3, $19
    nop
    .word 0x4B68002E         # cop2 0x168002E
    mfc2 $v0, $7
    jr $ra
     nop

# @library main 8003B848 OuterProduct12
.section .text.OuterProduct12, "ax", @progbits
.globl OuterProduct12
OuterProduct12:
    .word 0x484D0000         # cfc2 $t5, $0
    .word 0x484E1000         # cfc2 $t6, $2
    .word 0x484F2000         # cfc2 $t7, $4
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C91000         # ctc2 $t1, $2
    .word 0x48CA2000         # ctc2 $t2, $4
    lwc2 $11, 0x8($a1)
    lwc2 $9, 0x0($a1)
    lwc2 $10, 0x4($a1)
    nop
    .word 0x4B78000C         # cop2 0x178000C
    swc2 $25, 0x0($a2)
    swc2 $26, 0x4($a2)
    swc2 $27, 0x8($a2)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE1000         # ctc2 $t6, $2
    .word 0x48CF2000         # ctc2 $t7, $4
    jr $ra
     nop

# @library main 8003B8A0 OuterProduct0
.section .text.OuterProduct0, "ax", @progbits
.globl OuterProduct0
OuterProduct0:
    .word 0x484D0000         # cfc2 $t5, $0
    .word 0x484E1000         # cfc2 $t6, $2
    .word 0x484F2000         # cfc2 $t7, $4
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    .word 0x48C80000         # ctc2 $t0, $0
    .word 0x48C91000         # ctc2 $t1, $2
    .word 0x48CA2000         # ctc2 $t2, $4
    lwc2 $11, 0x8($a1)
    lwc2 $9, 0x0($a1)
    lwc2 $10, 0x4($a1)
    nop
    .word 0x4B70000C         # cop2 0x170000C
    swc2 $25, 0x0($a2)
    swc2 $26, 0x4($a2)
    swc2 $27, 0x8($a2)
    .word 0x48CD0000         # ctc2 $t5, $0
    .word 0x48CE1000         # ctc2 $t6, $2
    .word 0x48CF2000         # ctc2 $t7, $4
    jr $ra
     nop

# @library main 8003B8F8 Lzc
.section .text.Lzc, "ax", @progbits
.globl Lzc
Lzc:
    mtc2 $a0, $30
    nop
    nop
    mfc2 $v0, $31
    jr $ra
     nop

# @library main 8003B914 RotTransSV
.section .text.RotTransSV, "ax", @progbits
.globl RotTransSV
RotTransSV:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    nop
    .word 0x4A480012         # cop2 0x0480012
    mfc2 $v0, $9
    mfc2 $v1, $10
    swc2 $11, 0x4($a1)
    sh $v0, 0x0($a1)
    sh $v1, 0x2($a1)
    .word 0x4842F800         # cfc2 $v0, $31
    jr $ra
     sw $v0, 0x0($a2)

# @library main 8003B944 SquareSS12
.section .text.SquareSS12, "ax", @progbits
.globl SquareSS12
SquareSS12:
    lh $v0, 0x0($a0)
    lh $v1, 0x2($a0)
    mtc2 $v0, $9
    mtc2 $v1, $10
    lwc2 $11, 0x4($a0)
    nop
    .word 0x4AA80428         # cop2 0x0A80428
    mfc2 $v0, $9
    mfc2 $v1, $10
    swc2 $11, 0x4($a1)
    sh $v0, 0x0($a1)
    sh $v1, 0x2($a1)
    jr $ra
     addu $v0, $a1, $zero

# @library main 8003B97C SquareSS0
.section .text.SquareSS0, "ax", @progbits
.globl SquareSS0
SquareSS0:
    lh $v0, 0x0($a0)
    lh $v1, 0x2($a0)
    mtc2 $v0, $9
    mtc2 $v1, $10
    lwc2 $11, 0x4($a0)
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    mfc2 $v0, $9
    mfc2 $v1, $10
    swc2 $11, 0x4($a1)
    sh $v0, 0x0($a1)
    sh $v1, 0x2($a1)
    jr $ra
     addu $v0, $a1, $zero

# @library main 8003B9B4 SquareSL12
.section .text.SquareSL12, "ax", @progbits
.globl SquareSL12
SquareSL12:
    lh $v0, 0x0($a0)
    lh $v1, 0x2($a0)
    mtc2 $v0, $9
    mtc2 $v1, $10
    lwc2 $11, 0x4($a0)
    nop
    .word 0x4AA80428         # cop2 0x0A80428
    swc2 $9, 0x0($a1)
    swc2 $10, 0x4($a1)
    swc2 $11, 0x8($a1)
    jr $ra
     addu $v0, $a1, $zero

# @library main 8003B9E4 SquareSL0
.section .text.SquareSL0, "ax", @progbits
.globl SquareSL0
SquareSL0:
    lh $v0, 0x0($a0)
    lh $v1, 0x2($a0)
    mtc2 $v0, $9
    mtc2 $v1, $10
    lwc2 $11, 0x4($a0)
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    swc2 $9, 0x0($a1)
    swc2 $10, 0x4($a1)
    swc2 $11, 0x8($a1)
    jr $ra
     addu $v0, $a1, $zero

# @library main 8003BA14 RotTransPers
.section .text.RotTransPers, "ax", @progbits
.globl RotTransPers
RotTransPers:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    nop
    .word 0x4A180001         # cop2 0x0180001
    swc2 $14, 0x0($a1)
    swc2 $8, 0x0($a2)
    .word 0x4843F800         # cfc2 $v1, $31
    mfc2 $v0, $19
    sw $v1, 0x0($a3)
    jr $ra
     sra $v0, $v0, 2

# @library main 8003BA44 RotTransPers3
.section .text.RotTransPers3, "ax", @progbits
.globl RotTransPers3
RotTransPers3:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    lw $t2, 0x18($sp)
    lw $t3, 0x1C($sp)
    swc2 $12, 0x0($a3)
    swc2 $13, 0x0($t0)
    swc2 $14, 0x0($t1)
    swc2 $8, 0x0($t2)
    .word 0x4843F800         # cfc2 $v1, $31
    mfc2 $v0, $19
    sw $v1, 0x0($t3)
    jr $ra
     sra $v0, $v0, 2

# @library main 8003BAA4 RotTrans
.section .text.RotTrans, "ax", @progbits
.globl RotTrans
RotTrans:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    nop
    .word 0x4A480012         # cop2 0x0480012
    swc2 $25, 0x0($a1)
    swc2 $26, 0x4($a1)
    swc2 $27, 0x8($a1)
    .word 0x4842F800         # cfc2 $v0, $31
    jr $ra
     sw $v0, 0x0($a2)

# @library main 8003BAD4 RotTransPers4
.section .text.RotTransPers4, "ax", @progbits
.globl RotTransPers4
RotTransPers4:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    lw $t2, 0x18($sp)
    swc2 $12, 0x0($t0)
    swc2 $13, 0x0($t1)
    swc2 $14, 0x0($t2)
    .word 0x4843F800         # cfc2 $v1, $31
    lwc2 $0, 0x0($a3)
    lwc2 $1, 0x4($a3)
    nop
    .word 0x4A180001         # cop2 0x0180001
    lw $t0, 0x1C($sp)
    lw $t1, 0x20($sp)
    lw $t2, 0x24($sp)
    swc2 $14, 0x0($t0)
    swc2 $8, 0x0($t1)
    .word 0x4848F800         # cfc2 $t0, $31
    mfc2 $v0, $19
    or $t0, $t0, $v1
    sw $t0, 0x0($t2)
    jr $ra
     sra $v0, $v0, 2

# @library main 8003BB54 RotAverage3
.section .text.RotAverage3, "ax", @progbits
.globl RotAverage3
RotAverage3:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    lw $t2, 0x18($sp)
    lw $t3, 0x1C($sp)
    swc2 $12, 0x0($a3)
    swc2 $13, 0x0($t0)
    swc2 $14, 0x0($t1)
    .word 0x4848F800         # cfc2 $t0, $31
    swc2 $8, 0x0($t2)
    sw $t0, 0x0($t3)
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $v0, $7
    jr $ra
     nop

# @library main 8003BBB4 RotAverage4
.section .text.RotAverage4, "ax", @progbits
.globl RotAverage4
RotAverage4:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    lw $t2, 0x18($sp)
    swc2 $12, 0x0($t0)
    swc2 $13, 0x0($t1)
    swc2 $14, 0x0($t2)
    .word 0x4843F800         # cfc2 $v1, $31
    lwc2 $0, 0x0($a3)
    lwc2 $1, 0x4($a3)
    nop
    .word 0x4A180001         # cop2 0x0180001
    lw $t0, 0x1C($sp)
    lw $t1, 0x20($sp)
    lw $t2, 0x24($sp)
    swc2 $14, 0x0($t0)
    .word 0x4848F800         # cfc2 $t0, $31
    swc2 $8, 0x0($t1)
    or $t0, $t0, $v1
    sw $t0, 0x0($t2)
    .word 0x4B68002E         # cop2 0x168002E
    mfc2 $v0, $7
    jr $ra
     nop

# @library main 8003BC34 RotAverageNclip3
.section .text.RotAverageNclip3, "ax", @progbits
.globl RotAverageNclip3
RotAverageNclip3:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $t0, 0x20($sp)
    .word 0x4849F800         # cfc2 $t1, $31
    nop
    sw $t1, 0x0($t0)
    .word 0x4B400006         # cop2 0x1400006
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    lw $t2, 0x18($sp)
    mfc2 $v0, $24
    nop
    bgtz $v0, .L8003BC8C
     nop
    b .L8003BCB4
     nop
.L8003BC8C:
    swc2 $12, 0x0($a3)
    swc2 $13, 0x0($t0)
    swc2 $14, 0x0($t1)
    swc2 $8, 0x0($t2)
    nop
    .word 0x4B58002D         # cop2 0x158002D
    lw $t1, 0x1C($sp)
    mfc2 $t0, $7
    nop
    sw $t0, 0x0($t1)
.L8003BCB4:
    jr $ra
     nop

# @library main 8003BCC4 RotAverageNclip4
.section .text.RotAverageNclip4, "ax", @progbits
.globl RotAverageNclip4
RotAverageNclip4:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    lwc2 $2, 0x0($a1)
    lwc2 $3, 0x4($a1)
    lwc2 $4, 0x0($a2)
    lwc2 $5, 0x4($a2)
    nop
    .word 0x4A280030         # cop2 0x0280030
    lw $t0, 0x28($sp)
    .word 0x4843F800         # cfc2 $v1, $31
    nop
    sw $v1, 0x0($t0)
    .word 0x4B400006         # cop2 0x1400006
    lw $t0, 0x10($sp)
    lw $t1, 0x14($sp)
    lw $t2, 0x18($sp)
    mfc2 $v0, $24
    nop
    bgtz $v0, .L8003BD1C
     nop
    b .L8003BD6C
     nop
.L8003BD1C:
    swc2 $12, 0x0($t0)
    swc2 $13, 0x0($t1)
    swc2 $14, 0x0($t2)
    lwc2 $0, 0x0($a3)
    lwc2 $1, 0x4($a3)
    nop
    .word 0x4A180001         # cop2 0x0180001
    lw $t0, 0x1C($sp)
    lw $t1, 0x20($sp)
    lw $t2, 0x28($sp)
    swc2 $14, 0x0($t0)
    .word 0x484BF800         # cfc2 $t3, $31
    swc2 $8, 0x0($t1)
    or $t3, $t3, $v1
    sw $t3, 0x0($t2)
    .word 0x4B68002E         # cop2 0x168002E
    lw $t1, 0x24($sp)
    mfc2 $t0, $7
    nop
    sw $t0, 0x0($t1)
.L8003BD6C:
    jr $ra
     nop

# @library main 8003BD74 TransposeMatrix
.section .text.TransposeMatrix, "ax", @progbits
.globl TransposeMatrix
TransposeMatrix:
    lh $t1, 0x0($a0)
    addu $v0, $a1, $zero
    sh $t1, 0x0($a1)
    lh $t2, 0x6($a0)
    lh $t1, 0xC($a0)
    sh $t2, 0x2($a1)
    lh $t3, 0x2($a0)
    sh $t1, 0x4($a1)
    lh $t2, 0x8($a0)
    sh $t3, 0x6($a1)
    lh $t1, 0xE($a0)
    sh $t2, 0x8($a1)
    lh $t3, 0x4($a0)
    sh $t1, 0xA($a1)
    lh $t2, 0xA($a0)
    sh $t3, 0xC($a1)
    lh $t1, 0x10($a0)
    sh $t2, 0xE($a1)
    jr $ra
     sh $t1, 0x10($a1)

# @library main 8003BDC4 RotMatrix
.section .text.RotMatrix, "ax", @progbits
.globl RotMatrix
RotMatrix:
    lh $t7, 0x0($a0)
    addu $v0, $a1, $zero
    bgez $t7, .L8003BE08
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003BDE0
     andi $t7, $t7, 0xFFF
.L8003BDE0:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t3, $zero, $t8
    j .L8003BE28
     sra $t0, $t9, 16
.L8003BE08:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t3, $t8, 16
    sra $t0, $t9, 16
.L8003BE28:
    lh $t7, 0x2($a0)
    nop
    bgez $t7, .L8003BE6C
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003BE44
     andi $t7, $t7, 0xFFF
.L8003BE44:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t4, $t9, 16
    sra $t4, $t4, 16
    subu $t6, $zero, $t4
    j .L8003BE90
     sra $t1, $t9, 16
.L8003BE6C:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t4, $zero, $t6
    sra $t1, $t9, 16
.L8003BE90:
    multu $t1, $t3
    lh $t7, 0x4($a0)
    sh $t6, 0x4($a1)
    mflo $t8
    subu $t9, $zero, $t8
    sra $t6, $t9, 12
    multu $t1, $t0
    sh $t6, 0xA($a1)
    bgez $t7, .L8003BEF8
     andi $t9, $t7, 0xFFF
    mflo $t8
    sra $t6, $t8, 12
    sh $t6, 0x10($a1)
    subu $t7, $zero, $t7
    bgez $t7, .L8003BED0
     andi $t7, $t7, 0xFFF
.L8003BED0:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t5, $zero, $t8
    j .L8003BF24
     sra $t2, $t9, 16
.L8003BEF8:
    mflo $t7
    sra $t6, $t7, 12
    sh $t6, 0x10($a1)
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t5, $t8, 16
    sra $t2, $t9, 16
.L8003BF24:
    multu $t2, $t1
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    sh $t6, 0x0($a1)
    multu $t5, $t1
    nop
    nop
    mflo $t7
    subu $t6, $zero, $t7
    sra $t7, $t6, 12
    multu $t2, $t4
    sh $t7, 0x2($a1)
    nop
    mflo $t7
    sra $t8, $t7, 12
    nop
    multu $t8, $t3
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    nop
    multu $t5, $t0
    nop
    nop
    mflo $t7
    sra $t9, $t7, 12
    subu $t7, $t9, $t6
    multu $t8, $t0
    sh $t7, 0x6($a1)
    nop
    mflo $t6
    sra $t7, $t6, 12
    nop
    multu $t5, $t3
    nop
    nop
    mflo $t6
    sra $t9, $t6, 12
    addu $t6, $t9, $t7
    multu $t5, $t4
    sh $t6, 0xC($a1)
    nop
    mflo $t7
    sra $t8, $t7, 12
    nop
    multu $t8, $t3
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    nop
    multu $t2, $t0
    nop
    nop
    mflo $t7
    sra $t9, $t7, 12
    addu $t7, $t9, $t6
    multu $t8, $t0
    sh $t7, 0x8($a1)
    nop
    mflo $t6
    sra $t7, $t6, 12
    nop
    multu $t2, $t3
    nop
    nop
    mflo $t6
    sra $t9, $t6, 12
    subu $t6, $t9, $t7
    sh $t6, 0xE($a1)
    jr $ra
     nop

# @library main 8003C054 RotMatrixYXZ
.section .text.RotMatrixYXZ, "ax", @progbits
.globl RotMatrixYXZ
RotMatrixYXZ:
    lh $t7, 0x0($a0)
    addu $v0, $a1, $zero
    bgez $t7, .L8003C098
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C070
     andi $t7, $t7, 0xFFF
.L8003C070:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t3, $zero, $t6
    j .L8003C0BC
     sra $t0, $t9, 16
.L8003C098:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t3, $t8, 16
    subu $t6, $zero, $t3
    sra $t0, $t9, 16
.L8003C0BC:
    lh $t7, 0x2($a0)
    nop
    bgez $t7, .L8003C100
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C0D8
     andi $t7, $t7, 0xFFF
.L8003C0D8:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t4, $zero, $t8
    j .L8003C120
     sra $t1, $t9, 16
.L8003C100:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t4, $t8, 16
    sra $t1, $t9, 16
.L8003C120:
    multu $t4, $t0
    lh $t7, 0x4($a0)
    sh $t6, 0xA($a1)
    mflo $t8
    sra $t6, $t8, 12
    nop
    multu $t1, $t0
    sh $t6, 0x4($a1)
    bgez $t7, .L8003C188
     andi $t9, $t7, 0xFFF
    mflo $t8
    sra $t6, $t8, 12
    sh $t6, 0x10($a1)
    subu $t7, $zero, $t7
    bgez $t7, .L8003C160
     andi $t7, $t7, 0xFFF
.L8003C160:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t5, $zero, $t8
    j .L8003C1B4
     sra $t2, $t9, 16
.L8003C188:
    mflo $t7
    sra $t6, $t7, 12
    sh $t6, 0x10($a1)
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t5, $t8, 16
    sra $t2, $t9, 16
.L8003C1B4:
    multu $t5, $t0
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    sh $t6, 0x6($a1)
    multu $t2, $t0
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    nop
    multu $t4, $t3
    sh $t6, 0x8($a1)
    nop
    mflo $t7
    sra $t8, $t7, 12
    nop
    multu $t8, $t5
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    nop
    multu $t1, $t2
    nop
    nop
    mflo $t7
    sra $t9, $t7, 12
    addu $t7, $t9, $t6
    multu $t1, $t5
    sh $t7, 0x0($a1)
    nop
    mflo $t6
    sra $t9, $t6, 12
    subu $t7, $zero, $t9
    multu $t8, $t2
    nop
    nop
    mflo $t6
    sra $t9, $t6, 12
    addu $t6, $t7, $t9
    multu $t1, $t3
    sh $t6, 0x2($a1)
    nop
    mflo $t7
    sra $t8, $t7, 12
    nop
    multu $t8, $t2
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    nop
    multu $t4, $t5
    nop
    nop
    mflo $t7
    sra $t9, $t7, 12
    addu $t7, $t9, $t6
    multu $t4, $t2
    sh $t7, 0xE($a1)
    nop
    mflo $t6
    sra $t9, $t6, 12
    subu $t7, $zero, $t9
    multu $t8, $t5
    nop
    nop
    mflo $t6
    sra $t9, $t6, 12
    addu $t6, $t7, $t9
    sh $t6, 0xC($a1)
    jr $ra
     nop

# @library main 8003C2E4 RotMatrixZYX
.section .text.RotMatrixZYX, "ax", @progbits
.globl RotMatrixZYX
RotMatrixZYX:
    lh $t7, 0x0($a0)
    addu $v0, $a1, $zero
    bgez $t7, .L8003C328
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C300
     andi $t7, $t7, 0xFFF
.L8003C300:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t3, $zero, $t6
    j .L8003C348
     sra $t0, $t9, 16
.L8003C328:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t3, $t8, 16
    sra $t0, $t9, 16
.L8003C348:
    lh $t7, 0x2($a0)
    nop
    bgez $t7, .L8003C38C
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C364
     andi $t7, $t7, 0xFFF
.L8003C364:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t4, $zero, $t6
    j .L8003C3B0
     sra $t1, $t9, 16
.L8003C38C:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t4, $t6, 16
    subu $t6, $zero, $t4
    sra $t1, $t9, 16
.L8003C3B0:
    multu $t3, $t1
    lh $t7, 0x4($a0)
    sh $t6, 0xC($a1)
    mflo $t8
    sra $t6, $t8, 12
    nop
    multu $t0, $t1
    sh $t6, 0xE($a1)
    bgez $t7, .L8003C418
     andi $t9, $t7, 0xFFF
    mflo $t8
    sra $t6, $t8, 12
    sh $t6, 0x10($a1)
    subu $t7, $zero, $t7
    bgez $t7, .L8003C3F0
     andi $t7, $t7, 0xFFF
.L8003C3F0:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t5, $zero, $t8
    j .L8003C444
     sra $t2, $t9, 16
.L8003C418:
    mflo $t7
    sra $t6, $t7, 12
    sh $t6, 0x10($a1)
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t5, $t8, 16
    sra $t2, $t9, 16
.L8003C444:
    multu $t1, $t2
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    sh $t6, 0x0($a1)
    multu $t5, $t1
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    nop
    multu $t3, $t4
    sh $t6, 0x6($a1)
    nop
    mflo $t7
    sra $t8, $t7, 12
    nop
    multu $t8, $t2
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    nop
    multu $t5, $t0
    nop
    nop
    mflo $t7
    sra $t9, $t7, 12
    subu $t7, $t6, $t9
    multu $t0, $t2
    sh $t7, 0x2($a1)
    nop
    mflo $t6
    sra $t7, $t6, 12
    nop
    multu $t8, $t5
    nop
    nop
    mflo $t6
    sra $t9, $t6, 12
    addu $t6, $t9, $t7
    multu $t4, $t0
    sh $t6, 0x8($a1)
    nop
    mflo $t7
    sra $t8, $t7, 12
    nop
    multu $t8, $t2
    nop
    nop
    mflo $t7
    sra $t6, $t7, 12
    nop
    multu $t3, $t5
    nop
    nop
    mflo $t7
    sra $t9, $t7, 12
    addu $t7, $t6, $t9
    multu $t3, $t2
    sh $t7, 0x4($a1)
    nop
    mflo $t6
    sra $t7, $t6, 12
    nop
    multu $t8, $t5
    nop
    nop
    mflo $t6
    sra $t9, $t6, 12
    subu $t6, $t9, $t7
    sh $t6, 0xA($a1)
    jr $ra
     nop

# @library main 8003C574 RotMatrixX
.section .text.RotMatrixX, "ax", @progbits
.globl RotMatrixX
RotMatrixX:
    addu $t7, $a0, $zero
    addu $v0, $a1, $zero
    bgez $t7, .L8003C5B8
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C590
     andi $t7, $t7, 0xFFF
.L8003C590:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t1, $zero, $t6
    j .L8003C5D8
     sra $t0, $t9, 16
.L8003C5B8:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t1, $t8, 16
    sra $t0, $t9, 16
.L8003C5D8:
    lh $t2, 0x6($a1)
    lh $t5, 0xC($a1)
    multu $t0, $t2
    lh $t3, 0x8($a1)
    lh $t6, 0xE($a1)
    mflo $t8
    lh $t4, 0xA($a1)
    lh $t7, 0x10($a1)
    multu $t1, $t5
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t0, $t3
    sh $t8, 0x6($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t1, $t6
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t0, $t4
    sh $t8, 0x8($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t1, $t7
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t2
    sh $t8, 0xA($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t5
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t3
    sh $t8, 0xC($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t6
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t4
    sh $t8, 0xE($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t7
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    sh $t8, 0x10($a1)
    jr $ra
     nop

# @library main 8003C714 RotMatrixY
.section .text.RotMatrixY, "ax", @progbits
.globl RotMatrixY
RotMatrixY:
    addu $t7, $a0, $zero
    addu $v0, $a1, $zero
    bgez $t7, .L8003C754
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C730
     andi $t7, $t7, 0xFFF
.L8003C730:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t1, $t6, 16
    j .L8003C778
     sra $t0, $t9, 16
.L8003C754:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t7, $t8, 16
    subu $t1, $zero, $t7
    sra $t0, $t9, 16
.L8003C778:
    lh $t2, 0x0($a1)
    lh $t5, 0xC($a1)
    multu $t0, $t2
    lh $t3, 0x2($a1)
    lh $t6, 0xE($a1)
    mflo $t8
    lh $t4, 0x4($a1)
    lh $t7, 0x10($a1)
    multu $t1, $t5
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t0, $t3
    sh $t8, 0x0($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t1, $t6
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t0, $t4
    sh $t8, 0x2($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t1, $t7
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t2
    sh $t8, 0x4($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t5
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t3
    sh $t8, 0xC($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t6
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t4
    sh $t8, 0xE($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t7
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    sh $t8, 0x10($a1)
    jr $ra
     nop

# @library main 8003C8B4 RotMatrixZ
.section .text.RotMatrixZ, "ax", @progbits
.globl RotMatrixZ
RotMatrixZ:
    addu $t7, $a0, $zero
    addu $v0, $a1, $zero
    bgez $t7, .L8003C8F8
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C8D0
     andi $t7, $t7, 0xFFF
.L8003C8D0:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t1, $zero, $t6
    j .L8003C918
     sra $t0, $t9, 16
.L8003C8F8:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t1, $t8, 16
    sra $t0, $t9, 16
.L8003C918:
    lh $t2, 0x0($a1)
    lh $t5, 0x6($a1)
    multu $t0, $t2
    lh $t3, 0x2($a1)
    lh $t6, 0x8($a1)
    mflo $t8
    lh $t4, 0x4($a1)
    lh $t7, 0xA($a1)
    multu $t1, $t5
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t0, $t3
    sh $t8, 0x0($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t1, $t6
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t0, $t4
    sh $t8, 0x2($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t1, $t7
    nop
    nop
    mflo $t9
    subu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t2
    sh $t8, 0x4($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t5
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t3
    sh $t8, 0x6($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t6
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    multu $t1, $t4
    sh $t8, 0x8($a1)
    nop
    mflo $t8
    nop
    nop
    multu $t0, $t7
    nop
    nop
    mflo $t9
    addu $t9, $t8, $t9
    sra $t8, $t9, 12
    sh $t8, 0xA($a1)
    jr $ra
     nop

# @library main 8003CA54 ratan2
.section .text.ratan2, "ax", @progbits
.globl ratan2
ratan2:
    addu $a2, $zero, $zero
    bgez $a1, .L8003CA68
     addu $a3, $zero, $zero
    ori $a2, $zero, 0x1
    subu $a1, $zero, $a1
.L8003CA68:
    bgez $a0, .L8003CA78
     nop
    ori $a3, $zero, 0x1
    subu $a0, $zero, $a0
.L8003CA78:
    bne $a1, $zero, .L8003CA90
     slt $v0, $a0, $a1
    bne $a0, $zero, .L8003CA90
     nop
    j .L8003CBCC
     addu $v0, $zero, $zero
.L8003CA90:
    beq $v0, $zero, .L8003CB24
     lui $v0, 0x7FE0
    and $v0, $a0, $v0
    beq $v0, $zero, .L8003CAD8
     sra $v0, $a1, 10
    div $zero, $a0, $v0
    bne $v0, $zero, .L8003CAB4
     nop
    break 7
.L8003CAB4:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L8003CACC
     lui $at, 0x8000
    bne $a0, $at, .L8003CACC
     nop
    break 6
.L8003CACC:
    mflo $a0
    j .L8003CB10
     sll $v0, $a0, 1
.L8003CAD8:
    sll $v0, $a0, 10
    div $zero, $v0, $a1
    bne $a1, $zero, .L8003CAEC
     nop
    break 7
.L8003CAEC:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8003CB04
     lui $at, 0x8000
    bne $v0, $at, .L8003CB04
     nop
    break 6
.L8003CB04:
    mflo $a0
    nop
    sll $v0, $a0, 1
.L8003CB10:
    lui $at, %hi(arctangents)
    addu $at, $at, $v0
    lh $v1, %lo(arctangents)($at)
    j .L8003CBB0
     nop
.L8003CB24:
    and $v0, $a1, $v0
    beq $v0, $zero, .L8003CB64
     sra $v0, $a0, 10
    div $zero, $a1, $v0
    bne $v0, $zero, .L8003CB40
     nop
    break 7
.L8003CB40:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L8003CB58
     lui $at, 0x8000
    bne $a1, $at, .L8003CB58
     nop
    break 6
.L8003CB58:
    mflo $a0
    j .L8003CB9C
     sll $v0, $a0, 1
.L8003CB64:
    sll $v0, $a1, 10
    div $zero, $v0, $a0
    bne $a0, $zero, .L8003CB78
     nop
    break 7
.L8003CB78:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L8003CB90
     lui $at, 0x8000
    bne $v0, $at, .L8003CB90
     nop
    break 6
.L8003CB90:
    mflo $a0
    nop
    sll $v0, $a0, 1
.L8003CB9C:
    lui $at, %hi(arctangents)
    addu $at, $at, $v0
    lh $v1, %lo(arctangents)($at)
    ori $v0, $zero, 0x400
    subu $v1, $v0, $v1
.L8003CBB0:
    beq $a2, $zero, .L8003CBBC
     ori $v0, $zero, 0x800
    subu $v1, $v0, $v1
.L8003CBBC:
    beq $a3, $zero, .L8003CBCC
     addu $v0, $v1, $zero
    subu $v1, $zero, $v1
    addu $v0, $v1, $zero
.L8003CBCC:
    jr $ra
     nop

# @library main 8003CBD4 _patch_gte
.section .text._patch_gte, "ax", @progbits
.globl _patch_gte
_patch_gte:
    lui $at, %hi(D_80062D4C)
    sw $ra, %lo(D_80062D4C)($at)
    jal EnterCriticalSection
     nop
    addiu $t2, $zero, 0xB0
    jalr $t2
     addiu $t1, $zero, 0x56
    lui $t2, %hi(D_8003CC3C)
    lui $t1, %hi(PadInit)
    lw $v0, 0x18($v0)
    addiu $t2, $t2, %lo(D_8003CC3C)
    addiu $t1, $t1, %lo(PadInit)
.L8003CC04:
    lw $v1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addiu $v0, $v0, 0x4
    bne $t2, $t1, .L8003CC04
     sw $v1, -0x4($v0)
    jal FlushCache
     nop
    jal ExitCriticalSection
     nop
    lui $ra, %hi(D_80062D4C)
    lw $ra, %lo(D_80062D4C)($ra)
    nop
    jr $ra
     nop

# @library main 8003CC44 func_8003CC44
.section .text.func_8003CC44, "ax", @progbits
.globl func_8003CC44
func_8003CC44:
    addiu $k0, $zero, 0x100
    lw $k0, 0x8($k0)
    nop
    lw $k0, 0x0($k0)
    nop
    addi $k0, $k0, 0x8
    sw $at, 0x4($k0)
    sw $v0, 0x8($k0)
    sw $v1, 0xC($k0)
    sw $ra, 0x7C($k0)
    mfc0 $v0, $13
    nop
    addiu $sp, $sp, -0x18
    addiu $v0, $zero, -0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(D_80082A4C)
    sw $a0, %lo(D_80082A4C)($at)
    lui $at, %hi(D_8006DF84)
    sw $v0, %lo(D_8006DF84)($at)
    jal ResetCallback
     nop
    lui $a0, 0x2000
    lui $a1, %hi(D_8006DF84)
    addiu $a1, $a1, %lo(D_8006DF84)
    jal PAD_init
     ori $a0, $a0, 0x1
    jal ChangeClearPAD
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CCC4 PadRead
.section .text.PadRead, "ax", @progbits
.globl PadRead
PadRead:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PAD_dr
     nop
    lui $v0, %hi(D_8006DF84)
    lw $v0, %lo(D_8006DF84)($v0)
    nop
    nor $v0, $zero, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CCF4 PadStop
.section .text.PadStop, "ax", @progbits
.globl PadStop
PadStop:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StopPAD
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CD14 VSync
.section .text.VSync, "ax", @progbits
.globl VSync
VSync:
    lui $v0, %hi(D_800502EC)
    lw $v0, %lo(D_800502EC)($v0)
    lui $v1, %hi(D_800502F0)
    lw $v1, %lo(D_800502F0)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($v0)
    lw $v0, 0x0($v1)
    lui $v1, %hi(D_800502F4)
    lw $v1, %lo(D_800502F4)($v1)
    nop
    subu $v0, $v0, $v1
    bgez $a0, .L8003CD64
     andi $s1, $v0, 0xFFFF
    lui $v0, %hi(D_800513B8)
    lw $v0, %lo(D_800513B8)($v0)
    j .L8003CE44
     nop
.L8003CD64:
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L8003CE44
     addu $v0, $s1, $zero
    blez $a0, .L8003CD90
     nop
    lui $v0, %hi(D_800502F8)
    lw $v0, %lo(D_800502F8)($v0)
    nop
    addiu $v0, $v0, -0x1
    j .L8003CD98
     addu $v0, $v0, $a0
.L8003CD90:
    lui $v0, %hi(D_800502F8)
    lw $v0, %lo(D_800502F8)($v0)
.L8003CD98:
    blez $a0, .L8003CDA4
     addu $a1, $zero, $zero
    addiu $a1, $a0, -0x1
.L8003CDA4:
    jal v_wait
     addu $a0, $v0, $zero
    lui $v0, %hi(D_800502EC)
    lw $v0, %lo(D_800502EC)($v0)
    nop
    lw $s0, 0x0($v0)
    lui $a0, %hi(D_800513B8)
    lw $a0, %lo(D_800513B8)($a0)
    ori $a1, $zero, 0x1
    jal v_wait
     addiu $a0, $a0, 0x1
    lui $v0, 0x8
    and $v0, $s0, $v0
    beq $v0, $zero, .L8003CE1C
     nop
    lui $v1, %hi(D_800502EC)
    lw $v1, %lo(D_800502EC)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    xor $v0, $s0, $v0
    bltz $v0, .L8003CE1C
     nop
    lui $a0, 0x8000
.L8003CE04:
    lw $v0, 0x0($v1)
    nop
    xor $v0, $s0, $v0
    and $v0, $v0, $a0
    beq $v0, $zero, .L8003CE04
     nop
.L8003CE1C:
    lui $v0, %hi(D_800513B8)
    lw $v0, %lo(D_800513B8)($v0)
    lui $v1, %hi(D_800502F0)
    lw $v1, %lo(D_800502F0)($v1)
    lui $at, %hi(D_800502F8)
    sw $v0, %lo(D_800502F8)($at)
    lw $v1, 0x0($v1)
    addu $v0, $s1, $zero
    lui $at, %hi(D_800502F4)
    sw $v1, %lo(D_800502F4)($at)
.L8003CE44:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003CE5C v_wait
.section .text.v_wait, "ax", @progbits
.globl v_wait
v_wait:
    addiu $sp, $sp, -0x20
    sll $a1, $a1, 15
    sw $a1, 0x10($sp)
    lui $v0, %hi(D_800513B8)
    lw $v0, %lo(D_800513B8)($v0)
    nop
    slt $v0, $v0, $a0
    beq $v0, $zero, .L8003CEE8
     sw $ra, 0x18($sp)
    addiu $v1, $zero, -0x1
.L8003CE84:
    lw $v0, 0x10($sp)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
    nop
    bne $v0, $v1, .L8003CED0
     nop
    lui $a0, %hi(D_800105A8)
    addiu $a0, $a0, %lo(D_800105A8)
    jal puts
     nop
    jal ChangeClearPAD
     addu $a0, $zero, $zero
    ori $a0, $zero, 0x3
    jal ChangeClearRCnt
     addu $a1, $zero, $zero
    j .L8003CEE8
     nop
.L8003CED0:
    lui $v0, %hi(D_800513B8)
    lw $v0, %lo(D_800513B8)($v0)
    nop
    slt $v0, $v0, $a0
    bne $v0, $zero, .L8003CE84
     nop
.L8003CEE8:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003CEF8 ResetCallback
.section .text.ResetCallback, "ax", @progbits
.globl ResetCallback
ResetCallback:
    lui $v0, %hi(D_80051384)
    lw $v0, %lo(D_80051384)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0xC($v0)
    nop
    jalr $v0
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CF28 InterruptCallback
.section .text.InterruptCallback, "ax", @progbits
.globl InterruptCallback
InterruptCallback:
    lui $v0, %hi(D_80051384)
    lw $v0, %lo(D_80051384)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x8($v0)
    nop
    jalr $v0
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CF58 DMACallback
.section .text.DMACallback, "ax", @progbits
.globl DMACallback
DMACallback:
    lui $v0, %hi(D_80051384)
    lw $v0, %lo(D_80051384)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x4($v0)
    nop
    jalr $v0
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CF88 VSyncCallback
.section .text.VSyncCallback, "ax", @progbits
.globl VSyncCallback
VSyncCallback:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_80051384)
    lw $v0, %lo(D_80051384)($v0)
    addu $a1, $a0, $zero
    sw $ra, 0x10($sp)
    lw $v0, 0x14($v0)
    nop
    jalr $v0
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CFBC VSyncCallbacks
.section .text.VSyncCallbacks, "ax", @progbits
.globl VSyncCallbacks
VSyncCallbacks:
    lui $v0, %hi(D_80051384)
    lw $v0, %lo(D_80051384)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x14($v0)
    nop
    jalr $v0
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CFEC StopCallback
.section .text.StopCallback, "ax", @progbits
.globl StopCallback
StopCallback:
    lui $v0, %hi(D_80051384)
    lw $v0, %lo(D_80051384)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x10($v0)
    nop
    jalr $v0
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D01C RestartCallback
.section .text.RestartCallback, "ax", @progbits
.globl RestartCallback
RestartCallback:
    lui $v0, %hi(D_80051384)
    lw $v0, %lo(D_80051384)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x18($v0)
    nop
    jalr $v0
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D04C CheckCallback
.section .text.CheckCallback, "ax", @progbits
.globl CheckCallback
CheckCallback:
    lui $v0, %hi(D_800502FE)
    lhu $v0, %lo(D_800502FE)($v0)
    jr $ra
     nop

# @library main 8003D05C GetIntrMask
.section .text.GetIntrMask, "ax", @progbits
.globl GetIntrMask
GetIntrMask:
    lui $v0, %hi(D_8005138C)
    lw $v0, %lo(D_8005138C)($v0)
    nop
    lhu $v0, 0x0($v0)
    jr $ra
     nop

# @library main 8003D074 SetIntrMask
.section .text.SetIntrMask, "ax", @progbits
.globl SetIntrMask
SetIntrMask:
    lui $v1, %hi(D_8005138C)
    lw $v1, %lo(D_8005138C)($v1)
    nop
    lhu $v0, 0x0($v1)
    sh $a0, 0x0($v1)
    jr $ra
     nop

# @library main 8003D090 startIntr
.section .text.startIntr, "ax", @progbits
.globl startIntr
startIntr:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800502FC)
    addiu $s0, $s0, %lo(D_800502FC)
    sw $ra, 0x14($sp)
    lhu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L8003D158
     addu $v0, $zero, $zero
    lui $v1, %hi(D_80051388)
    lw $v1, %lo(D_80051388)($v1)
    lui $v0, %hi(D_8005138C)
    lw $v0, %lo(D_8005138C)($v0)
    lui $a1, 0x3333
    sh $zero, 0x0($v0)
    lhu $v0, 0x0($v0)
    ori $a1, $a1, 0x3333
    sh $v0, 0x0($v1)
    lui $v0, %hi(D_80051390)
    lw $v0, %lo(D_80051390)($v0)
    addu $a0, $s0, $zero
    sw $a1, 0x0($v0)
    jal func_8003D5DC
     ori $a1, $zero, 0x41A
    jal setjmp
     addiu $a0, $s0, 0x38
    beq $v0, $zero, .L8003D108
     nop
    jal trapIntr
     nop
.L8003D108:
    lui $s0, %hi(D_80050338)
    addiu $s0, $s0, %lo(D_80050338)
    addiu $a0, $s0, -0x4
    addiu $v0, $s0, 0xFDC
    jal HookEntryInt
     sw $v0, 0x0($s0)
    ori $v0, $zero, 0x1
    jal startIntrVSync
     sh $v0, -0x3C($s0)
    lui $v1, %hi(D_80051384)
    lw $v1, %lo(D_80051384)($v1)
    jal startIntrDMA
     sw $v0, 0x14($v1)
    lui $a0, %hi(D_80051384)
    lw $a0, %lo(D_80051384)($a0)
    jal _96_remove
     sw $v0, 0x4($a0)
    jal ExitCriticalSection
     addiu $s0, $s0, -0x3C
    addu $v0, $s0, $zero
.L8003D158:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D16C trapIntr
.section .text.trapIntr, "ax", @progbits
.globl trapIntr
trapIntr:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_800502FC)
    addiu $s1, $s1, %lo(D_800502FC)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L8003D1C8
     nop
    lui $v0, %hi(D_80051388)
    lw $v0, %lo(D_80051388)($v0)
    nop
    lhu $a1, 0x0($v0)
    lui $a0, %hi(D_800105EC)
    addiu $a0, $a0, %lo(D_800105EC)
    jal printf
     nop
    jal ReturnFromException
     nop
.L8003D1C8:
    lui $a0, %hi(D_80051388)
    lw $a0, %lo(D_80051388)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800502FE)
    sh $v0, %lo(D_800502FE)($at)
    lui $v0, %hi(D_8005032C)
    lhu $v0, %lo(D_8005032C)($v0)
    lui $v1, %hi(D_8005138C)
    lw $v1, %lo(D_8005138C)($v1)
    lhu $a0, 0x0($a0)
    lhu $v1, 0x0($v1)
    and $v0, $v0, $a0
    and $s0, $v1, $v0
    beq $s0, $zero, .L8003D298
     nop
    ori $s3, $zero, 0x1
    addiu $s4, $s1, 0x4
.L8003D20C:
    beq $s0, $zero, .L8003D268
     addu $s1, $zero, $zero
    addu $s2, $s4, $zero
.L8003D218:
    slti $v0, $s1, 0xB
    beq $v0, $zero, .L8003D268
     andi $v0, $s0, 0x1
    beq $v0, $zero, .L8003D254
     sllv $v0, $s3, $s1
    lui $v1, %hi(D_80051388)
    lw $v1, %lo(D_80051388)($v1)
    nor $v0, $zero, $v0
    sh $v0, 0x0($v1)
    lw $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L8003D254
     nop
    jalr $v0
     nop
.L8003D254:
    addiu $s2, $s2, 0x4
    srl $s0, $s0, 1
    andi $v0, $s0, 0xFFFF
    bne $v0, $zero, .L8003D218
     addiu $s1, $s1, 0x1
.L8003D268:
    lui $a0, %hi(D_80051388)
    lw $a0, %lo(D_80051388)($a0)
    lui $v0, %hi(D_8005032C)
    lhu $v0, %lo(D_8005032C)($v0)
    lui $v1, %hi(D_8005138C)
    lw $v1, %lo(D_8005138C)($v1)
    lhu $a0, 0x0($a0)
    lhu $v1, 0x0($v1)
    and $v0, $v0, $a0
    and $s0, $v1, $v0
    bne $s0, $zero, .L8003D20C
     nop
.L8003D298:
    lui $a1, %hi(D_80051388)
    lw $a1, %lo(D_80051388)($a1)
    lui $a2, %hi(D_8005138C)
    lw $a2, %lo(D_8005138C)($a2)
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($a2)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L8003D318
     nop
    lui $v0, %hi(D_80051394)
    lw $v0, %lo(D_80051394)($v0)
    nop
    addiu $v1, $v0, 0x1
    slti $v0, $v0, 0x801
    lui $at, %hi(D_80051394)
    sw $v1, %lo(D_80051394)($at)
    bne $v0, $zero, .L8003D320
     nop
    lui $a0, %hi(D_80010608)
    addiu $a0, $a0, %lo(D_80010608)
    lhu $a1, 0x0($a1)
    lhu $a2, 0x0($a2)
    jal printf
     nop
    lui $v0, %hi(D_80051388)
    lw $v0, %lo(D_80051388)($v0)
    lui $at, %hi(D_80051394)
    sw $zero, %lo(D_80051394)($at)
    sh $zero, 0x0($v0)
    j .L8003D320
     nop
.L8003D318:
    lui $at, %hi(D_80051394)
    sw $zero, %lo(D_80051394)($at)
.L8003D320:
    lui $at, %hi(D_800502FE)
    sh $zero, %lo(D_800502FE)($at)
    jal ReturnFromException
     nop
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 8003D354 setIntr
.section .text.setIntr, "ax", @progbits
.globl setIntr
setIntr:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a1, %hi(D_80050300)
    addiu $a1, $a1, %lo(D_80050300)
    sll $v0, $s1, 2
    addu $a0, $v0, $a1
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s0, 0x10($sp)
    lw $s4, 0x0($a0)
    nop
    beq $s2, $s4, .L8003D484
     addu $v0, $s4, $zero
    lhu $v0, -0x4($a1)
    nop
    beq $v0, $zero, .L8003D484
     addu $v0, $s4, $zero
    lui $v0, %hi(D_8005138C)
    lw $v0, %lo(D_8005138C)($v0)
    nop
    lhu $v1, 0x0($v0)
    sh $zero, 0x0($v0)
    beq $s2, $zero, .L8003D3E4
     andi $s3, $v1, 0xFFFF
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $s1
    sw $s2, 0x0($a0)
    lhu $v0, 0x2C($a1)
    or $s3, $s3, $v1
    or $v0, $v0, $v1
    j .L8003D40C
     sh $v0, 0x2C($a1)
.L8003D3E4:
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $s1
    nor $v0, $zero, $v0
    sw $zero, 0x0($a0)
    lui $v1, %hi(D_8005032C)
    lhu $v1, %lo(D_8005032C)($v1)
    and $s3, $s3, $v0
    and $v1, $v1, $v0
    lui $at, %hi(D_8005032C)
    sh $v1, %lo(D_8005032C)($at)
.L8003D40C:
    bne $s1, $zero, .L8003D430
     ori $v0, $zero, 0x4
    sltiu $s0, $s2, 0x1
    jal ChangeClearPAD
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x3
    jal ChangeClearRCnt
     addu $a1, $s0, $zero
    ori $v0, $zero, 0x4
.L8003D430:
    bne $s1, $v0, .L8003D448
     ori $v0, $zero, 0x5
    addu $a0, $zero, $zero
    jal ChangeClearRCnt
     sltiu $a1, $s2, 0x1
    ori $v0, $zero, 0x5
.L8003D448:
    bne $s1, $v0, .L8003D460
     ori $v0, $zero, 0x6
    ori $a0, $zero, 0x1
    jal ChangeClearRCnt
     sltiu $a1, $s2, 0x1
    ori $v0, $zero, 0x6
.L8003D460:
    bne $s1, $v0, .L8003D470
     ori $a0, $zero, 0x2
    jal ChangeClearRCnt
     sltiu $a1, $s2, 0x1
.L8003D470:
    lui $v0, %hi(D_8005138C)
    lw $v0, %lo(D_8005138C)($v0)
    nop
    sh $s3, 0x0($v0)
    addu $v0, $s4, $zero
.L8003D484:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 8003D4A8 stopIntr
.section .text.stopIntr, "ax", @progbits
.globl stopIntr
stopIntr:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800502FC)
    addiu $s0, $s0, %lo(D_800502FC)
    sw $ra, 0x14($sp)
    lhu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L8003D540
     addu $v0, $zero, $zero
    jal EnterCriticalSection
     nop
    lui $v0, %hi(D_8005138C)
    lw $v0, %lo(D_8005138C)($v0)
    lui $a0, %hi(D_80051390)
    lw $a0, %lo(D_80051390)($a0)
    lhu $v1, 0x0($v0)
    lui $at, %hi(D_8005032E)
    sh $v1, %lo(D_8005032E)($at)
    lw $v1, 0x0($a0)
    lui $a0, %hi(D_80051388)
    lw $a0, %lo(D_80051388)($a0)
    lui $at, %hi(D_80050330)
    sw $v1, %lo(D_80050330)($at)
    sh $zero, 0x0($v0)
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x0($a0)
    lui $a0, %hi(D_80051390)
    lw $a0, %lo(D_80051390)($a0)
    lui $v1, 0x7777
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0x7777
    and $v0, $v0, $v1
    sw $v0, 0x0($a0)
    jal ResetEntryInt
     nop
    addu $v0, $s0, $zero
    sh $zero, 0x0($v0)
.L8003D540:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D554 restartIntr
.section .text.restartIntr, "ax", @progbits
.globl restartIntr
restartIntr:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800502FC)
    addiu $s0, $s0, %lo(D_800502FC)
    sw $ra, 0x14($sp)
    lhu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L8003D5C4
     nop
    jal HookEntryInt
     addiu $a0, $s0, 0x38
    lui $a0, %hi(D_8005138C)
    lw $a0, %lo(D_8005138C)($a0)
    lui $v1, %hi(D_8005032E)
    lhu $v1, %lo(D_8005032E)($v1)
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    sh $v1, 0x0($a0)
    lui $v1, %hi(D_80051390)
    lw $v1, %lo(D_80051390)($v1)
    lui $v0, %hi(D_80050330)
    lw $v0, %lo(D_80050330)($v0)
    nop
    sw $v0, 0x0($v1)
    jal ExitCriticalSection
     nop
    j .L8003D5C8
     addu $v0, $s0, $zero
.L8003D5C4:
    addu $v0, $zero, $zero
.L8003D5C8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D5DC func_8003D5DC
.section .text.func_8003D5DC, "ax", @progbits
.globl func_8003D5DC
func_8003D5DC:
    addiu $sp, $sp, -0x8
    beq $a1, $zero, .L8003D5FC
     addiu $v0, $a1, -0x1
    addiu $v1, $zero, -0x1
.L8003D5EC:
    sw $zero, 0x0($a0)
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L8003D5EC
     addiu $a0, $a0, 0x4
.L8003D5FC:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003D608 startIntrVSync
.section .text.startIntrVSync, "ax", @progbits
.globl startIntrVSync
startIntrVSync:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(D_80051398)
    addiu $a0, $a0, %lo(D_80051398)
    lui $v1, %hi(D_800513BC)
    lw $v1, %lo(D_800513BC)($v1)
    ori $v0, $zero, 0x107
    sw $ra, 0x10($sp)
    sw $v0, 0x0($v1)
    lui $at, %hi(D_800513B8)
    sw $zero, %lo(D_800513B8)($at)
    jal func_8003D704
     ori $a1, $zero, 0x8
    lui $a1, %hi(trapIntrVSync)
    addiu $a1, $a1, %lo(trapIntrVSync)
    jal InterruptCallback
     addu $a0, $zero, $zero
    lui $v0, %hi(setIntrVSync)
    addiu $v0, $v0, %lo(setIntrVSync)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D660 trapIntrVSync
.section .text.trapIntrVSync, "ax", @progbits
.globl trapIntrVSync
trapIntrVSync:
    lui $v0, %hi(D_800513B8)
    lw $v0, %lo(D_800513B8)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_80051398)
    addiu $s0, $s0, %lo(D_80051398)
    sw $ra, 0x18($sp)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_800513B8)
    sw $v0, %lo(D_800513B8)($at)
    lui $v0, %hi(D_800513B8)
    lw $v0, %lo(D_800513B8)($v0)
.L8003D698:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L8003D6B0
     addiu $s0, $s0, 0x4
    jalr $v0
     nop
.L8003D6B0:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L8003D698
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003D6D8 setIntrVSync
.section .text.setIntrVSync, "ax", @progbits
.globl setIntrVSync
setIntrVSync:
    lui $v0, %hi(D_80051398)
    addiu $v0, $v0, %lo(D_80051398)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    nop
    beq $a1, $v0, .L8003D6FC
     nop
    sw $a1, 0x0($a0)
.L8003D6FC:
    jr $ra
     nop

# @library main 8003D704 func_8003D704
.section .text.func_8003D704, "ax", @progbits
.globl func_8003D704
func_8003D704:
    addiu $sp, $sp, -0x8
    beq $a1, $zero, .L8003D724
     addiu $v0, $a1, -0x1
    addiu $v1, $zero, -0x1
.L8003D714:
    sw $zero, 0x0($a0)
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L8003D714
     addiu $a0, $a0, 0x4
.L8003D724:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003D730 startIntrDMA
.section .text.startIntrDMA, "ax", @progbits
.globl startIntrDMA
startIntrDMA:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(D_800513C4)
    addiu $a0, $a0, %lo(D_800513C4)
    sw $ra, 0x10($sp)
    jal func_8003D9AC
     ori $a1, $zero, 0x8
    ori $a0, $zero, 0x3
    lui $v0, %hi(D_800513C0)
    lw $v0, %lo(D_800513C0)($v0)
    lui $a1, %hi(trapIntrDMA)
    addiu $a1, $a1, %lo(trapIntrDMA)
    sw $zero, 0x0($v0)
    jal InterruptCallback
     nop
    lui $v0, %hi(setIntrDMA)
    addiu $v0, $v0, %lo(setIntrDMA)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D780 trapIntrDMA
.section .text.trapIntrDMA, "ax", @progbits
.globl trapIntrDMA
trapIntrDMA:
    lui $v0, %hi(D_800513C0)
    lw $v0, %lo(D_800513C0)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($v0)
    nop
    srl $v0, $v0, 24
    andi $s1, $v0, 0x7F
    beq $s1, $zero, .L8003D85C
     nop
    ori $s4, $zero, 0x1
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $s5, %hi(D_800513C4)
    addiu $s5, $s5, %lo(D_800513C4)
.L8003D7D4:
    beq $s1, $zero, .L8003D838
     addu $s0, $zero, $zero
    addu $s2, $s5, $zero
.L8003D7E0:
    slti $v0, $s0, 0x7
    beq $v0, $zero, .L8003D838
     andi $v0, $s1, 0x1
    beq $v0, $zero, .L8003D828
     addiu $v0, $s0, 0x18
    lui $a0, %hi(D_800513C0)
    lw $a0, %lo(D_800513C0)($a0)
    sllv $v0, $s4, $v0
    lw $v1, 0x0($a0)
    or $v0, $v0, $s3
    and $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L8003D828
     nop
    jalr $v0
     nop
.L8003D828:
    addiu $s2, $s2, 0x4
    srl $s1, $s1, 1
    bne $s1, $zero, .L8003D7E0
     addiu $s0, $s0, 0x1
.L8003D838:
    lui $v0, %hi(D_800513C0)
    lw $v0, %lo(D_800513C0)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    srl $v0, $v0, 24
    andi $s1, $v0, 0x7F
    bne $s1, $zero, .L8003D7D4
     nop
.L8003D85C:
    lui $a1, %hi(D_800513C0)
    lw $a1, %lo(D_800513C0)($a1)
    nop
    lw $v0, 0x0($a1)
    lui $v1, 0xFF00
    and $v0, $v0, $v1
    lui $v1, 0x8000
    beq $v0, $v1, .L8003D894
     nop
    lw $v0, 0x0($a1)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L8003D8DC
     nop
.L8003D894:
    lui $a0, %hi(D_80010624)
    addiu $a0, $a0, %lo(D_80010624)
    lw $a1, 0x0($a1)
    jal printf
     addu $s0, $zero, $zero
.L8003D8A8:
    lui $a0, %hi(D_80010640)
    addiu $a0, $a0, %lo(D_80010640)
    addu $a1, $s0, $zero
    lui $v0, %hi(D_800513E4)
    lw $v0, %lo(D_800513E4)($v0)
    sll $v1, $s0, 4
    addu $v1, $v1, $v0
    lw $a2, 0x0($v1)
    jal printf
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x7
    bne $v0, $zero, .L8003D8A8
     nop
.L8003D8DC:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 8003D904 setIntrDMA
.section .text.setIntrDMA, "ax", @progbits
.globl setIntrDMA
setIntrDMA:
    addu $a2, $a0, $zero
    lui $v1, %hi(D_800513C4)
    addiu $v1, $v1, %lo(D_800513C4)
    sll $v0, $a2, 2
    addu $v1, $v0, $v1
    lw $a3, 0x0($v1)
    addu $a0, $a1, $zero
    beq $a0, $a3, .L8003D9A4
     nop
    beq $a0, $zero, .L8003D96C
     lui $v0, 0xFF
    lui $a1, %hi(D_800513C0)
    lw $a1, %lo(D_800513C0)($a1)
    ori $v0, $v0, 0xFFFF
    sw $a0, 0x0($v1)
    lw $a0, 0x0($a1)
    addiu $v1, $a2, 0x10
    and $a0, $a0, $v0
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    lui $v1, 0x80
    or $v0, $v0, $v1
    or $a0, $a0, $v0
    sw $a0, 0x0($a1)
    j .L8003D9A4
     nop
.L8003D96C:
    lui $a1, %hi(D_800513C0)
    lw $a1, %lo(D_800513C0)($a1)
    ori $v0, $v0, 0xFFFF
    sw $zero, 0x0($v1)
    lw $v1, 0x0($a1)
    addiu $a0, $a2, 0x10
    and $v1, $v1, $v0
    lui $v0, 0x80
    or $v1, $v1, $v0
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $a0
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    sw $v1, 0x0($a1)
.L8003D9A4:
    jr $ra
     addu $v0, $a3, $zero

# @library main 8003D9AC func_8003D9AC
.section .text.func_8003D9AC, "ax", @progbits
.globl func_8003D9AC
func_8003D9AC:
    addiu $sp, $sp, -0x8
    beq $a1, $zero, .L8003D9CC
     addiu $v0, $a1, -0x1
    addiu $v1, $zero, -0x1
.L8003D9BC:
    sw $zero, 0x0($a0)
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L8003D9BC
     addiu $a0, $a0, 0x4
.L8003D9CC:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003D9D8 StSetRing
.section .text.StSetRing, "ax", @progbits
.globl StSetRing
StSetRing:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8009BD24)
    sw $a0, %lo(D_8009BD24)($at)
    lui $at, %hi(D_8009F4E0)
    sw $a1, %lo(D_8009F4E0)($at)
    jal StClearRing
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DA08 CdInit
.section .text.CdInit, "ax", @progbits
.globl CdInit
CdInit:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x4
    sw $ra, 0x14($sp)
.L8003DA18:
    jal CdReset
     ori $a0, $zero, 0x1
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L8003DA64
     addiu $s0, $s0, -0x1
    lui $a0, %hi(def_cbsync)
    addiu $a0, $a0, %lo(def_cbsync)
    jal CdSyncCallback
     nop
    lui $a0, %hi(def_cbready)
    addiu $a0, $a0, %lo(def_cbready)
    jal CdReadyCallback
     nop
    lui $a0, %hi(def_cbread)
    addiu $a0, $a0, %lo(def_cbread)
    jal CdReadCallback
     nop
    j .L8003DA84
     ori $v0, $zero, 0x1
.L8003DA64:
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L8003DA18
     nop
    lui $a0, %hi(D_80010650)
    addiu $a0, $a0, %lo(D_80010650)
    jal printf
     nop
    addu $v0, $zero, $zero
.L8003DA84:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DA98 def_cbsync
.section .text.def_cbsync, "ax", @progbits
.globl def_cbsync
def_cbsync:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, 0xF000
    ori $a0, $a0, 0x3
    jal DeliverEvent
     ori $a1, $zero, 0x20
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DAC0 def_cbready
.section .text.def_cbready, "ax", @progbits
.globl def_cbready
def_cbready:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, 0xF000
    ori $a0, $a0, 0x3
    jal DeliverEvent
     ori $a1, $zero, 0x40
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DAE8 def_cbread
.section .text.def_cbread, "ax", @progbits
.globl def_cbread
def_cbread:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $a0, 0xF000
    ori $a0, $a0, 0x3
    jal DeliverEvent
     ori $a1, $zero, 0x40
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DB10 CdStatus
.section .text.CdStatus, "ax", @progbits
.globl CdStatus
CdStatus:
    lui $v0, %hi(D_80051488)
    lbu $v0, %lo(D_80051488)($v0)
    jr $ra
     nop

# @library main 8003DB20 CdMode
.section .text.CdMode, "ax", @progbits
.globl CdMode
CdMode:
    lui $v0, %hi(D_80051498)
    lbu $v0, %lo(D_80051498)($v0)
    jr $ra
     nop

# @library main 8003DB30 CdLastCom
.section .text.CdLastCom, "ax", @progbits
.globl CdLastCom
CdLastCom:
    lui $v0, %hi(D_80051499)
    lbu $v0, %lo(D_80051499)($v0)
    jr $ra
     nop

# @library main 8003DB40 CdLastPos
.section .text.CdLastPos, "ax", @progbits
.globl CdLastPos
CdLastPos:
    lui $v0, %hi(D_80051494)
    addiu $v0, $v0, %lo(D_80051494)
    jr $ra
     nop

# @library main 8003DB50 CdReset
.section .text.CdReset, "ax", @progbits
.globl CdReset
CdReset:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $v0, $zero, 0x2
    bne $s0, $v0, .L8003DB78
     sw $ra, 0x14($sp)
    jal CD_initintr
     nop
    j .L8003DBA8
     ori $v0, $zero, 0x1
.L8003DB78:
    jal CD_init
     nop
    bne $v0, $zero, .L8003DBA8
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L8003DBA8
     nop
    jal CD_initvol
     nop
    bne $v0, $zero, .L8003DBA8
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
.L8003DBA8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DBBC CdFlush
.section .text.CdFlush, "ax", @progbits
.globl CdFlush
CdFlush:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CD_flush
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DBDC CdSetDebug
.section .text.CdSetDebug, "ax", @progbits
.globl CdSetDebug
CdSetDebug:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    lui $at, %hi(D_80051484)
    sw $a0, %lo(D_80051484)($at)
    jr $ra
     nop

# @library main 8003DBF4 CdComstr
.section .text.CdComstr, "ax", @progbits
.globl CdComstr
CdComstr:
    andi $a0, $a0, 0xFF
    sltiu $v0, $a0, 0x1C
    beq $v0, $zero, .L8003DC1C
     sll $v0, $a0, 2
    lui $at, %hi(D_8005149C)
    addiu $at, $at, %lo(D_8005149C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    j .L8003DC24
     nop
.L8003DC1C:
    lui $v0, %hi(D_80010668)
    addiu $v0, $v0, %lo(D_80010668)
.L8003DC24:
    jr $ra
     nop

# @library main 8003DC2C CdIntstr
.section .text.CdIntstr, "ax", @progbits
.globl CdIntstr
CdIntstr:
    andi $a0, $a0, 0xFF
    sltiu $v0, $a0, 0x7
    beq $v0, $zero, .L8003DC54
     sll $v0, $a0, 2
    lui $at, %hi(D_8005151C)
    addiu $at, $at, %lo(D_8005151C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    j .L8003DC5C
     nop
.L8003DC54:
    lui $v0, %hi(D_80010668)
    addiu $v0, $v0, %lo(D_80010668)
.L8003DC5C:
    jr $ra
     nop

# @library main 8003DC64 CdSync
.section .text.CdSync, "ax", @progbits
.globl CdSync
CdSync:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CD_sync
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DC84 CdReady
.section .text.CdReady, "ax", @progbits
.globl CdReady
CdReady:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CD_ready
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DCA4 CdSyncCallback
.section .text.CdSyncCallback, "ax", @progbits
.globl CdSyncCallback
CdSyncCallback:
    lui $v0, %hi(D_80051478)
    lw $v0, %lo(D_80051478)($v0)
    lui $at, %hi(D_80051478)
    sw $a0, %lo(D_80051478)($at)
    jr $ra
     nop

# @library main 8003DCBC CdReadyCallback
.section .text.CdReadyCallback, "ax", @progbits
.globl CdReadyCallback
CdReadyCallback:
    lui $v0, %hi(D_8005147C)
    lw $v0, %lo(D_8005147C)($v0)
    lui $at, %hi(D_8005147C)
    sw $a0, %lo(D_8005147C)($at)
    jr $ra
     nop

# @library main 8003DCD4 CdControl
.section .text.CdControl, "ax", @progbits
.globl CdControl
CdControl:
    addiu $sp, $sp, -0x38
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x3
    sw $s3, 0x1C($sp)
    andi $s3, $s4, 0xFF
    lui $v1, %hi(D_800513F8)
    addiu $v1, $v1, %lo(D_800513F8)
    sw $s5, 0x24($sp)
    lui $s5, %hi(D_80051478)
    lw $s5, %lo(D_80051478)($s5)
    sll $v0, $s3, 2
    sw $s6, 0x28($sp)
    addu $s6, $v0, $v1
    sw $s7, 0x2C($sp)
    addu $s7, $zero, $zero
    sw $ra, 0x30($sp)
.L8003DD2C:
    lui $at, %hi(D_80051478)
    sw $zero, %lo(D_80051478)($at)
    ori $v0, $zero, 0x1
    beq $s3, $v0, .L8003DD68
     nop
    lui $v0, %hi(D_80051488)
    lbu $v0, %lo(D_80051488)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003DD68
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
.L8003DD68:
    beq $s1, $zero, .L8003DD98
     nop
    lw $v0, 0x0($s6)
    nop
    beq $v0, $zero, .L8003DD98
     ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003DDBC
     nop
.L8003DD98:
    lui $at, %hi(D_80051478)
    sw $s5, %lo(D_80051478)($at)
    andi $a0, $s4, 0xFF
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    beq $v0, $zero, .L8003DDDC
     addiu $v0, $s7, 0x1
.L8003DDBC:
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L8003DD2C
     nop
    lui $at, %hi(D_80051478)
    sw $s5, %lo(D_80051478)($at)
    addiu $s7, $zero, -0x1
    addiu $v0, $s7, 0x1
.L8003DDDC:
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

# @library main 8003DE0C CdControlF
.section .text.CdControlF, "ax", @progbits
.globl CdControlF
CdControlF:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x3
    sw $s2, 0x18($sp)
    andi $s2, $s3, 0xFF
    lui $v1, %hi(D_800513F8)
    addiu $v1, $v1, %lo(D_800513F8)
    sw $s4, 0x20($sp)
    lui $s4, %hi(D_80051478)
    lw $s4, %lo(D_80051478)($s4)
    sll $v0, $s2, 2
    sw $s5, 0x24($sp)
    addu $s5, $v0, $v1
    sw $s6, 0x28($sp)
    addu $s6, $zero, $zero
    sw $ra, 0x2C($sp)
.L8003DE5C:
    lui $at, %hi(D_80051478)
    sw $zero, %lo(D_80051478)($at)
    ori $v0, $zero, 0x1
    beq $s2, $v0, .L8003DE98
     nop
    lui $v0, %hi(D_80051488)
    lbu $v0, %lo(D_80051488)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003DE98
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
.L8003DE98:
    beq $s1, $zero, .L8003DEC8
     nop
    lw $v0, 0x0($s5)
    nop
    beq $v0, $zero, .L8003DEC8
     ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003DEEC
     nop
.L8003DEC8:
    lui $at, %hi(D_80051478)
    sw $s4, %lo(D_80051478)($at)
    andi $a0, $s3, 0xFF
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     ori $a3, $zero, 0x1
    beq $v0, $zero, .L8003DF0C
     addiu $v0, $s6, 0x1
.L8003DEEC:
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L8003DE5C
     nop
    lui $at, %hi(D_80051478)
    sw $s4, %lo(D_80051478)($at)
    addiu $s6, $zero, -0x1
    addiu $v0, $s6, 0x1
.L8003DF0C:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 8003DF38 CdControlB
.section .text.CdControlB, "ax", @progbits
.globl CdControlB
CdControlB:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x3
    sw $s3, 0x1C($sp)
    andi $s3, $s4, 0xFF
    lui $v1, %hi(D_800513F8)
    addiu $v1, $v1, %lo(D_800513F8)
    sw $s5, 0x24($sp)
    lui $s5, %hi(D_80051478)
    lw $s5, %lo(D_80051478)($s5)
    sll $v0, $s3, 2
    sw $s6, 0x28($sp)
    addu $s6, $v0, $v1
    sw $ra, 0x2C($sp)
.L8003DF88:
    lui $at, %hi(D_80051478)
    sw $zero, %lo(D_80051478)($at)
    ori $v0, $zero, 0x1
    beq $s3, $v0, .L8003DFC4
     nop
    lui $v0, %hi(D_80051488)
    lbu $v0, %lo(D_80051488)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003DFC4
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
.L8003DFC4:
    beq $s1, $zero, .L8003DFF4
     nop
    lw $v0, 0x0($s6)
    nop
    beq $v0, $zero, .L8003DFF4
     ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003E018
     nop
.L8003DFF4:
    lui $at, %hi(D_80051478)
    sw $s5, %lo(D_80051478)($at)
    andi $a0, $s4, 0xFF
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    beq $v0, $zero, .L8003E030
     addu $v0, $zero, $zero
.L8003E018:
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L8003DF88
     nop
    lui $at, %hi(D_80051478)
    sw $s5, %lo(D_80051478)($at)
.L8003E030:
    bne $v0, $zero, .L8003E04C
     addu $a0, $zero, $zero
    jal CD_sync
     addu $a1, $s2, $zero
    xori $v0, $v0, 0x2
    j .L8003E050
     sltiu $v0, $v0, 0x1
.L8003E04C:
    addu $v0, $zero, $zero
.L8003E050:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 8003E07C CdMix
.section .text.CdMix, "ax", @progbits
.globl CdMix
CdMix:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CD_vol
     nop
    ori $v0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003E0A0 CdGetSector
.section .text.CdGetSector, "ax", @progbits
.globl CdGetSector
CdGetSector:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CD_getsector
     nop
    sltiu $v0, $v0, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003E0C4 CdDataCallback
.section .text.CdDataCallback, "ax", @progbits
.globl CdDataCallback
CdDataCallback:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    jal DMACallback
     ori $a0, $zero, 0x3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003E0E8 CdDataSync
.section .text.CdDataSync, "ax", @progbits
.globl CdDataSync
CdDataSync:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CD_datasync
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003E108 CdIntToPos
.section .text.CdIntToPos, "ax", @progbits
.globl CdIntToPos
CdIntToPos:
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    addiu $a0, $a0, 0x96
    mult $a0, $v1
    addu $v0, $a1, $zero
    lui $a3, 0x6666
    ori $a3, $a3, 0x6667
    sra $v1, $a0, 31
    mfhi $a2
    sra $a2, $a2, 3
    subu $a2, $a2, $v1
    sll $a1, $a2, 2
    addu $a1, $a1, $a2
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    subu $a0, $a0, $v1
    mult $a0, $a3
    mfhi $t0
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $a2, $v1
    sra $v1, $a2, 31
    mfhi $t1
    addu $t1, $t1, $a2
    sra $t1, $t1, 5
    subu $t1, $t1, $v1
    sll $v1, $t1, 4
    subu $v1, $v1, $t1
    sll $v1, $v1, 2
    subu $a2, $a2, $v1
    mult $a2, $a3
    sra $t0, $t0, 2
    sra $v1, $a0, 31
    subu $t0, $t0, $v1
    sll $v1, $t0, 2
    addu $v1, $v1, $t0
    sll $v1, $v1, 1
    mfhi $a1
    subu $a0, $a0, $v1
    sra $v1, $a2, 31
    mult $t1, $a3
    sll $a3, $t0, 4
    addu $a3, $a3, $a0
    sra $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $a0, $a1, 4
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $a2, $a2, $v1
    addu $a0, $a0, $a2
    sb $a0, 0x1($v0)
    sra $a0, $t1, 31
    sb $a3, 0x2($v0)
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $a1, $v1, 4
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $t1, $t1, $a0
    addu $a1, $a1, $t1
    jr $ra
     sb $a1, 0x0($v0)

# @library main 8003E20C CdPosToInt
.section .text.CdPosToInt, "ax", @progbits
.globl CdPosToInt
CdPosToInt:
    lbu $v1, 0x0($a0)
    lbu $a2, 0x1($a0)
    srl $a1, $v1, 4
    sll $v0, $a1, 2
    addu $v0, $v0, $a1
    sll $v0, $v0, 1
    andi $v1, $v1, 0xF
    addu $v0, $v0, $v1
    sll $a1, $v0, 4
    subu $a1, $a1, $v0
    sll $a1, $a1, 2
    srl $v1, $a2, 4
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    andi $a2, $a2, 0xF
    addu $v0, $v0, $a2
    addu $a1, $a1, $v0
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v0, $v1, 4
    lbu $a1, 0x2($a0)
    subu $v0, $v0, $v1
    srl $a0, $a1, 4
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    andi $a1, $a1, 0xF
    addu $v1, $v1, $a1
    addu $v0, $v0, $v1
    jr $ra
     addiu $v0, $v0, -0x96

# @library main 8003E28C getintr
.section .text.getintr, "ax", @progbits
.globl getintr
getintr:
    addiu $sp, $sp, -0x30
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x1
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sb $v0, 0x0($v1)
    lui $a0, %hi(D_80051748)
    lw $a0, %lo(D_80051748)($a0)
    nop
    lbu $v0, 0x0($a0)
    nop
    andi $v0, $v0, 0x7
    sb $v0, 0x10($sp)
    lbu $v0, 0x10($sp)
    nop
    bne $v0, $zero, .L8003E2F0
     addu $s1, $zero, $zero
    j .L8003E7FC
     addu $v0, $zero, $zero
.L8003E2E0:
    lbu $v0, 0x0($a0)
    nop
    andi $v0, $v0, 0x7
    sb $v0, 0x10($sp)
.L8003E2F0:
    lbu $v0, 0x0($a0)
    lbu $v1, 0x10($sp)
    andi $v0, $v0, 0x7
    bne $v1, $v0, .L8003E2E0
     addu $s0, $zero, $zero
    addiu $v1, $sp, 0x18
.L8003E308:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L8003E350
     slti $v0, $s0, 0x8
    lui $v0, %hi(D_80051740)
    lw $v0, %lo(D_80051740)($v0)
    nop
    lbu $v0, 0x0($v0)
    addiu $s0, $s0, 0x1
    sb $v0, 0x0($v1)
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L8003E308
     addiu $v1, $v1, 0x1
    slti $v0, $s0, 0x8
.L8003E350:
    beq $v0, $zero, .L8003E374
     addiu $v0, $sp, 0x18
    addu $v1, $s0, $v0
    addiu $a0, $sp, 0x20
.L8003E360:
    sb $zero, 0x0($v1)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a0
    bne $v0, $zero, .L8003E360
     nop
.L8003E374:
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    ori $v1, $zero, 0x7
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_80051744)
    lw $v0, %lo(D_80051744)($v0)
    nop
    sb $v1, 0x0($v0)
    lbu $v0, 0x10($sp)
    ori $v1, $zero, 0x3
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L8003E3E4
     nop
    lui $v0, %hi(D_80051499)
    lbu $v0, %lo(D_80051499)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_8005163C)
    addiu $at, $at, %lo(D_8005163C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8003E448
     nop
.L8003E3E4:
    lui $v0, %hi(D_80051488)
    lw $v0, %lo(D_80051488)($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L8003E428
     nop
    lbu $v0, 0x18($sp)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003E428
     nop
    lui $v0, %hi(D_80051490)
    lw $v0, %lo(D_80051490)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80051490)
    sw $v0, %lo(D_80051490)($at)
.L8003E428:
    lbu $v0, 0x18($sp)
    lbu $v1, 0x19($sp)
    andi $v0, $v0, 0xFF
    andi $s1, $v0, 0x1D
    lui $at, %hi(D_80051488)
    sw $v0, %lo(D_80051488)($at)
    lui $at, %hi(D_8005148C)
    sw $v1, %lo(D_8005148C)($at)
.L8003E448:
    lbu $v0, 0x10($sp)
    ori $v1, $zero, 0x5
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L8003E4BC
     nop
    lui $a0, %hi(D_800107D8)
    addiu $a0, $a0, %lo(D_800107D8)
    jal puts
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003E4BC
     nop
    lui $v0, %hi(D_80051499)
    lbu $v0, %lo(D_80051499)($v0)
    lui $a2, %hi(D_80051488)
    lw $a2, %lo(D_80051488)($a2)
    lui $a3, %hi(D_8005148C)
    lw $a3, %lo(D_8005148C)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(D_8005149C)
    addiu $at, $at, %lo(D_8005149C)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $a0, %hi(D_800107E4)
    addiu $a0, $a0, %lo(D_800107E4)
    jal printf
     nop
.L8003E4BC:
    lbu $v0, 0x10($sp)
    nop
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L8003E7D4
     sll $v0, $v1, 2
    lui $at, %hi(D_80010820)
    addiu $at, $at, %lo(D_80010820)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8003E4F0:
    beq $s1, $zero, .L8003E53C
     ori $v0, $zero, 0x5
    lui $v1, %hi(D_80051754)
    addiu $v1, $v1, %lo(D_80051754)
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_8006DF88)
    addiu $v1, $v1, %lo(D_8006DF88)
    beq $v1, $zero, .L8003E638
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E51C:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E51C
     addiu $v1, $v1, 0x1
    j .L8003E7FC
     ori $v0, $zero, 0x2
.L8003E53C:
    lui $v0, %hi(D_80051499)
    lbu $v0, %lo(D_80051499)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_8005153C)
    addiu $at, $at, %lo(D_8005153C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8003E5AC
     ori $v0, $zero, 0x3
    lui $v1, %hi(D_80051754)
    addiu $v1, $v1, %lo(D_80051754)
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_8006DF88)
    addiu $v1, $v1, %lo(D_8006DF88)
    beq $v1, $zero, .L8003E5A4
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E58C:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E58C
     addiu $v1, $v1, 0x1
.L8003E5A4:
    j .L8003E7FC
     ori $v0, $zero, 0x1
.L8003E5AC:
    lui $v1, %hi(D_80051754)
    addiu $v1, $v1, %lo(D_80051754)
    ori $v0, $zero, 0x2
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_8006DF88)
    addiu $v1, $v1, %lo(D_8006DF88)
    beq $v1, $zero, .L8003E638
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E5D4:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E5D4
     addiu $v1, $v1, 0x1
    j .L8003E7FC
     ori $v0, $zero, 0x2
.L8003E5F4:
    beq $s1, $zero, .L8003E600
     ori $v0, $zero, 0x2
    ori $v0, $zero, 0x5
.L8003E600:
    lui $at, %hi(D_80051754)
    sb $v0, %lo(D_80051754)($at)
    lui $v1, %hi(D_8006DF88)
    addiu $v1, $v1, %lo(D_8006DF88)
    beq $v1, $zero, .L8003E638
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E620:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E620
     addiu $v1, $v1, 0x1
.L8003E638:
    j .L8003E7FC
     ori $v0, $zero, 0x2
.L8003E640:
    beq $s1, $zero, .L8003E664
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L8003E658
     nop
    addu $s1, $zero, $zero
.L8003E658:
    beq $s1, $zero, .L8003E664
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x5
.L8003E664:
    lui $at, %hi(D_80051755)
    sb $v0, %lo(D_80051755)($at)
    lui $v1, %hi(D_8006DF90)
    addiu $v1, $v1, %lo(D_8006DF90)
    beq $v1, $zero, .L8003E69C
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E684:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E684
     addiu $v1, $v1, 0x1
.L8003E69C:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_80051748)
    lw $v1, %lo(D_80051748)($v1)
    ori $v0, $zero, 0x4
    sb $zero, 0x0($v1)
    j .L8003E7FC
     nop
.L8003E6C4:
    lui $a0, %hi(D_8006DF98)
    addiu $a0, $a0, %lo(D_8006DF98)
    addiu $a1, $sp, 0x18
    ori $v0, $zero, 0x4
    lui $at, %hi(D_80051756)
    sb $v0, %lo(D_80051756)($at)
    lui $v1, %hi(D_80051756)
    lbu $v1, %lo(D_80051756)($v1)
    lui $v0, %hi(D_80051755)
    addiu $v0, $v0, %lo(D_80051755)
    sb $v1, 0x0($v0)
    beq $a0, $zero, .L8003E714
     ori $v1, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E6FC:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a0)
    bne $v1, $a2, .L8003E6FC
     addiu $a0, $a0, 0x1
.L8003E714:
    lui $v1, %hi(D_8006DF90)
    addiu $v1, $v1, %lo(D_8006DF90)
    beq $v1, $zero, .L8003E744
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E72C:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E72C
     addiu $v1, $v1, 0x1
.L8003E744:
    j .L8003E7FC
     ori $v0, $zero, 0x4
.L8003E74C:
    lui $a0, %hi(D_8006DF88)
    addiu $a0, $a0, %lo(D_8006DF88)
    addiu $a1, $sp, 0x18
    ori $v0, $zero, 0x5
    lui $at, %hi(D_80051755)
    sb $v0, %lo(D_80051755)($at)
    lui $v1, %hi(D_80051755)
    lbu $v1, %lo(D_80051755)($v1)
    lui $v0, %hi(D_80051754)
    addiu $v0, $v0, %lo(D_80051754)
    sb $v1, 0x0($v0)
    beq $a0, $zero, .L8003E79C
     ori $v1, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E784:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a0)
    bne $v1, $a2, .L8003E784
     addiu $a0, $a0, 0x1
.L8003E79C:
    lui $v1, %hi(D_8006DF90)
    addiu $v1, $v1, %lo(D_8006DF90)
    beq $v1, $zero, .L8003E7CC
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E7B4:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E7B4
     addiu $v1, $v1, 0x1
.L8003E7CC:
    j .L8003E7FC
     ori $v0, $zero, 0x6
.L8003E7D4:
    lui $a0, %hi(D_80010800)
    addiu $a0, $a0, %lo(D_80010800)
    jal puts
     nop
    lbu $a1, 0x10($sp)
    lui $a0, %hi(D_80010814)
    addiu $a0, $a0, %lo(D_80010814)
    jal printf
     nop
    addiu $v0, $zero, -0x1
.L8003E7FC:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table main 80010820 D_80010820
.section .rodata.D_80010820, "a", @progbits
.globl D_80010820
D_80010820:
    .word .L8003E640
    .word .L8003E5F4
    .word .L8003E4F0
    .word .L8003E6C4
    .word .L8003E74C

# @library main 8003E814 CD_sync
.section .text.CD_sync, "ax", @progbits
.globl CD_sync
CD_sync:
    addiu $sp, $sp, -0x38
    sw $s5, 0x2C($sp)
    addu $s5, $a0, $zero
    sw $s6, 0x30($sp)
    addu $s6, $a1, $zero
    addiu $a0, $zero, -0x1
    sw $ra, 0x34($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal VSync
     sw $s0, 0x18($sp)
    lui $s3, %hi(D_8005151C)
    addiu $s3, $s3, %lo(D_8005151C)
    lui $s2, %hi(D_80051754)
    addiu $s2, $s2, %lo(D_80051754)
    addiu $s4, $s2, 0x1
    addiu $v0, $v0, 0x3C0
    lui $at, %hi(D_8006DFA0)
    sw $v0, %lo(D_8006DFA0)($at)
    lui $v0, %hi(D_80010834)
    addiu $v0, $v0, %lo(D_80010834)
    lui $at, %hi(D_8006DFA4)
    sw $zero, %lo(D_8006DFA4)($at)
    lui $at, %hi(D_8006DFA8)
    sw $v0, %lo(D_8006DFA8)($at)
.L8003E880:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8006DFA0)
    lw $v1, %lo(D_8006DFA0)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8003E8C8
     nop
    lui $v1, %hi(D_8006DFA4)
    lw $v1, %lo(D_8006DFA4)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_8006DFA4)
    sw $v0, %lo(D_8006DFA4)($at)
    lui $v0, 0x3C
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003E940
     nop
.L8003E8C8:
    lui $a0, %hi(D_800107AC)
    addiu $a0, $a0, %lo(D_800107AC)
    jal puts
     nop
    lbu $a0, 0x0($s2)
    lbu $v0, 0x1($s2)
    lui $a1, %hi(D_8006DFA8)
    lw $a1, %lo(D_8006DFA8)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    sll $a0, $a0, 2
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_80051499)
    lbu $v0, %lo(D_80051499)($v0)
    addu $a0, $a0, $s3
    sll $v0, $v0, 2
    sw $v1, 0x10($sp)
    lui $at, %hi(D_8005149C)
    addiu $at, $at, %lo(D_8005149C)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lw $a3, 0x0($a0)
    lui $a0, %hi(D_800107BC)
    addiu $a0, $a0, %lo(D_800107BC)
    jal printf
     nop
    jal CD_flush
     nop
    j .L8003E944
     addiu $v0, $zero, -0x1
.L8003E940:
    addu $v0, $zero, $zero
.L8003E944:
    bne $v0, $zero, .L8003EA6C
     addiu $v0, $zero, -0x1
    jal CheckCallback
     nop
    beq $v0, $zero, .L8003EA04
     nop
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $s1, $v0, 0x3
.L8003E974:
    jal getintr
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L8003E9F4
     andi $v0, $s0, 0x4
    beq $v0, $zero, .L8003E9BC
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_8005147C)
    lw $v0, %lo(D_8005147C)($v0)
    nop
    beq $v0, $zero, .L8003E9B8
     nop
    lbu $a0, 0x0($s4)
    lui $a1, %hi(D_8006DF90)
    addiu $a1, $a1, %lo(D_8006DF90)
    jalr $v0
     nop
.L8003E9B8:
    andi $v0, $s0, 0x2
.L8003E9BC:
    beq $v0, $zero, .L8003E974
     nop
    lui $v0, %hi(D_80051478)
    lw $v0, %lo(D_80051478)($v0)
    nop
    beq $v0, $zero, .L8003E974
     nop
    lbu $a0, 0x0($s2)
    lui $a1, %hi(D_8006DF88)
    addiu $a1, $a1, %lo(D_8006DF88)
    jalr $v0
     nop
    j .L8003E974
     nop
.L8003E9F4:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    sb $s1, 0x0($v0)
.L8003EA04:
    lbu $v0, 0x0($s2)
    nop
    andi $a2, $v0, 0xFF
    ori $v0, $zero, 0x2
    beq $a2, $v0, .L8003EA24
     ori $v0, $zero, 0x5
    bne $a2, $v0, .L8003EA64
     nop
.L8003EA24:
    ori $v0, $zero, 0x2
    sb $v0, 0x0($s2)
    addu $a1, $s6, $zero
    lui $a0, %hi(D_8006DF88)
    addiu $a0, $a0, %lo(D_8006DF88)
    beq $a1, $zero, .L8003EA5C
     ori $v1, $zero, 0x7
    addiu $a3, $zero, -0x1
.L8003EA44:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a1)
    bne $v1, $a3, .L8003EA44
     addiu $a1, $a1, 0x1
.L8003EA5C:
    j .L8003EA6C
     addu $v0, $a2, $zero
.L8003EA64:
    beq $s5, $zero, .L8003E880
     addu $v0, $zero, $zero
.L8003EA6C:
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

# @library main 8003EA98 CD_ready
.section .text.CD_ready, "ax", @progbits
.globl CD_ready
CD_ready:
    addiu $sp, $sp, -0x40
    sw $s7, 0x34($sp)
    addu $s7, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a1, $zero
    addiu $a0, $zero, -0x1
    sw $ra, 0x38($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal VSync
     sw $s0, 0x18($sp)
    lui $s5, %hi(D_8005151C)
    addiu $s5, $s5, %lo(D_8005151C)
    lui $s2, %hi(D_80051754)
    addiu $s2, $s2, %lo(D_80051754)
    addiu $s6, $s2, 0x1
    addiu $s3, $s2, 0x2
    addiu $v0, $v0, 0x3C0
    lui $at, %hi(D_8006DFA0)
    sw $v0, %lo(D_8006DFA0)($at)
    lui $v0, %hi(D_8001083C)
    addiu $v0, $v0, %lo(D_8001083C)
    lui $at, %hi(D_8006DFA4)
    sw $zero, %lo(D_8006DFA4)($at)
    lui $at, %hi(D_8006DFA8)
    sw $v0, %lo(D_8006DFA8)($at)
.L8003EB0C:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8006DFA0)
    lw $v1, %lo(D_8006DFA0)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8003EB54
     nop
    lui $v1, %hi(D_8006DFA4)
    lw $v1, %lo(D_8006DFA4)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_8006DFA4)
    sw $v0, %lo(D_8006DFA4)($at)
    lui $v0, 0x3C
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003EBCC
     nop
.L8003EB54:
    lui $a0, %hi(D_800107AC)
    addiu $a0, $a0, %lo(D_800107AC)
    jal puts
     nop
    lbu $a0, 0x0($s2)
    lbu $v0, 0x1($s2)
    lui $a1, %hi(D_8006DFA8)
    lw $a1, %lo(D_8006DFA8)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    sll $a0, $a0, 2
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_80051499)
    lbu $v0, %lo(D_80051499)($v0)
    addu $a0, $a0, $s5
    sll $v0, $v0, 2
    sw $v1, 0x10($sp)
    lui $at, %hi(D_8005149C)
    addiu $at, $at, %lo(D_8005149C)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lw $a3, 0x0($a0)
    lui $a0, %hi(D_800107BC)
    addiu $a0, $a0, %lo(D_800107BC)
    jal printf
     nop
    jal CD_flush
     nop
    j .L8003EBD0
     addiu $v0, $zero, -0x1
.L8003EBCC:
    addu $v0, $zero, $zero
.L8003EBD0:
    bne $v0, $zero, .L8003ED38
     addiu $v0, $zero, -0x1
    jal CheckCallback
     nop
    beq $v0, $zero, .L8003EC90
     nop
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $s1, $v0, 0x3
.L8003EC00:
    jal getintr
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L8003EC80
     andi $v0, $s0, 0x4
    beq $v0, $zero, .L8003EC48
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_8005147C)
    lw $v0, %lo(D_8005147C)($v0)
    nop
    beq $v0, $zero, .L8003EC44
     nop
    lbu $a0, 0x0($s6)
    lui $a1, %hi(D_8006DF90)
    addiu $a1, $a1, %lo(D_8006DF90)
    jalr $v0
     nop
.L8003EC44:
    andi $v0, $s0, 0x2
.L8003EC48:
    beq $v0, $zero, .L8003EC00
     nop
    lui $v0, %hi(D_80051478)
    lw $v0, %lo(D_80051478)($v0)
    nop
    beq $v0, $zero, .L8003EC00
     nop
    lbu $a0, 0x0($s2)
    lui $a1, %hi(D_8006DF88)
    addiu $a1, $a1, %lo(D_8006DF88)
    jalr $v0
     nop
    j .L8003EC00
     nop
.L8003EC80:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    sb $s1, 0x0($v0)
.L8003EC90:
    lbu $v0, 0x0($s3)
    nop
    andi $a2, $v0, 0xFF
    beq $a2, $zero, .L8003ECE0
     nop
    sb $zero, 0x0($s3)
    lui $a0, %hi(D_8006DF98)
    addiu $a0, $a0, %lo(D_8006DF98)
    beq $s4, $zero, .L8003ED28
     addu $a1, $s4, $zero
    ori $v1, $zero, 0x7
    addiu $a3, $zero, -0x1
.L8003ECC0:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a1)
    bne $v1, $a3, .L8003ECC0
     addiu $a1, $a1, 0x1
    j .L8003ED38
     addu $v0, $a2, $zero
.L8003ECE0:
    lbu $v0, -0x1($s3)
    nop
    andi $a2, $v0, 0xFF
    beq $a2, $zero, .L8003ED30
     nop
    sb $zero, -0x1($s3)
    addu $a1, $s4, $zero
    lui $a0, %hi(D_8006DF90)
    addiu $a0, $a0, %lo(D_8006DF90)
    beq $a1, $zero, .L8003ED28
     ori $v1, $zero, 0x7
    addiu $a3, $zero, -0x1
.L8003ED10:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a1)
    bne $v1, $a3, .L8003ED10
     addiu $a1, $a1, 0x1
.L8003ED28:
    j .L8003ED38
     addu $v0, $a2, $zero
.L8003ED30:
    beq $s7, $zero, .L8003EB0C
     addu $v0, $zero, $zero
.L8003ED38:
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @library main 8003ED68 CD_cw
.section .text.CD_cw, "ax", @progbits
.globl CD_cw
CD_cw:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    addiu $sp, $sp, -0x50
    sw $s5, 0x3C($sp)
    addu $s5, $a1, $zero
    sw $s7, 0x44($sp)
    addu $s7, $a2, $zero
    sw $s0, 0x28($sp)
    addu $s0, $a3, $zero
    sw $s3, 0x34($sp)
    addu $s3, $a0, $zero
    sw $ra, 0x48($sp)
    sw $s6, 0x40($sp)
    sw $s4, 0x38($sp)
    sw $s2, 0x30($sp)
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003EDD8
     sw $s1, 0x2C($sp)
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 2
    lui $at, %hi(D_8005149C)
    addiu $at, $at, %lo(D_8005149C)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $a0, %hi(D_80010848)
    addiu $a0, $a0, %lo(D_80010848)
    jal printf
     nop
.L8003EDD8:
    andi $v0, $s3, 0xFF
    sll $v1, $v0, 2
    lui $at, %hi(D_800516BC)
    addiu $at, $at, %lo(D_800516BC)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8003EE40
     addu $a0, $zero, $zero
    bne $s5, $zero, .L8003EE40
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003F1A0
     addiu $v0, $zero, -0x2
    lui $at, %hi(D_8005149C)
    addiu $at, $at, %lo(D_8005149C)
    addu $at, $at, $v1
    lw $a1, 0x0($at)
    lui $a0, %hi(D_80010850)
    addiu $a0, $a0, %lo(D_80010850)
    jal printf
     nop
    j .L8003F1A0
     addiu $v0, $zero, -0x2
.L8003EE40:
    jal CD_sync
     addu $a1, $zero, $zero
    andi $v1, $s3, 0xFF
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L8003EE84
     addu $a0, $zero, $zero
    addu $v1, $s5, $zero
.L8003EE5C:
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_80051494)
    addiu $at, $at, %lo(D_80051494)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L8003EE5C
     addiu $v1, $v1, 0x1
.L8003EE84:
    lui $v0, %hi(D_80051754)
    addiu $v0, $v0, %lo(D_80051754)
    sb $zero, 0x0($v0)
    andi $v0, $s3, 0xFF
    sll $a0, $v0, 2
    lui $at, %hi(D_800515BC)
    addiu $at, $at, %lo(D_800515BC)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    lui $v1, %hi(D_800515BC)
    addiu $v1, $v1, %lo(D_800515BC)
    beq $v0, $zero, .L8003EEC0
     nop
    lui $at, %hi(D_80051755)
    sb $zero, %lo(D_80051755)($at)
.L8003EEC0:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    sb $zero, 0x0($v0)
    addiu $v0, $v1, 0x100
    addu $v1, $a0, $v0
    lw $v0, 0x0($v1)
    nop
    blez $v0, .L8003EF18
     addu $a0, $zero, $zero
    addu $a2, $v1, $zero
    addu $a1, $s5, $zero
.L8003EEF0:
    lui $v1, %hi(D_80051744)
    lw $v1, %lo(D_80051744)($v1)
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    sb $v0, 0x0($v1)
    lw $v0, 0x0($a2)
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $v0
    bne $v0, $zero, .L8003EEF0
     nop
.L8003EF18:
    lui $v0, %hi(D_80051740)
    lw $v0, %lo(D_80051740)($v0)
    lui $at, %hi(D_80051499)
    sb $s3, %lo(D_80051499)($at)
    sb $s3, 0x0($v0)
    bne $s0, $zero, .L8003F1A0
     addu $v0, $zero, $zero
    jal VSync
     addiu $a0, $zero, -0x1
    addiu $v0, $v0, 0x3C0
    lui $a0, %hi(D_80051754)
    addiu $a0, $a0, %lo(D_80051754)
    lui $at, %hi(D_8006DFA0)
    sw $v0, %lo(D_8006DFA0)($at)
    lui $at, %hi(D_8006DFA4)
    sw $zero, %lo(D_8006DFA4)($at)
    lbu $v1, 0x0($a0)
    lui $v0, %hi(D_80010860)
    addiu $v0, $v0, %lo(D_80010860)
    lui $at, %hi(D_8006DFA8)
    sw $v0, %lo(D_8006DFA8)($at)
    bne $v1, $zero, .L8003F118
     nop
    lui $s4, %hi(D_8005151C)
    addiu $s4, $s4, %lo(D_8005151C)
    addu $s2, $a0, $zero
    addiu $s6, $a0, 0x1
.L8003EF84:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8006DFA0)
    lw $v1, %lo(D_8006DFA0)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8003EFCC
     nop
    lui $v1, %hi(D_8006DFA4)
    lw $v1, %lo(D_8006DFA4)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_8006DFA4)
    sw $v0, %lo(D_8006DFA4)($at)
    lui $v0, 0x3C
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003F044
     nop
.L8003EFCC:
    lui $a0, %hi(D_800107AC)
    addiu $a0, $a0, %lo(D_800107AC)
    jal puts
     nop
    lbu $a0, 0x0($s2)
    lbu $v0, 0x1($s2)
    lui $a1, %hi(D_8006DFA8)
    lw $a1, %lo(D_8006DFA8)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    sll $a0, $a0, 2
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_80051499)
    lbu $v0, %lo(D_80051499)($v0)
    addu $a0, $a0, $s4
    sll $v0, $v0, 2
    sw $v1, 0x10($sp)
    lui $at, %hi(D_8005149C)
    addiu $at, $at, %lo(D_8005149C)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lw $a3, 0x0($a0)
    lui $a0, %hi(D_800107BC)
    addiu $a0, $a0, %lo(D_800107BC)
    jal printf
     nop
    jal CD_flush
     nop
    j .L8003F048
     addiu $v0, $zero, -0x1
.L8003F044:
    addu $v0, $zero, $zero
.L8003F048:
    bne $v0, $zero, .L8003F1A0
     addiu $v0, $zero, -0x1
    jal CheckCallback
     nop
    beq $v0, $zero, .L8003F108
     nop
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $s1, $v0, 0x3
.L8003F078:
    jal getintr
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L8003F0F8
     andi $v0, $s0, 0x4
    beq $v0, $zero, .L8003F0C0
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_8005147C)
    lw $v0, %lo(D_8005147C)($v0)
    nop
    beq $v0, $zero, .L8003F0BC
     nop
    lbu $a0, 0x0($s6)
    lui $a1, %hi(D_8006DF90)
    addiu $a1, $a1, %lo(D_8006DF90)
    jalr $v0
     nop
.L8003F0BC:
    andi $v0, $s0, 0x2
.L8003F0C0:
    beq $v0, $zero, .L8003F078
     nop
    lui $v0, %hi(D_80051478)
    lw $v0, %lo(D_80051478)($v0)
    nop
    beq $v0, $zero, .L8003F078
     nop
    lbu $a0, 0x0($s2)
    lui $a1, %hi(D_8006DF88)
    addiu $a1, $a1, %lo(D_8006DF88)
    jalr $v0
     nop
    j .L8003F078
     nop
.L8003F0F8:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    sb $s1, 0x0($v0)
.L8003F108:
    lbu $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L8003EF84
     nop
.L8003F118:
    lui $v0, %hi(D_80051754)
    addiu $v0, $v0, %lo(D_80051754)
    lbu $v0, 0x0($v0)
    ori $v1, $zero, 0x2
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L8003F154
     addu $a2, $s7, $zero
    andi $v1, $s3, 0xFF
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L8003F154
     nop
    lbu $v0, 0x0($s5)
    nop
    lui $at, %hi(D_80051498)
    sb $v0, %lo(D_80051498)($at)
.L8003F154:
    lui $a0, %hi(D_8006DF88)
    addiu $a0, $a0, %lo(D_8006DF88)
    beq $a2, $zero, .L8003F184
     nop
    ori $v1, $zero, 0x7
    addiu $a1, $zero, -0x1
.L8003F16C:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a2)
    bne $v1, $a1, .L8003F16C
     addiu $a2, $a2, 0x1
.L8003F184:
    lui $v0, %hi(D_80051754)
    addiu $v0, $v0, %lo(D_80051754)
    lbu $v0, 0x0($v0)
    nop
    xori $v0, $v0, 0x5
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
.L8003F1A0:
    lw $ra, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @library main 8003F1D0 CD_vol
.section .text.CD_vol, "ax", @progbits
.globl CD_vol
CD_vol:
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x2
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051744)
    lw $v1, %lo(D_80051744)($v1)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051748)
    lw $v1, %lo(D_80051748)($v1)
    lbu $v0, 0x1($a0)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x3
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051740)
    lw $v1, %lo(D_80051740)($v1)
    lbu $v0, 0x2($a0)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051744)
    lw $v1, %lo(D_80051744)($v1)
    lbu $v0, 0x3($a0)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051748)
    lw $v1, %lo(D_80051748)($v1)
    ori $v0, $zero, 0x20
    sb $v0, 0x0($v1)
    jr $ra
     addu $v0, $zero, $zero

# @library main 8003F258 CD_flush
.section .text.CD_flush, "ax", @progbits
.globl CD_flush
CD_flush:
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x7
    beq $v0, $zero, .L8003F2DC
     ori $v1, $zero, 0x7
    ori $a0, $zero, 0x1
.L8003F28C:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    sb $a0, 0x0($v0)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    nop
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_80051744)
    lw $v0, %lo(D_80051744)($v0)
    nop
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x7
    bne $v0, $zero, .L8003F28C
     nop
.L8003F2DC:
    lui $at, %hi(D_80051756)
    sb $zero, %lo(D_80051756)($at)
    lui $v1, %hi(D_80051756)
    lbu $v1, %lo(D_80051756)($v1)
    lui $v0, %hi(D_80051755)
    addiu $v0, $v0, %lo(D_80051755)
    sb $v1, 0x0($v0)
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_80051754)
    sb $v0, %lo(D_80051754)($at)
    sb $zero, 0x0($v1)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_8005174C)
    lw $v1, %lo(D_8005174C)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    jr $ra
     nop

# @library main 8003F338 CD_initvol
.section .text.CD_initvol, "ax", @progbits
.globl CD_initvol
CD_initvol:
    lui $v1, %hi(D_80051750)
    lw $v1, %lo(D_80051750)($v1)
    nop
    lhu $v0, 0x1B8($v1)
    nop
    bne $v0, $zero, .L8003F374
     addiu $sp, $sp, -0x8
    lhu $v0, 0x1BA($v1)
    nop
    bne $v0, $zero, .L8003F378
     ori $v0, $zero, 0x3FFF
    sh $v0, 0x180($v1)
    sh $v0, 0x182($v1)
    lui $v1, %hi(D_80051750)
    lw $v1, %lo(D_80051750)($v1)
.L8003F374:
    ori $v0, $zero, 0x3FFF
.L8003F378:
    sh $v0, 0x1B0($v1)
    sh $v0, 0x1B2($v1)
    ori $v0, $zero, 0xC001
    sh $v0, 0x1AA($v1)
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x80
    sb $v0, 0x2($sp)
    sb $v0, 0x0($sp)
    ori $v0, $zero, 0x2
    sb $zero, 0x3($sp)
    sb $zero, 0x1($sp)
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051744)
    lw $v1, %lo(D_80051744)($v1)
    lbu $v0, 0x0($sp)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051748)
    lw $v1, %lo(D_80051748)($v1)
    lbu $v0, 0x1($sp)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x3
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051740)
    lw $v1, %lo(D_80051740)($v1)
    lbu $v0, 0x2($sp)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051744)
    lw $v1, %lo(D_80051744)($v1)
    lbu $v0, 0x3($sp)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_80051748)
    lw $v1, %lo(D_80051748)($v1)
    ori $v0, $zero, 0x20
    sb $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003F42C CD_initintr
.section .text.CD_initintr, "ax", @progbits
.globl CD_initintr
CD_initintr:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8005147C)
    sw $zero, %lo(D_8005147C)($at)
    lui $at, %hi(D_80051478)
    sw $zero, %lo(D_80051478)($at)
    lui $at, %hi(D_8005148C)
    sw $zero, %lo(D_8005148C)($at)
    lui $at, %hi(D_80051488)
    sw $zero, %lo(D_80051488)($at)
    jal ResetCallback
     nop
    lui $a1, %hi(func_8003F8E4)
    addiu $a1, $a1, %lo(func_8003F8E4)
    jal InterruptCallback
     ori $a0, $zero, 0x2
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003F47C CD_init
.section .text.CD_init, "ax", @progbits
.globl CD_init
CD_init:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(D_8001089C)
    addiu $a0, $a0, %lo(D_8001089C)
    sw $ra, 0x10($sp)
    jal puts
     nop
    lui $a0, %hi(D_800108A8)
    addiu $a0, $a0, %lo(D_800108A8)
    lui $a1, %hi(D_80051758)
    addiu $a1, $a1, %lo(D_80051758)
    jal printf
     nop
    lui $at, %hi(D_80051499)
    sb $zero, %lo(D_80051499)($at)
    lui $at, %hi(D_80051498)
    sb $zero, %lo(D_80051498)($at)
    lui $at, %hi(D_8005147C)
    sw $zero, %lo(D_8005147C)($at)
    lui $at, %hi(D_80051478)
    sw $zero, %lo(D_80051478)($at)
    lui $at, %hi(D_8005148C)
    sw $zero, %lo(D_8005148C)($at)
    lui $at, %hi(D_80051488)
    sw $zero, %lo(D_80051488)($at)
    jal ResetCallback
     nop
    lui $a1, %hi(func_8003F8E4)
    addiu $a1, $a1, %lo(func_8003F8E4)
    jal InterruptCallback
     ori $a0, $zero, 0x2
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x7
    beq $v0, $zero, .L8003F578
     ori $a0, $zero, 0x1
    ori $v1, $zero, 0x7
.L8003F528:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    sb $a0, 0x0($v0)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    nop
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_80051744)
    lw $v0, %lo(D_80051744)($v0)
    nop
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x7
    bne $v0, $zero, .L8003F528
     nop
.L8003F578:
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(D_80051756)
    sb $zero, %lo(D_80051756)($at)
    lui $v1, %hi(D_80051756)
    lbu $v1, %lo(D_80051756)($v1)
    lui $v0, %hi(D_80051755)
    addiu $v0, $v0, %lo(D_80051755)
    sb $v1, 0x0($v0)
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_80051754)
    sb $v0, %lo(D_80051754)($at)
    sb $zero, 0x0($v1)
    lui $v0, %hi(D_80051748)
    lw $v0, %lo(D_80051748)($v0)
    addu $a3, $zero, $zero
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_8005174C)
    lw $v1, %lo(D_8005174C)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    jal CD_cw
     nop
    lui $v0, %hi(D_80051488)
    lw $v0, %lo(D_80051488)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003F608
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
.L8003F608:
    ori $a0, $zero, 0xA
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003F658
     addiu $v0, $zero, -0x1
    ori $a0, $zero, 0xC
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003F658
     addiu $v0, $zero, -0x1
    addu $a0, $zero, $zero
    jal CD_sync
     addu $a1, $zero, $zero
    xori $v0, $v0, 0x2
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
.L8003F658:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003F668 CD_datasync
.section .text.CD_datasync, "ax", @progbits
.globl CD_datasync
CD_datasync:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $a0, $zero
    addiu $a0, $zero, -0x1
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    jal VSync
     sw $s0, 0x18($sp)
    lui $s3, %hi(D_8005149C)
    addiu $s3, $s3, %lo(D_8005149C)
    lui $s1, %hi(D_80051754)
    addiu $s1, $s1, %lo(D_80051754)
    lui $s0, %hi(D_8005151C)
    addiu $s0, $s0, %lo(D_8005151C)
    addiu $v0, $v0, 0x3C0
    lui $at, %hi(D_8006DFA0)
    sw $v0, %lo(D_8006DFA0)($at)
    lui $v0, %hi(D_800108B4)
    addiu $v0, $v0, %lo(D_800108B4)
    lui $at, %hi(D_8006DFA4)
    sw $zero, %lo(D_8006DFA4)($at)
    lui $at, %hi(D_8006DFA8)
    sw $v0, %lo(D_8006DFA8)($at)
.L8003F6C8:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8006DFA0)
    lw $v1, %lo(D_8006DFA0)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8003F710
     nop
    lui $v1, %hi(D_8006DFA4)
    lw $v1, %lo(D_8006DFA4)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_8006DFA4)
    sw $v0, %lo(D_8006DFA4)($at)
    lui $v0, 0x3C
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003F780
     nop
.L8003F710:
    lui $a0, %hi(D_800107AC)
    addiu $a0, $a0, %lo(D_800107AC)
    jal puts
     nop
    lbu $a0, 0x0($s1)
    lbu $v0, 0x1($s1)
    lui $a1, %hi(D_8006DFA8)
    lw $a1, %lo(D_8006DFA8)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $a0, $a0, 2
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_80051499)
    lbu $v0, %lo(D_80051499)($v0)
    addu $a0, $a0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    sw $v1, 0x10($sp)
    lw $a2, 0x0($v0)
    lw $a3, 0x0($a0)
    lui $a0, %hi(D_800107BC)
    addiu $a0, $a0, %lo(D_800107BC)
    jal printf
     nop
    jal CD_flush
     nop
    j .L8003F784
     addiu $v0, $zero, -0x1
.L8003F780:
    addu $v0, $zero, $zero
.L8003F784:
    bne $v0, $zero, .L8003F7B4
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80051780)
    lw $v0, %lo(D_80051780)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L8003F7B4
     addu $v0, $zero, $zero
    beq $s2, $zero, .L8003F6C8
     ori $v0, $zero, 0x1
.L8003F7B4:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 8003F7D4 CD_getsector
.section .text.CD_getsector, "ax", @progbits
.globl CD_getsector
CD_getsector:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    lui $a2, 0x2
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_80051748)
    lw $v1, %lo(D_80051748)($v1)
    ori $v0, $zero, 0x80
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_80051770)
    lw $v0, %lo(D_80051770)($v0)
    ori $a2, $a2, 0x943
    sw $a2, 0x0($v0)
    lui $v1, %hi(D_8005174C)
    lw $v1, %lo(D_8005174C)($v1)
    ori $v0, $zero, 0x1323
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80051774)
    lw $v1, %lo(D_80051774)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8000
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051778)
    lw $v0, %lo(D_80051778)($v0)
    nop
    sw $a0, 0x0($v0)
    lui $v0, 0x1
    lui $v1, %hi(D_8005177C)
    lw $v1, %lo(D_8005177C)($v1)
    or $a1, $a1, $v0
    sw $a1, 0x0($v1)
    lui $v1, %hi(D_8005173C)
    lw $v1, %lo(D_8005173C)($v1)
.L8003F85C:
    nop
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L8003F85C
     lui $v0, 0x1100
    lui $v1, %hi(D_80051780)
    lw $v1, %lo(D_80051780)($v1)
    nop
    sw $v0, 0x0($v1)
    lui $a0, %hi(D_80051780)
    lw $a0, %lo(D_80051780)($a0)
    nop
    lw $v0, 0x0($a0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L8003F8BC
     addu $v1, $a0, $zero
    lui $a0, 0x100
.L8003F8A8:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a0
    bne $v0, $zero, .L8003F8A8
     nop
.L8003F8BC:
    lui $v1, %hi(D_8005174C)
    lw $v1, %lo(D_8005174C)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    jr $ra
     addu $v0, $zero, $zero

# @library main 8003F8D4 func_8003F8D4
.section .text.func_8003F8D4, "ax", @progbits
.globl func_8003F8D4
func_8003F8D4:
    lui $at, %hi(D_80051720)
    sw $a0, %lo(D_80051720)($at)
    jr $ra
     nop

# @library main 8003F8E4 func_8003F8E4
.section .text.func_8003F8E4, "ax", @progbits
.globl func_8003F8E4
func_8003F8E4:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x0($v0)
    lui $s2, %hi(D_80051755)
    addiu $s2, $s2, %lo(D_80051755)
    andi $s1, $v0, 0x3
.L8003F910:
    jal getintr
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L8003F998
     andi $v0, $s0, 0x4
    beq $v0, $zero, .L8003F958
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_8005147C)
    lw $v0, %lo(D_8005147C)($v0)
    nop
    beq $v0, $zero, .L8003F954
     nop
    lbu $a0, 0x0($s2)
    lui $a1, %hi(D_8006DF90)
    addiu $a1, $a1, %lo(D_8006DF90)
    jalr $v0
     nop
.L8003F954:
    andi $v0, $s0, 0x2
.L8003F958:
    beq $v0, $zero, .L8003F910
     nop
    lui $v1, %hi(D_80051478)
    lw $v1, %lo(D_80051478)($v1)
    nop
    beq $v1, $zero, .L8003F910
     nop
    lui $v0, %hi(D_80051754)
    addiu $v0, $v0, %lo(D_80051754)
    lbu $a0, 0x0($v0)
    lui $a1, %hi(D_8006DF88)
    addiu $a1, $a1, %lo(D_8006DF88)
    jalr $v1
     nop
    j .L8003F910
     nop
.L8003F998:
    lui $v0, %hi(D_8005173C)
    lw $v0, %lo(D_8005173C)($v0)
    nop
    sb $s1, 0x0($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003F9C4 CdSearchFile
.section .text.CdSearchFile, "ax", @progbits
.globl CdSearchFile
CdSearchFile:
    lui $v1, %hi(D_80051788)
    lw $v1, %lo(D_80051788)($v1)
    lui $v0, %hi(D_80051490)
    lw $v0, %lo(D_80051490)($v0)
    addiu $sp, $sp, -0x50
    sw $s5, 0x44($sp)
    addu $s5, $a0, $zero
    sw $s3, 0x3C($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x48($sp)
    sw $s4, 0x40($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    beq $v1, $v0, .L8003FA24
     sw $s0, 0x30($sp)
    jal CD_newmedia
     nop
    beq $v0, $zero, .L8003FC84
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80051490)
    lw $v0, %lo(D_80051490)($v0)
    nop
    lui $at, %hi(D_80051788)
    sw $v0, %lo(D_80051788)($at)
.L8003FA24:
    lbu $v1, 0x0($s3)
    ori $v0, $zero, 0x5C
    beq $v1, $v0, .L8003FA44
     ori $a0, $zero, 0x1
    j .L8003FC84
     addu $v0, $zero, $zero
.L8003FA3C:
    j .L8003FAD4
     sb $zero, 0x10($sp)
.L8003FA44:
    sb $zero, 0x10($sp)
    addu $s0, $s3, $zero
    addu $s2, $zero, $zero
    ori $s4, $zero, 0x5C
.L8003FA54:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $s4, .L8003FA98
     addiu $s1, $sp, 0x10
    ori $v1, $zero, 0x5C
    lbu $v0, 0x0($s0)
.L8003FA6C:
    nop
    beq $v0, $zero, .L8003FAD8
     slti $v0, $s2, 0x8
    lbu $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
    sb $v0, 0x0($s1)
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $v1, .L8003FA6C
     addiu $s1, $s1, 0x1
    lbu $v0, 0x0($s0)
.L8003FA98:
    nop
    beq $v0, $zero, .L8003FAD8
     slti $v0, $s2, 0x8
    addiu $s0, $s0, 0x1
    sb $zero, 0x0($s1)
    jal CD_searchdir
     addiu $a1, $sp, 0x10
    addu $a0, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L8003FA3C
     nop
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L8003FA54
     nop
.L8003FAD4:
    slti $v0, $s2, 0x8
.L8003FAD8:
    bne $v0, $zero, .L8003FB0C
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003FC80
     addu $a1, $s3, $zero
    lui $a0, %hi(D_800108C0)
    addiu $a0, $a0, %lo(D_800108C0)
    jal printf
     addu $a2, $s2, $zero
    j .L8003FC84
     addu $v0, $zero, $zero
.L8003FB0C:
    lbu $v0, 0x10($sp)
    nop
    bne $v0, $zero, .L8003FB40
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003FC80
     addu $a1, $s3, $zero
    lui $a0, %hi(D_800108DC)
    addiu $a0, $a0, %lo(D_800108DC)
    j .L8003FC78
     nop
.L8003FB40:
    jal CD_cachefile
     sb $zero, 0x0($s1)
    bne $v0, $zero, .L8003FB7C
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003FC84
     addu $v0, $zero, $zero
    lui $a0, %hi(D_800108F4)
    addiu $a0, $a0, %lo(D_800108F4)
    jal printf
     nop
    j .L8003FC84
     addu $v0, $zero, $zero
.L8003FB7C:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003FBA4
     addu $s2, $zero, $zero
    lui $a0, %hi(D_80010910)
    addiu $a0, $a0, %lo(D_80010910)
    jal printf
     addiu $a1, $sp, 0x10
.L8003FBA4:
    lui $v0, %hi(D_8006DFB4)
    addiu $v0, $v0, %lo(D_8006DFB4)
    addiu $s0, $v0, -0x8
    addu $s3, $v0, $zero
    addu $s1, $zero, $zero
.L8003FBB8:
    lui $at, %hi(D_8006DFB4)
    addiu $at, $at, %lo(D_8006DFB4)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8003FC5C
     addu $a0, $s3, $zero
    jal func_8003FCAC
     addiu $a1, $sp, 0x10
    beq $v0, $zero, .L8003FC44
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003FC0C
     nop
    lui $a0, %hi(D_80010930)
    addiu $a0, $a0, %lo(D_80010930)
    jal printf
     addiu $a1, $sp, 0x10
.L8003FC0C:
    lw $v0, 0x0($s0)
    lw $v1, 0x4($s0)
    lw $a0, 0x8($s0)
    lw $a1, 0xC($s0)
    sw $v0, 0x0($s5)
    sw $v1, 0x4($s5)
    sw $a0, 0x8($s5)
    sw $a1, 0xC($s5)
    lw $v0, 0x10($s0)
    lw $v1, 0x14($s0)
    sw $v0, 0x10($s5)
    sw $v1, 0x14($s5)
    j .L8003FC84
     addu $v0, $s0, $zero
.L8003FC44:
    addiu $s0, $s0, 0x18
    addiu $s3, $s3, 0x18
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x40
    bne $v0, $zero, .L8003FBB8
     addiu $s1, $s1, 0x18
.L8003FC5C:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003FC80
     addiu $a1, $sp, 0x10
    lui $a0, %hi(D_8001093C)
    addiu $a0, $a0, %lo(D_8001093C)
.L8003FC78:
    jal printf
     nop
.L8003FC80:
    addu $v0, $zero, $zero
.L8003FC84:
    lw $ra, 0x48($sp)
    lw $s5, 0x44($sp)
    lw $s4, 0x40($sp)
    lw $s3, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @library main 8003FCAC func_8003FCAC
.section .text.func_8003FCAC, "ax", @progbits
.globl func_8003FCAC
func_8003FCAC:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal strncmp
     ori $a2, $zero, 0xC
    sltiu $v0, $v0, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003FCD0 CD_newmedia
.section .text.CD_newmedia, "ax", @progbits
.globl CD_newmedia
CD_newmedia:
    addiu $sp, $sp, -0x40
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x10
    sw $s0, 0x20($sp)
    lui $s0, %hi(D_8006FBAC)
    addiu $s0, $s0, %lo(D_8006FBAC)
    addu $a2, $s0, $zero
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    jal cd_read
     sw $s1, 0x24($sp)
    addu $s1, $v0, $zero
    ori $v0, $zero, 0x1
    beq $s1, $v0, .L8003FD44
     addiu $a0, $s0, 0x1
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003FF9C
     addu $v0, $zero, $zero
    lui $a0, %hi(D_8001094C)
    addiu $a0, $a0, %lo(D_8001094C)
    jal printf
     nop
    j .L8003FF9C
     addu $v0, $zero, $zero
.L8003FD44:
    lui $a1, %hi(D_80010978)
    addiu $a1, $a1, %lo(D_80010978)
    jal strncmp
     ori $a2, $zero, 0x5
    beq $v0, $zero, .L8003FD88
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003FF9C
     addu $v0, $zero, $zero
    lui $a0, %hi(D_80010980)
    addiu $a0, $a0, %lo(D_80010980)
    jal printf
     nop
    j .L8003FF9C
     addu $v0, $zero, $zero
.L8003FD88:
    lui $a1, %hi(D_8006FC38)
    addiu $a1, $a1, %lo(D_8006FC38)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    nop
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    ori $a0, $zero, 0x1
    lw $a1, 0x18($sp)
    jal cd_read
     addu $a2, $s0, $zero
    beq $v0, $s1, .L8003FDEC
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L8003FF9C
     addu $v0, $zero, $zero
    lw $a1, 0x18($sp)
    lui $a0, %hi(D_800109B0)
    addiu $a0, $a0, %lo(D_800109B0)
    jal printf
     nop
    j .L8003FF9C
     addu $v0, $zero, $zero
.L8003FDEC:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003FE14
     addu $s1, $s0, $zero
    lui $a0, %hi(D_800109D4)
    addiu $a0, $a0, %lo(D_800109D4)
    jal printf
     nop
.L8003FE14:
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L8003FF40
     addu $a3, $zero, $zero
    lui $s4, %hi(D_8006E5B4)
    addiu $s4, $s4, %lo(D_8006E5B4)
    addiu $s5, $s4, 0x4
.L8003FE2C:
    lbu $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L8003FF40
     sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $s0, $v0, 2
    addu $v0, $s0, $s4
    lwl $v1, 0x5($s1)
    lwr $v1, 0x2($s1)
    nop
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    addu $s2, $s0, $s5
    addu $a0, $s2, $zero
    lbu $v0, 0x6($s1)
    addiu $s3, $a3, 0x1
    lui $at, %hi(D_8006E5AC)
    addiu $at, $at, %lo(D_8006E5AC)
    addu $at, $at, $s0
    sw $s3, 0x0($at)
    lui $at, %hi(D_8006E5B0)
    addiu $at, $at, %lo(D_8006E5B0)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lbu $a2, 0x0($s1)
    jal func_80040398
     addiu $a1, $s1, 0x8
    lbu $v0, 0x0($s1)
    nop
    addu $v0, $s2, $v0
    sb $zero, 0x0($v0)
    lbu $v1, 0x0($s1)
    nop
    andi $v0, $v1, 0x1
    addiu $v0, $v0, 0x8
    addu $v1, $v1, $v0
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003FF1C
     addu $s1, $s1, $v1
    lui $at, %hi(D_8006E5B4)
    addiu $at, $at, %lo(D_8006E5B4)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_8006E5AC)
    addiu $at, $at, %lo(D_8006E5AC)
    addu $at, $at, $s0
    lw $a2, 0x0($at)
    lui $at, %hi(D_8006E5B0)
    addiu $at, $at, %lo(D_8006E5B0)
    addu $at, $at, $s0
    lw $a3, 0x0($at)
    lui $a0, %hi(D_800109F4)
    addiu $a0, $a0, %lo(D_800109F4)
    jal printf
     sw $s2, 0x10($sp)
.L8003FF1C:
    addu $a3, $s3, $zero
    slti $v0, $a3, 0x80
    beq $v0, $zero, .L8003FF6C
     nop
    lui $v0, %hi(D_800703AC)
    addiu $v0, $v0, %lo(D_800703AC)
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L8003FE2C
     nop
.L8003FF40:
    slti $v0, $a3, 0x80
    beq $v0, $zero, .L8003FF6C
     sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_8006E5B0)
    addiu $at, $at, %lo(D_8006E5B0)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
.L8003FF6C:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    lui $at, %hi(D_80051784)
    sw $zero, %lo(D_80051784)($at)
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003FF9C
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_80010A08)
    addiu $a0, $a0, %lo(D_80010A08)
    jal printf
     addu $a1, $a3, $zero
    ori $v0, $zero, 0x1
.L8003FF9C:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @library main 8003FFC4 CD_searchdir
.section .text.CD_searchdir, "ax", @progbits
.globl CD_searchdir
CD_searchdir:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x18($sp)
    lui $s2, %hi(D_8006E5B8)
    addiu $s2, $s2, %lo(D_8006E5B8)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x24($sp)
.L8003FFF8:
    lui $at, %hi(D_8006E5B0)
    addiu $at, $at, %lo(D_8006E5B0)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L80040048
     nop
    bne $v0, $s3, .L80040034
     addu $a0, $s4, $zero
    jal strcmp
     addu $a1, $s2, $zero
    bne $v0, $zero, .L80040038
     addiu $s2, $s2, 0x2C
    j .L8004004C
     addiu $v0, $s0, 0x1
.L80040034:
    addiu $s2, $s2, 0x2C
.L80040038:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x80
    bne $v0, $zero, .L8003FFF8
     addiu $s1, $s1, 0x2C
.L80040048:
    addiu $v0, $zero, -0x1
.L8004004C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80040070 CD_cachefile
.section .text.CD_cachefile, "ax", @progbits
.globl CD_cachefile
CD_cachefile:
    lui $v0, %hi(D_80051784)
    lw $v0, %lo(D_80051784)($v0)
    addiu $sp, $sp, -0x40
    sw $s6, 0x38($sp)
    addu $s6, $a0, $zero
    sw $ra, 0x3C($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    beq $s6, $v0, .L800402FC
     sw $s0, 0x20($sp)
    ori $a0, $zero, 0x1
    sll $v0, $s6, 1
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    subu $v0, $v0, $s6
    sll $v0, $v0, 2
    lui $at, %hi(D_8006E588)
    addiu $at, $at, %lo(D_8006E588)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $s0, %hi(D_8006FBAC)
    addiu $s0, $s0, %lo(D_8006FBAC)
    jal cd_read
     addu $a2, $s0, $zero
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L80040114
     nop
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    blez $v0, .L80040300
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_80010A2C)
    addiu $a0, $a0, %lo(D_80010A2C)
    jal printf
     nop
    j .L80040300
     addiu $v0, $zero, -0x1
.L80040114:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8004013C
     addu $s2, $zero, $zero
    lui $a0, %hi(D_80010A4C)
    addiu $a0, $a0, %lo(D_80010A4C)
    jal printf
     nop
.L8004013C:
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L800402A8
     nop
    lui $s5, %hi(D_8006DFAC)
    addiu $s5, $s5, %lo(D_8006DFAC)
    addiu $s3, $s5, 0x8
    addu $s1, $zero, $zero
    addu $s4, $s5, $zero
.L8004015C:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L800402A8
     nop
    lwl $v0, 0x5($s0)
    lwr $v0, 0x2($s0)
    nop
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    lw $a0, 0x18($sp)
    jal CdIntToPos
     addu $a1, $s4, $zero
    addiu $v0, $s5, 0x4
    addu $v0, $s1, $v0
    lwl $v1, 0xD($s0)
    lwr $v1, 0xA($s0)
    nop
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    beq $s2, $zero, .L800401C0
     ori $v0, $zero, 0x1
    beq $s2, $v0, .L800401D0
     addu $a0, $s3, $zero
    j .L800401F0
     nop
.L800401C0:
    lui $v0, %hi(D_80010A68)
    lhu $v0, %lo(D_80010A68)($v0)
    j .L8004020C
     sh $v0, 0x8($s5)
.L800401D0:
    lui $v0, %hi(D_80010A6C)
    lh $v0, %lo(D_80010A6C)($v0)
    lui $v1, %hi(D_80010A6E)
    lb $v1, %lo(D_80010A6E)($v1)
    sh $v0, 0x20($s5)
    sb $v1, 0x22($s5)
    j .L8004020C
     nop
.L800401F0:
    lbu $a2, 0x20($s0)
    jal func_80040398
     addiu $a1, $s0, 0x21
    lbu $v0, 0x20($s0)
    nop
    addu $v0, $s3, $v0
    sb $zero, 0x0($v0)
.L8004020C:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80040278
     addiu $s4, $s4, 0x18
    lui $at, %hi(D_8006DFAC)
    addiu $at, $at, %lo(D_8006DFAC)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8006DFAD)
    addiu $at, $at, %lo(D_8006DFAD)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8006DFAE)
    addiu $at, $at, %lo(D_8006DFAE)
    addu $at, $at, $s1
    lbu $a3, 0x0($at)
    lui $at, %hi(D_8006DFB0)
    addiu $at, $at, %lo(D_8006DFB0)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    lui $a0, %hi(D_80010A70)
    addiu $a0, $a0, %lo(D_80010A70)
    sw $s3, 0x14($sp)
    jal printf
     sw $v0, 0x10($sp)
.L80040278:
    addiu $s3, $s3, 0x18
    lbu $v0, 0x0($s0)
    addiu $s2, $s2, 0x1
    addu $s0, $s0, $v0
    slti $v0, $s2, 0x40
    beq $v0, $zero, .L800402A8
     addiu $s1, $s1, 0x18
    lui $v0, %hi(D_800703AC)
    addiu $v0, $v0, %lo(D_800703AC)
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L8004015C
     nop
.L800402A8:
    lui $at, %hi(D_80051784)
    sw $s6, %lo(D_80051784)($at)
    slti $v0, $s2, 0x40
    beq $v0, $zero, .L800402D4
     sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 3
    lui $at, %hi(D_8006DFB4)
    addiu $at, $at, %lo(D_8006DFB4)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
.L800402D4:
    lui $v0, %hi(D_80051484)
    lw $v0, %lo(D_80051484)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80040300
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_80010A8C)
    addiu $a0, $a0, %lo(D_80010A8C)
    jal printf
     addu $a1, $s2, $zero
.L800402FC:
    ori $v0, $zero, 0x1
.L80040300:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @library main 8004032C cd_read
.section .text.cd_read, "ax", @progbits
.globl cd_read
cd_read:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    addu $a0, $a1, $zero
    addiu $a1, $sp, 0x10
    sw $s0, 0x18($sp)
    sw $ra, 0x20($sp)
    jal CdIntToPos
     addu $s0, $a2, $zero
    ori $a0, $zero, 0x2
    addiu $a1, $sp, 0x10
    jal CdControl
     addu $a2, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal CdRead
     ori $a2, $zero, 0x80
    addu $a0, $zero, $zero
    jal CdReadSync
     addu $a1, $zero, $zero
    sltiu $v0, $v0, 0x1
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80040398 func_80040398
.section .text.func_80040398, "ax", @progbits
.globl func_80040398
func_80040398:
    addiu $sp, $sp, -0x8
    beq $a2, $zero, .L800403C0
     addiu $v1, $a2, -0x1
    addiu $a2, $zero, -0x1
.L800403A8:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a0)
    bne $v1, $a2, .L800403A8
     addiu $a0, $a0, 0x1
.L800403C0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 800403CC CdRead2
.section .text.CdRead2, "ax", @progbits
.globl CdRead2
CdRead2:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0xE
    addiu $a1, $sp, 0x10
    addu $a2, $zero, $zero
    sw $ra, 0x1C($sp)
    jal CdControl
     sb $s0, 0x10($sp)
    andi $v0, $s0, 0x100
    beq $v0, $zero, .L8004043C
     andi $v0, $s0, 0x20
    beq $v0, $zero, .L80040414
     ori $v0, $zero, 0x1
    lui $at, %hi(D_80071A80)
    sw $zero, %lo(D_80071A80)($at)
    j .L8004041C
     nop
.L80040414:
    lui $at, %hi(D_80071A80)
    sw $v0, %lo(D_80071A80)($at)
.L8004041C:
    lui $a0, %hi(func_80040788)
    addiu $a0, $a0, %lo(func_80040788)
    jal CdDataCallback
     nop
    lui $a0, %hi(func_80040460)
    addiu $a0, $a0, %lo(func_80040460)
    jal CdReadyCallback
     nop
.L8004043C:
    ori $a0, $zero, 0x1B
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80040460 func_80040460
.section .text.func_80040460, "ax", @progbits
.globl func_80040460
func_80040460:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StCdInterrupt
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80040480 CdDiskReady
.section .text.CdDiskReady, "ax", @progbits
.globl CdDiskReady
CdDiskReady:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x10
    sw $ra, 0x20($sp)
    jal CdControlB
     sw $s1, 0x1C($sp)
    lbu $v0, 0x10($sp)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L8004058C
     ori $v0, $zero, 0x10
    ori $a0, $zero, 0x13
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    addu $a1, $v0, $zero
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L800404F8
     ori $s1, $zero, 0x2
    lbu $a0, 0x10($sp)
    ori $v1, $zero, 0x2
    bne $a0, $v1, .L8004058C
     ori $v0, $zero, 0x5
    beq $a1, $zero, .L8004058C
     nop
    j .L8004058C
     ori $v0, $zero, 0x2
.L800404F8:
    addu $s0, $zero, $zero
.L800404FC:
    lbu $v0, 0x10($sp)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L80040560
     nop
    lbu $v0, 0x10($sp)
    nop
    bne $v0, $s1, .L80040528
     nop
    bne $a1, $zero, .L8004058C
     ori $v0, $zero, 0x2
.L80040528:
    jal VSync
     ori $a0, $zero, 0x1E
    ori $a0, $zero, 0x13
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    lbu $v1, 0x10($sp)
    nop
    bne $v1, $s1, .L80040528
     addu $a1, $v0, $zero
    beq $a1, $zero, .L80040528
     ori $v0, $zero, 0x2
    j .L8004058C
     nop
.L80040560:
    jal VSync
     ori $a0, $zero, 0x1E
    ori $a0, $zero, 0x13
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    addu $a1, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800404FC
     ori $v0, $zero, 0x5
.L8004058C:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 800405A4 CdGetDiskType
.section .text.CdGetDiskType, "ax", @progbits
.globl CdGetDiskType
CdGetDiskType:
    addiu $sp, $sp, -0x838
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x818
    ori $v0, $zero, 0x80
    sw $ra, 0x830($sp)
    sw $s1, 0x82C($sp)
    sw $s0, 0x828($sp)
    jal CdControl
     sb $v0, 0x820($sp)
    lbu $v0, 0x818($sp)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800406B8
     ori $v0, $zero, 0x10
    ori $a0, $zero, 0x10
    jal CdIntToPos
     addiu $a1, $sp, 0x10
    ori $a0, $zero, 0xE
    addiu $a1, $sp, 0x820
    jal CdControl
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x1B
    addiu $a1, $sp, 0x10
    jal CdControl
     addu $a2, $zero, $zero
    addu $s0, $zero, $zero
    ori $s1, $zero, 0x1
    addu $a0, $zero, $zero
.L80040618:
    jal CdReady
     addiu $a1, $sp, 0x818
    addu $v1, $v0, $zero
    beq $v1, $s1, .L8004064C
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L8004064C
     ori $a0, $zero, 0x1B
    addiu $a1, $sp, 0x10
    jal CdControl
     addu $a2, $zero, $zero
    j .L80040618
     addu $a0, $zero, $zero
.L8004064C:
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L8004067C
     ori $a0, $zero, 0x9
    lbu $v1, 0x818($sp)
    nop
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L80040674
     andi $v0, $v1, 0x2
    j .L800406B8
     ori $v0, $zero, 0x10
.L80040674:
    j .L800406B8
     sltu $v0, $zero, $v0
.L8004067C:
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    addiu $a0, $sp, 0x18
    jal CdGetSector
     ori $a1, $zero, 0x200
    addiu $a0, $sp, 0x19
    lui $a1, %hi(D_80010AAC)
    addiu $a1, $a1, %lo(D_80010AAC)
    jal strncmp
     ori $a2, $zero, 0x5
    addu $v1, $v0, $zero
    bne $v1, $zero, .L800406B8
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x2
.L800406B8:
    lw $ra, 0x830($sp)
    lw $s1, 0x82C($sp)
    lw $s0, 0x828($sp)
    addiu $sp, $sp, 0x838
    jr $ra
     nop

# @library main 800406D0 StClearRing
.section .text.StClearRing, "ax", @progbits
.globl StClearRing
StClearRing:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(D_8009F4E0)
    lw $a1, %lo(D_8009F4E0)($a1)
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8009BBA0)
    sw $zero, %lo(D_8009BBA0)($at)
    lui $at, %hi(D_8009BB9C)
    sw $zero, %lo(D_8009BB9C)($at)
    lui $at, %hi(D_8009BB98)
    sw $zero, %lo(D_8009BB98)($at)
    lui $at, %hi(D_800953D8)
    sw $zero, %lo(D_800953D8)($at)
    jal func_800409BC
     addu $a0, $zero, $zero
    lui $at, %hi(movie_sector_waits)
    sw $zero, %lo(movie_sector_waits)($at)
    lui $at, %hi(D_80071A78)
    sh $zero, %lo(D_80071A78)($at)
    lui $at, %hi(D_800715A8)
    sw $zero, %lo(D_800715A8)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80040730 StUnSetRing
.section .text.StUnSetRing, "ax", @progbits
.globl StUnSetRing
StUnSetRing:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal EnterCriticalSection
     nop
    jal CdDataCallback
     addu $a0, $zero, $zero
    jal CdReadyCallback
     addu $a0, $zero, $zero
    lui $v0, %hi(D_8005179C)
    lw $v0, %lo(D_8005179C)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v0, %hi(D_800517A8)
    lw $v0, %lo(D_800517A8)($v0)
    nop
    sb $zero, 0x0($v0)
    jal ExitCriticalSection
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80040788 func_80040788
.section .text.func_80040788, "ax", @progbits
.globl func_80040788
func_80040788:
    lui $v0, %hi(D_8009BB9C)
    lw $v0, %lo(D_8009BB9C)($v0)
    lui $v1, %hi(D_8009BD24)
    lw $v1, %lo(D_8009BD24)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x2
    sh $v1, 0x0($v0)
    lui $a2, %hi(D_800703AC)
    addiu $a2, $a2, %lo(D_800703AC)
    lwl $v1, 0x1F($v0)
    lwr $v1, 0x1C($v0)
    nop
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    lw $v0, 0x8($v0)
    lui $v1, %hi(D_8009BB98)
    lw $v1, %lo(D_8009BB98)($v1)
    lui $a0, %hi(D_80074D08)
    lw $a0, %lo(D_80074D08)($a0)
    lui $at, %hi(D_800703B0)
    sw $v0, %lo(D_800703B0)($at)
    lui $at, %hi(D_8009BB9C)
    sw $v1, %lo(D_8009BB9C)($at)
    beq $a0, $zero, .L80040800
     nop
    jalr $a0
     nop
.L80040800:
    lui $at, %hi(D_800953D8)
    sw $zero, %lo(D_800953D8)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80040818 StGetBackloc
.section .text.StGetBackloc, "ax", @progbits
.globl StGetBackloc
StGetBackloc:
    lui $v0, %hi(D_80071A80)
    lw $v0, %lo(D_80071A80)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $v0, $zero, .L80040860
     sw $ra, 0x14($sp)
    lui $a0, %hi(D_800703AC)
    addiu $a0, $a0, %lo(D_800703AC)
    jal CdPosToInt
     nop
    addiu $a0, $v0, 0x1
    jal CdIntToPos
     addu $a1, $s0, $zero
    lui $v0, %hi(D_800703B0)
    lw $v0, %lo(D_800703B0)($v0)
    j .L80040864
     nop
.L80040860:
    addiu $v0, $zero, -0x1
.L80040864:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80040878 StSetStream
.section .text.StSetStream, "ax", @progbits
.globl StSetStream
StSetStream:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a3, $zero
    sw $s2, 0x18($sp)
    lw $s2, 0x30($sp)
    sw $ra, 0x1C($sp)
    jal StSetMask
     ori $a0, $zero, 0x1
    andi $s0, $s0, 0x1
    lui $at, %hi(D_8009BD10)
    sw $zero, %lo(D_8009BD10)($at)
    lui $at, %hi(D_80074D08)
    sw $s1, %lo(D_80074D08)($at)
    lui $at, %hi(D_80071A7C)
    sw $s0, %lo(D_80071A7C)($at)
    lui $at, %hi(D_8008141C)
    sw $zero, %lo(D_8008141C)($at)
    lui $at, %hi(D_8007DDC8)
    sw $zero, %lo(D_8007DDC8)($at)
    lui $at, %hi(D_80071A78)
    sh $zero, %lo(D_80071A78)($at)
    lui $at, %hi(D_800715A8)
    sw $zero, %lo(D_800715A8)($at)
    lui $at, %hi(D_8007554C)
    sw $s2, %lo(D_8007554C)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80040900 StFreeRing
.section .text.StFreeRing, "ax", @progbits
.globl StFreeRing
StFreeRing:
    lui $a1, 0x8208
    ori $a1, $a1, 0x2083
    lui $v0, %hi(D_8009F4E0)
    lw $v0, %lo(D_8009F4E0)($v0)
    lui $a2, %hi(D_8009BD24)
    lw $a2, %lo(D_8009BD24)($a2)
    sll $v0, $v0, 5
    addu $v0, $v0, $a2
    subu $a0, $a0, $v0
    sra $v1, $a0, 2
    mult $v1, $a1
    sra $a0, $a0, 31
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 8
    subu $a1, $v0, $a0
    sll $v0, $a1, 5
    addu $v0, $v0, $a2
    ori $a0, $zero, 0x4
    lh $v1, 0x0($v0)
    lhu $v0, 0x6($v0)
    beq $v1, $a0, .L80040964
     addiu $sp, $sp, -0x8
    j .L800409B0
     ori $v0, $zero, 0x1
.L80040964:
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    blez $v0, .L800409A0
     addu $a0, $zero, $zero
    addu $a2, $v0, $zero
    addu $v0, $a0, $a1
.L8004097C:
    addiu $a0, $a0, 0x1
    lui $v1, %hi(D_8009BD24)
    lw $v1, %lo(D_8009BD24)($v1)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sh $zero, 0x0($v0)
    slt $v0, $a0, $a2
    bne $v0, $zero, .L8004097C
     addu $v0, $a0, $a1
.L800409A0:
    addu $v0, $a0, $a1
    lui $at, %hi(D_8009BBA0)
    sw $v0, %lo(D_8009BBA0)($at)
    addu $v0, $zero, $zero
.L800409B0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 800409BC func_800409BC
.section .text.func_800409BC, "ax", @progbits
.globl func_800409BC
func_800409BC:
    addiu $sp, $sp, -0x8
    beq $a1, $zero, .L800409F0
     addu $a2, $zero, $zero
.L800409C8:
    addu $v0, $a2, $a0
    addiu $a2, $a2, 0x1
    lui $v1, %hi(D_8009BD24)
    lw $v1, %lo(D_8009BD24)($v1)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $zero, 0x0($v0)
    sltu $v0, $a2, $a1
    bne $v0, $zero, .L800409C8
     nop
.L800409F0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 800409FC StGetNext
.section .text.StGetNext, "ax", @progbits
.globl StGetNext
StGetNext:
    addu $a3, $a0, $zero
    lui $v0, %hi(D_8009BBA0)
    lw $v0, %lo(D_8009BBA0)($v0)
    lui $v1, %hi(D_8009BD24)
    lw $v1, %lo(D_8009BD24)($v1)
    sll $v0, $v0, 5
    addu $a2, $v0, $v1
    lhu $v0, 0x0($a2)
    ori $v1, $zero, 0x1
    andi $v0, $v0, 0xFFFF
    bne $v0, $v1, .L80040A60
     addu $t0, $a1, $zero
    lui $v0, %hi(D_8009BD18)
    lw $v0, %lo(D_8009BD18)($v0)
    lui $at, %hi(D_8009BBA0)
    sw $zero, %lo(D_8009BBA0)($at)
    beq $v0, $zero, .L80040A48
     nop
    sh $zero, 0x0($a2)
.L80040A48:
    lui $v0, %hi(D_8009BBA0)
    lw $v0, %lo(D_8009BBA0)($v0)
    lui $v1, %hi(D_8009BD24)
    lw $v1, %lo(D_8009BD24)($v1)
    sll $v0, $v0, 5
    addu $a2, $v0, $v1
.L80040A60:
    lhu $v0, 0x0($a2)
    ori $v1, $zero, 0x2
    andi $v0, $v0, 0xFFFF
    bne $v0, $v1, .L80040AB8
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x4
    sh $v0, 0x0($a2)
    addu $v0, $zero, $zero
    lui $a0, %hi(D_8009F4E0)
    lw $a0, %lo(D_8009F4E0)($a0)
    lui $v1, %hi(D_8009BD24)
    lw $v1, %lo(D_8009BD24)($v1)
    lui $a1, %hi(D_8009BBA0)
    lw $a1, %lo(D_8009BBA0)($a1)
    sll $a0, $a0, 5
    addu $a0, $a0, $v1
    sll $v1, $a1, 6
    subu $v1, $v1, $a1
    sll $v1, $v1, 5
    addu $a0, $a0, $v1
    sw $a0, 0x0($a3)
    sw $a2, 0x0($t0)
.L80040AB8:
    jr $ra
     nop

# @library main 80040AC0 StSetMask
.section .text.StSetMask, "ax", @progbits
.globl StSetMask
StSetMask:
    lui $at, %hi(D_8009BD1C)
    sw $a0, %lo(D_8009BD1C)($at)
    lui $at, %hi(D_8007DDD0)
    sw $a1, %lo(D_8007DDD0)($at)
    lui $at, %hi(D_8009BD18)
    sw $a2, %lo(D_8009BD18)($at)
    jr $ra
     nop

# @library main 80040AE0 StCdInterrupt
.section .text.StCdInterrupt, "ax", @progbits
.globl StCdInterrupt
StCdInterrupt:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(D_800953D8)
    lw $v0, %lo(D_800953D8)($v0)
    ori $a0, $zero, 0x1
    beq $v0, $a0, .L80041448
     sw $ra, 0x38($sp)
    lui $v0, %hi(D_80071A7C)
    lw $v0, %lo(D_80071A7C)($v0)
    nop
    beq $v0, $zero, .L80040B6C
     nop
    lui $v0, %hi(D_8005182C)
    lw $v0, %lo(D_8005182C)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L80040B6C
     nop
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    lui $at, %hi(movie_sector_waits)
    sw $a0, %lo(movie_sector_waits)($at)
    beq $v0, $zero, .L80040B5C
     nop
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
.L80040B5C:
    lui $at, %hi(D_80051854)
    sw $a0, %lo(D_80051854)($at)
    j .L80041448
     nop
.L80040B6C:
    jal CdReady
     addiu $a1, $sp, 0x30
    ori $v1, $zero, 0x5
    beq $v0, $v1, .L80041448
     nop
    lbu $v0, 0x30($sp)
    lbu $v1, 0x31($sp)
    sh $v0, 0x22($sp)
    sh $v1, 0x24($sp)
    lhu $v0, 0x22($sp)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80040BB4
     ori $v0, $zero, 0x3
    lui $at, %hi(D_80051854)
    sw $v0, %lo(D_80051854)($at)
    j .L80041448
     nop
.L80040BB4:
    lui $v0, %hi(D_8009BB98)
    lw $v0, %lo(D_8009BB98)($v0)
    lui $v1, %hi(D_8009BD24)
    lw $v1, %lo(D_8009BD24)($v1)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    lui $at, %hi(D_800703B4)
    sw $v0, %lo(D_800703B4)($at)
    lhu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L80040C24
     nop
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L80040C14
     ori $v0, $zero, 0x4
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
    ori $v0, $zero, 0x4
.L80040C14:
    lui $at, %hi(D_80051854)
    sw $v0, %lo(D_80051854)($at)
    j .L80041448
     nop
.L80040C24:
    lui $v0, %hi(D_8005180C)
    lw $v0, %lo(D_8005180C)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v0, %hi(D_80051818)
    lw $v0, %lo(D_80051818)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v0, %hi(D_8005180C)
    lw $v0, %lo(D_8005180C)($v0)
    lui $a0, 0x2
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_80051818)
    lw $v1, %lo(D_80051818)($v1)
    ori $v0, $zero, 0x80
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_8005181C)
    lw $v0, %lo(D_8005181C)($v0)
    ori $a0, $a0, 0x943
    sw $a0, 0x0($v0)
    lui $v1, %hi(D_80051820)
    lw $v1, %lo(D_80051820)($v1)
    ori $v0, $zero, 0x1323
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80071A80)
    lw $v0, %lo(D_80071A80)($v0)
    nop
    bne $v0, $zero, .L80040CEC
     nop
    addiu $v1, $sp, 0x28
    addiu $a0, $sp, 0x2C
.L80040CA0:
    lui $v0, %hi(D_80051814)
    lw $v0, %lo(D_80051814)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    sltu $v0, $v1, $a0
    bne $v0, $zero, .L80040CA0
     nop
    addu $v1, $zero, $zero
    lui $a0, %hi(D_80051814)
    lw $a0, %lo(D_80051814)($a0)
.L80040CD4:
    nop
    lbu $v0, 0x0($a0)
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L80040CD4
     nop
.L80040CEC:
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L80040D2C
     lui $t0, 0x1100
    ori $a2, $zero, 0x8
    addu $a3, $zero, $zero
    lui $a1, %hi(D_8009961C)
    lw $a1, %lo(D_8009961C)($a1)
    lui $a0, %hi(D_800703B4)
    lw $a0, %lo(D_800703B4)($a0)
    sll $a1, $a1, 11
    jal func_80041458
     addu $a1, $a1, $v0
    j .L80040D50
     nop
.L80040D2C:
    ori $a0, $zero, 0x3
    addu $a2, $zero, $zero
    lui $a1, %hi(D_800703B4)
    lw $a1, %lo(D_800703B4)($a1)
    ori $a3, $zero, 0x8
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    jal func_8004148C
     sw $zero, 0x18($sp)
.L80040D50:
    lui $a0, %hi(D_8005183C)
    lw $a0, %lo(D_8005183C)($a0)
    nop
    lw $v0, 0x0($a0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L80040D88
     addu $v1, $a0, $zero
    lui $a0, 0x100
.L80040D74:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a0
    bne $v0, $zero, .L80040D74
     nop
.L80040D88:
    lui $v0, %hi(D_800703B4)
    lw $v0, %lo(D_800703B4)($v0)
    lui $v1, 0x2
    lwl $a0, 0x2B($sp)
    lwr $a0, 0x28($sp)
    nop
    swl $a0, 0x1F($v0)
    swr $a0, 0x1C($v0)
    lui $v0, %hi(D_8005181C)
    lw $v0, %lo(D_8005181C)($v0)
    ori $v1, $v1, 0x843
    sw $v1, 0x0($v0)
    lui $v1, %hi(D_80051820)
    lw $v1, %lo(D_80051820)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_8009BD1C)
    lw $v1, %lo(D_8009BD1C)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80040E4C
     nop
    lui $a0, %hi(D_8007DDD0)
    lw $a0, %lo(D_8007DDD0)($a0)
    nop
    beq $a0, $zero, .L80040E4C
     nop
    lui $v1, %hi(D_800703B4)
    lw $v1, %lo(D_800703B4)($v1)
    nop
    lhu $v0, 0x8($v1)
    nop
    beq $a0, $v0, .L80040E44
     nop
    sh $zero, 0x0($v1)
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L80041448
     nop
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
    j .L80041448
     nop
.L80040E44:
    lui $at, %hi(D_8009BD1C)
    sw $zero, %lo(D_8009BD1C)($at)
.L80040E4C:
    lui $a0, %hi(D_800703B4)
    lw $a0, %lo(D_800703B4)($a0)
    nop
    lhu $v0, 0x0($a0)
    ori $v1, $zero, 0x160
    andi $v0, $v0, 0xFFFF
    bne $v0, $v1, .L80040E88
     nop
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_8008141C)
    lw $v1, %lo(D_8008141C)($v1)
    srl $v0, $v0, 10
    andi $v0, $v0, 0x1F
    beq $v0, $v1, .L80040ED0
     nop
.L80040E88:
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L80040EAC
     nop
    lui $at, %hi(D_8009961C)
    sw $zero, %lo(D_8009961C)($at)
    j .L80040EB0
     nop
.L80040EAC:
    lhu $v0, 0x0($a0)
.L80040EB0:
    lui $v1, %hi(D_800703B4)
    lw $v1, %lo(D_800703B4)($v1)
    ori $v0, $zero, 0x5
    lui $at, %hi(D_80051854)
    sw $v0, %lo(D_80051854)($at)
    sh $zero, 0x0($v1)
    j .L80041448
     nop
.L80040ED0:
    lui $v1, %hi(D_80071A78)
    lh $v1, %lo(D_80071A78)($v1)
    lhu $v0, 0x4($a0)
    nop
    bne $v1, $v0, .L80040F0C
     nop
    lui $v1, %hi(D_800715A8)
    lw $v1, %lo(D_800715A8)($v1)
    nop
    beq $v1, $zero, .L80040F90
     nop
    lhu $v0, 0x8($a0)
    nop
    beq $v1, $v0, .L80040F90
     nop
.L80040F0C:
    lui $a0, %hi(D_8009BB9C)
    lw $a0, %lo(D_8009BB9C)($a0)
    lui $a1, %hi(D_8009BB98)
    lw $a1, %lo(D_8009BB98)($a1)
    lui $at, %hi(D_800715A8)
    sw $zero, %lo(D_800715A8)($at)
    lui $at, %hi(D_80071A78)
    sh $zero, %lo(D_80071A78)($at)
    jal func_800409BC
     subu $a1, $a1, $a0
    lui $v0, %hi(D_8009BB9C)
    lw $v0, %lo(D_8009BB9C)($v0)
    lui $v1, %hi(D_800703B4)
    lw $v1, %lo(D_800703B4)($v1)
    lui $at, %hi(D_8009BB98)
    sw $v0, %lo(D_8009BB98)($at)
    sh $zero, 0x0($v1)
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L80040F80
     ori $v0, $zero, 0x6
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
    ori $v0, $zero, 0x6
.L80040F80:
    lui $at, %hi(D_80051854)
    sw $v0, %lo(D_80051854)($at)
    j .L80041448
     nop
.L80040F90:
    lui $v1, %hi(D_800703B4)
    lw $v1, %lo(D_800703B4)($v1)
    nop
    lhu $v0, 0x4($v1)
    nop
    bne $v0, $zero, .L800411F8
     ori $v0, $zero, 0xA
    lhu $v0, 0x8($v1)
    lui $v1, %hi(D_8009BD18)
    lw $v1, %lo(D_8009BD18)($v1)
    lui $at, %hi(D_80071A78)
    sh $zero, %lo(D_80071A78)($at)
    andi $v0, $v0, 0xFFFF
    lui $at, %hi(D_800715A8)
    sw $v0, %lo(D_800715A8)($at)
    beq $v1, $zero, .L80041084
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L80041084
     nop
    lui $a0, %hi(D_8009BB9C)
    lw $a0, %lo(D_8009BB9C)($a0)
    lui $a1, %hi(D_8009BB98)
    lw $a1, %lo(D_8009BB98)($a1)
    lui $at, %hi(D_800715A8)
    sw $zero, %lo(D_800715A8)($at)
    lui $at, %hi(D_80071A78)
    sh $zero, %lo(D_80071A78)($at)
    jal func_800409BC
     subu $a1, $a1, $a0
    lui $v0, %hi(D_8009BB9C)
    lw $v0, %lo(D_8009BB9C)($v0)
    lui $v1, %hi(D_800703B4)
    lw $v1, %lo(D_800703B4)($v1)
    lui $at, %hi(D_8009BB98)
    sw $v0, %lo(D_8009BB98)($at)
    sh $zero, 0x0($v1)
    lui $v1, %hi(D_8007554C)
    lw $v1, %lo(D_8007554C)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009BD1C)
    sw $v0, %lo(D_8009BD1C)($at)
    beq $v1, $zero, .L80041044
     nop
    jalr $v1
     nop
.L80041044:
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L80041074
     ori $v0, $zero, 0x7
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
    ori $v0, $zero, 0x7
.L80041074:
    lui $at, %hi(D_80051854)
    sw $v0, %lo(D_80051854)($at)
    j .L80041448
     nop
.L80041084:
    lui $v0, %hi(D_8009F4E0)
    lw $v0, %lo(D_8009F4E0)($v0)
    lui $v1, %hi(D_8009BB98)
    lw $v1, %lo(D_8009BB98)($v1)
    lui $a0, %hi(D_800703B4)
    lw $a0, %lo(D_800703B4)($a0)
    subu $v0, $v0, $v1
    lhu $v1, 0x6($a0)
    addiu $v0, $v0, -0x1
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800411E0
     nop
    lui $v0, %hi(D_8009BD18)
    lw $v0, %lo(D_8009BD18)($v0)
    nop
    bne $v0, $zero, .L80041130
     ori $v0, $zero, 0x1
    sh $v0, 0x0($a0)
    lui $v1, %hi(D_8007554C)
    lw $v1, %lo(D_8007554C)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009BD1C)
    sw $v0, %lo(D_8009BD1C)($at)
    beq $v1, $zero, .L800410F0
     nop
    jalr $v1
     nop
.L800410F0:
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L80041120
     ori $v0, $zero, 0x8
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
    ori $v0, $zero, 0x8
.L80041120:
    lui $at, %hi(D_80051854)
    sw $v0, %lo(D_80051854)($at)
    j .L80041448
     nop
.L80041130:
    lui $v0, %hi(D_8009BD24)
    lw $v0, %lo(D_8009BD24)($v0)
    nop
    lh $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L80041190
     ori $v0, $zero, 0x1
    sh $zero, 0x0($a0)
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L80041180
     ori $v0, $zero, 0x9
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
    ori $v0, $zero, 0x9
.L80041180:
    lui $at, %hi(D_80051854)
    sw $v0, %lo(D_80051854)($at)
    j .L80041448
     nop
.L80041190:
    sh $v0, 0x0($a0)
    lui $a1, %hi(D_8009BD24)
    lw $a1, %lo(D_8009BD24)($a1)
    lui $a0, %hi(D_800703B4)
    lw $a0, %lo(D_800703B4)($a0)
    addu $v1, $zero, $zero
    lui $at, %hi(D_8009BB98)
    sw $zero, %lo(D_8009BB98)($at)
.L800411B0:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $v1, $v1, 0x1
    sw $v0, 0x0($a1)
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L800411B0
     addiu $a1, $a1, 0x4
    lui $v0, %hi(D_8009BD24)
    lw $v0, %lo(D_8009BD24)($v0)
    nop
    lui $at, %hi(D_800703B4)
    sw $v0, %lo(D_800703B4)($at)
.L800411E0:
    lui $v0, %hi(D_8009BB98)
    lw $v0, %lo(D_8009BB98)($v0)
    nop
    lui $at, %hi(D_8009BB9C)
    sw $v0, %lo(D_8009BB9C)($at)
    ori $v0, $zero, 0xA
.L800411F8:
    lui $at, %hi(D_80051854)
    sw $v0, %lo(D_80051854)($at)
    lui $v0, %hi(D_80071A78)
    lhu $v0, %lo(D_80071A78)($v0)
    lui $v1, %hi(D_8009F4E0)
    lw $v1, %lo(D_8009F4E0)($v1)
    lui $a0, %hi(D_8009BB98)
    lw $a0, %lo(D_8009BB98)($a0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80071A78)
    sh $v0, %lo(D_80071A78)($at)
    lui $v0, %hi(D_8009BD24)
    lw $v0, %lo(D_8009BD24)($v0)
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    sll $v0, $a0, 6
    subu $v0, $v0, $a0
    sll $v0, $v0, 5
    lui $a0, %hi(D_80071A7C)
    lw $a0, %lo(D_80071A7C)($a0)
    addu $v1, $v1, $v0
    lui $at, %hi(D_8009BD20)
    sw $v1, %lo(D_8009BD20)($at)
    beq $a0, $zero, .L80041288
     lui $t0, 0x1100
    lui $v1, 0x2
    lui $v0, %hi(D_8005181C)
    lw $v0, %lo(D_8005181C)($v0)
    ori $v1, $v1, 0x943
    sw $v1, 0x0($v0)
    lui $v1, %hi(D_80051820)
    lw $v1, %lo(D_80051820)($v1)
    ori $v0, $zero, 0x1323
    sw $v0, 0x0($v1)
    j .L800412A4
     nop
.L80041288:
    lui $v1, 0x2102
    ori $v1, $v1, 0x843
    lui $t0, 0x1140
    lui $v0, %hi(D_8005181C)
    lw $v0, %lo(D_8005181C)($v0)
    ori $t0, $t0, 0x100
    sw $v1, 0x0($v0)
.L800412A4:
    lui $v0, %hi(D_800703B4)
    lw $v0, %lo(D_800703B4)($v0)
    nop
    lhu $v1, 0x6($v0)
    lhu $v0, 0x4($v0)
    addiu $v1, $v1, -0x1
    bne $v1, $v0, .L8004136C
     ori $v1, $zero, 0x1
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    lui $at, %hi(D_800953D8)
    sw $v1, %lo(D_800953D8)($at)
    beq $v0, $zero, .L80041320
     ori $a2, $zero, 0x1F8
    ori $a3, $zero, 0x1
    lui $a1, %hi(D_8009961C)
    lw $a1, %lo(D_8009961C)($a1)
    lui $a0, %hi(D_8009BD20)
    lw $a0, %lo(D_8009BD20)($a0)
    sll $a1, $a1, 11
    addu $a1, $a1, $v0
    jal func_80041458
     addiu $a1, $a1, 0x20
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
    j .L80041344
     nop
.L80041320:
    ori $a0, $zero, 0x3
    addu $a2, $zero, $zero
    lui $a1, %hi(D_8009BD20)
    lw $a1, %lo(D_8009BD20)($a1)
    ori $a3, $zero, 0x1F8
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    jal func_8004148C
     sw $zero, 0x18($sp)
.L80041344:
    lui $v0, %hi(D_8007DDC8)
    lw $v0, %lo(D_8007DDC8)($v0)
    lui $at, %hi(D_80071A78)
    sh $zero, %lo(D_80071A78)($at)
    lui $at, %hi(D_800715A8)
    sw $zero, %lo(D_800715A8)($at)
    lui $at, %hi(D_8008141C)
    sw $v0, %lo(D_8008141C)($at)
    j .L800413E8
     nop
.L8004136C:
    lui $v0, %hi(D_8009BD10)
    lw $v0, %lo(D_8009BD10)($v0)
    nop
    beq $v0, $zero, .L800413C4
     ori $a2, $zero, 0x1F8
    addu $a3, $zero, $zero
    lui $a1, %hi(D_8009961C)
    lw $a1, %lo(D_8009961C)($a1)
    lui $a0, %hi(D_8009BD20)
    lw $a0, %lo(D_8009BD20)($a0)
    sll $a1, $a1, 11
    addu $a1, $a1, $v0
    jal func_80041458
     addiu $a1, $a1, 0x20
    lui $v0, %hi(D_8009961C)
    lw $v0, %lo(D_8009961C)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009961C)
    sw $v0, %lo(D_8009961C)($at)
    j .L800413E8
     nop
.L800413C4:
    ori $a0, $zero, 0x3
    addu $a2, $zero, $zero
    lui $a1, %hi(D_8009BD20)
    lw $a1, %lo(D_8009BD20)($a1)
    ori $a3, $zero, 0x1F8
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    jal func_8004148C
     sw $zero, 0x18($sp)
.L800413E8:
    lui $v1, %hi(D_80051820)
    lw $v1, %lo(D_80051820)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_800703B4)
    lw $v1, %lo(D_800703B4)($v1)
    ori $v0, $zero, 0x3
    sh $v0, 0x0($v1)
    lui $v0, %hi(D_8009BB98)
    lw $v0, %lo(D_8009BB98)($v0)
    lui $v1, %hi(D_8009BD10)
    lw $v1, %lo(D_8009BD10)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009BB98)
    sw $v0, %lo(D_8009BB98)($at)
    beq $v1, $zero, .L80041448
     nop
    lui $v0, %hi(D_800953D8)
    lw $v0, %lo(D_800953D8)($v0)
    nop
    beq $v0, $zero, .L80041448
     nop
    jal func_80040788
     nop
.L80041448:
    lw $ra, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @library main 80041458 func_80041458
.section .text.func_80041458, "ax", @progbits
.globl func_80041458
func_80041458:
    addiu $sp, $sp, -0x8
    beq $a2, $zero, .L80041480
     addu $v1, $zero, $zero
.L80041464:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x1
    sw $v0, 0x0($a0)
    sltu $v0, $v1, $a2
    bne $v0, $zero, .L80041464
     addiu $a0, $a0, 0x4
.L80041480:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8004148C func_8004148C
.section .text.func_8004148C, "ax", @progbits
.globl func_8004148C
func_8004148C:
    addiu $sp, $sp, -0x38
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x24($sp)
    addu $s3, $a2, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a3, $zero
    addu $a0, $zero, $zero
    sll $a1, $s0, 4
    lui $v0, 0x100
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s1, 0x1C($sp)
    lui $at, %hi(D_1F801088)
    addu $at, $a1, $at
    lw $v1, %lo(D_1F801088)($at)
    lw $s5, 0x48($sp)
    lbu $s1, 0x4C($sp)
    and $v1, $v1, $v0
    beq $v1, $zero, .L80041518
     andi $v0, $s1, 0xFF
    lui $a2, 0x1
    lui $v1, 0x100
.L800414F0:
    beq $a0, $a2, .L8004153C
     nop
    lui $at, %hi(D_1F801088)
    addu $at, $a1, $at
    lw $v0, %lo(D_1F801088)($at)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800414F0
     addiu $a0, $a0, 0x1
    andi $v0, $s1, 0xFF
.L80041518:
    ori $a1, $zero, 0x1
    bne $v0, $a1, .L80041560
     sllv $v0, $a1, $s0
    lui $v1, %hi(D_80051828)
    lw $v1, %lo(D_80051828)($v1)
    nop
    lbu $a0, 0x2($v1)
    j .L80041578
     or $a0, $a0, $v0
.L8004153C:
    lui $at, %hi(D_1F801088)
    addu $at, $a1, $at
    lw $a1, %lo(D_1F801088)($at)
    lui $a0, %hi(D_80010AB4)
    addiu $a0, $a0, %lo(D_80010AB4)
    jal printf
     nop
    j .L80041518
     andi $v0, $s1, 0xFF
.L80041560:
    lui $v1, %hi(D_80051828)
    lw $v1, %lo(D_80051828)($v1)
    nop
    lbu $a0, 0x2($v1)
    nor $v0, $zero, $v0
    and $a0, $a0, $v0
.L80041578:
    sb $a0, 0x2($v1)
    lui $v0, %hi(D_80051828)
    lw $v0, %lo(D_80051828)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    sw $v0, 0x10($sp)
    sll $a2, $s0, 2
    addiu $a2, $a2, 0x3
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $a2
    lui $a1, 0x1F80
    ori $a1, $a1, 0x1080
    sll $v0, $s0, 4
    addu $a1, $v0, $a1
    lui $a0, %hi(D_80051824)
    lw $a0, %lo(D_80051824)($a0)
    sll $v0, $s3, 16
    lw $a2, 0x0($a0)
    or $v0, $v0, $s4
    or $a2, $a2, $v1
    sw $a2, 0x0($a0)
    sw $s2, 0x0($a1)
    addiu $a1, $a1, 0x4
    sw $v0, 0x0($a1)
    lui $v1, %hi(D_8005180C)
    lw $v1, %lo(D_8005180C)($v1)
    nop
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L80041610
     addiu $a1, $a1, 0x4
.L800415FC:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800415FC
     nop
.L80041610:
    sw $s5, 0x0($a1)
    lw $v0, 0x0($a1)
    nop
    sw $v0, 0x10($sp)
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @library main 80041648 StRingStatus
.section .text.StRingStatus, "ax", @progbits
.globl StRingStatus
StRingStatus:
    lui $a2, %hi(D_8009F4E0)
    lw $a2, %lo(D_8009F4E0)($a2)
    sh $zero, 0x0($a0)
    lui $v0, %hi(D_8009BB98)
    lhu $v0, %lo(D_8009BB98)($v0)
    lui $v1, %hi(D_8009BBA0)
    lhu $v1, %lo(D_8009BBA0)($v1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    sll $v0, $v0, 16
    bgez $v0, .L800416FC
     nop
    addiu $a2, $a2, -0x1
    bltz $a2, .L800416B8
     ori $a3, $zero, 0x1
    lui $v1, %hi(D_8009BD24)
    lw $v1, %lo(D_8009BD24)($v1)
    sll $v0, $a2, 5
    addu $v0, $v0, $v1
.L80041698:
    addu $v1, $v0, $zero
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $a3, .L800416B8
     nop
    addiu $a2, $a2, -0x1
    bgez $a2, .L80041698
     addiu $v0, $v1, -0x20
.L800416B8:
    lhu $v0, 0x0($a1)
    addiu $a2, $a2, 0x1
    addu $v0, $v0, $a2
    j .L800416FC
     sh $v0, 0x0($a1)
.L800416CC:
    lui $v0, %hi(D_8009BD24)
    lw $v0, %lo(D_8009BD24)($v0)
    nop
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800416FC
     nop
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a0)
.L800416FC:
    addiu $a2, $a2, -0x1
    bgez $a2, .L800416CC
     sll $v1, $a2, 5
    jr $ra
     nop

# @library main 80041710 func_80041710
.section .text.func_80041710, "ax", @progbits
.globl func_80041710
func_80041710:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    andi $a0, $a0, 0xFF
    ori $v0, $zero, 0x1
    sw $ra, 0x28($sp)
    bne $a0, $v0, .L80041814
     sw $s0, 0x20($sp)
    lui $s0, %hi(D_80051884)
    addiu $s0, $s0, %lo(D_80051884)
    lw $v0, 0x0($s0)
    nop
    blez $v0, .L80041824
     nop
    lui $v1, %hi(D_80051880)
    lw $v1, %lo(D_80051880)($v1)
    ori $v0, $zero, 0x200
    bne $v1, $v0, .L80041798
     addiu $a0, $sp, 0x10
    jal CdGetSector
     ori $a1, $zero, 0x3
    jal CdPosToInt
     addiu $a0, $sp, 0x10
    lui $v1, %hi(D_80051890)
    lw $v1, %lo(D_80051890)($v1)
    nop
    beq $v0, $v1, .L80041798
     nop
    lui $a0, %hi(D_80010ACC)
    addiu $a0, $a0, %lo(D_80010ACC)
    jal puts
     nop
    addiu $v0, $zero, -0x1
    sw $v0, 0x0($s0)
.L80041798:
    lui $s0, %hi(D_80051878)
    addiu $s0, $s0, %lo(D_80051878)
    lw $a0, 0x0($s0)
    lui $a1, %hi(D_80051880)
    lw $a1, %lo(D_80051880)($a1)
    jal CdGetSector
     nop
    lui $v0, %hi(D_80051880)
    lw $v0, %lo(D_80051880)($v0)
    lw $v1, 0x0($s0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x0($s0)
    lui $v0, %hi(D_80051884)
    lw $v0, %lo(D_80051884)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80051884)
    sw $v0, %lo(D_80051884)($at)
    lui $v0, %hi(D_80051884)
    lw $v0, %lo(D_80051884)($v0)
    lui $v0, %hi(D_80051890)
    lw $v0, %lo(D_80051890)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80051890)
    sw $v0, %lo(D_80051890)($at)
    lui $v0, %hi(D_80051890)
    lw $v0, %lo(D_80051890)($v0)
    j .L80041824
     nop
.L80041814:
    lui $v1, %hi(D_80051884)
    addiu $v1, $v1, %lo(D_80051884)
    addiu $v0, $zero, -0x1
    sw $v0, 0x0($v1)
.L80041824:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_80051888)
    addiu $v1, $v1, %lo(D_80051888)
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051884)
    lw $v0, %lo(D_80051884)($v0)
    nop
    bgez $v0, .L80041854
     nop
    jal func_80041934
     ori $a0, $zero, 0x1
.L80041854:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8005188C)
    lw $v1, %lo(D_8005188C)($v1)
    nop
    addiu $v1, $v1, 0x4B0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80041880
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_80051884)
    sw $v0, %lo(D_80051884)($at)
.L80041880:
    lui $v0, %hi(D_80051884)
    lw $v0, %lo(D_80051884)($v0)
    nop
    beq $v0, $zero, .L800418B8
     nop
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8005188C)
    lw $v1, %lo(D_8005188C)($v1)
    nop
    addiu $v1, $v1, 0x4B0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L8004191C
     nop
.L800418B8:
    lui $a0, %hi(D_80051894)
    lw $a0, %lo(D_80051894)($a0)
    jal CdSyncCallback
     nop
    lui $a0, %hi(D_80051898)
    lw $a0, %lo(D_80051898)($a0)
    jal CdReadyCallback
     nop
    ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lui $v1, %hi(D_8005186C)
    lw $v1, %lo(D_8005186C)($v1)
    nop
    beq $v1, $zero, .L8004191C
     nop
    lui $v0, %hi(D_80051884)
    lw $v0, %lo(D_80051884)($v0)
    nop
    bne $v0, $zero, .L80041914
     ori $a0, $zero, 0x5
    ori $a0, $zero, 0x2
.L80041914:
    jalr $v1
     addu $a1, $s1, $zero
.L8004191C:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 80041934 func_80041934
.section .text.func_80041934, "ax", @progbits
.globl func_80041934
func_80041934:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    addu $a0, $zero, $zero
    sw $ra, 0x20($sp)
    jal CdSyncCallback
     sw $s0, 0x18($sp)
    jal CdReadyCallback
     addu $a0, $zero, $zero
    jal CdStatus
     nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800419C4
     nop
    jal VSync
     addiu $a0, $zero, -0x1
    andi $v0, $v0, 0x3F
    bne $v0, $zero, .L80041994
     ori $a0, $zero, 0x1
    lui $a0, %hi(D_80010AE4)
    addiu $a0, $a0, %lo(D_80010AE4)
    jal puts
     nop
    ori $a0, $zero, 0x1
.L80041994:
    jal CdControlF
     addu $a1, $zero, $zero
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8005188C)
    addiu $v1, $v1, %lo(D_8005188C)
    sw $v0, 0x0($v1)
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_80051884)
    sw $v0, %lo(D_80051884)($at)
    j .L80041AEC
     nop
.L800419C4:
    beq $s1, $zero, .L80041A24
     nop
    lui $a0, %hi(D_80010AFC)
    addiu $a0, $a0, %lo(D_80010AFC)
    jal puts
     nop
    ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    jal CdLastPos
     nop
    ori $a0, $zero, 0x2
    addu $a1, $v0, $zero
    jal CdControl
     addu $a2, $zero, $zero
    bne $v0, $zero, .L80041A24
     addiu $v1, $zero, -0x1
    lui $v0, %hi(D_80051884)
    addiu $v0, $v0, %lo(D_80051884)
    sw $v1, 0x0($v0)
    lw $v0, 0x0($v0)
    j .L80041AF4
     nop
.L80041A24:
    jal CdFlush
     nop
    lui $v0, %hi(D_8005187C)
    addiu $v0, $v0, %lo(D_8005187C)
    lw $s0, 0x0($v0)
    nop
    sb $s0, 0x10($sp)
    jal CdMode
     andi $s0, $s0, 0xFF
    bne $s0, $v0, .L80041A58
     ori $a0, $zero, 0xE
    beq $s1, $zero, .L80041A7C
     nop
.L80041A58:
    addiu $a1, $sp, 0x10
    jal CdControl
     addu $a2, $zero, $zero
    bne $v0, $zero, .L80041A7C
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_80051884)
    sw $v0, %lo(D_80051884)($at)
    j .L80041AEC
     nop
.L80041A7C:
    jal CdLastPos
     nop
    jal CdPosToInt
     addu $a0, $v0, $zero
    lui $a0, %hi(func_80041710)
    addiu $a0, $a0, %lo(func_80041710)
    lui $v1, %hi(D_80051890)
    addiu $v1, $v1, %lo(D_80051890)
    sw $v0, 0x0($v1)
    jal CdReadyCallback
     nop
    ori $a0, $zero, 0x6
    lui $v0, %hi(D_80051874)
    lw $v0, %lo(D_80051874)($v0)
    addu $a1, $zero, $zero
    lui $at, %hi(D_80051878)
    sw $v0, %lo(D_80051878)($at)
    jal CdControlF
     nop
    lui $v0, %hi(D_80051870)
    lw $v0, %lo(D_80051870)($v0)
    addiu $a0, $zero, -0x1
    lui $at, %hi(D_80051884)
    sw $v0, %lo(D_80051884)($at)
    jal VSync
     nop
    lui $at, %hi(D_80051888)
    sw $v0, %lo(D_80051888)($at)
.L80041AEC:
    lui $v0, %hi(D_80051884)
    lw $v0, %lo(D_80051884)($v0)
.L80041AF4:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80041B0C CdReadBreak
.section .text.CdReadBreak, "ax", @progbits
.globl CdReadBreak
CdReadBreak:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_80051884)
    addiu $v0, $v0, %lo(D_80051884)
    sw $ra, 0x10($sp)
    sw $zero, 0x0($v0)
    lui $a0, %hi(D_80051894)
    lw $a0, %lo(D_80051894)($a0)
    jal CdSyncCallback
     nop
    lui $a0, %hi(D_80051898)
    lw $a0, %lo(D_80051898)($a0)
    jal CdReadyCallback
     nop
    ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041B60 CdRead
.section .text.CdRead, "ax", @progbits
.globl CdRead
CdRead:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_8005187C)
    addiu $v0, $v0, %lo(D_8005187C)
    sw $ra, 0x10($sp)
    sw $a2, 0x0($v0)
    lw $v0, 0x0($v0)
    nop
    andi $v1, $v0, 0x30
    beq $v1, $zero, .L80041B9C
     addu $a3, $a0, $zero
    ori $v0, $zero, 0x20
    beq $v1, $v0, .L80041BB0
     ori $v0, $zero, 0x249
    j .L80041BC0
     ori $v0, $zero, 0x246
.L80041B9C:
    ori $v0, $zero, 0x200
    lui $at, %hi(D_80051880)
    sw $v0, %lo(D_80051880)($at)
    j .L80041BCC
     nop
.L80041BB0:
    lui $at, %hi(D_80051880)
    sw $v0, %lo(D_80051880)($at)
    j .L80041BCC
     nop
.L80041BC0:
    lui $v1, %hi(D_80051880)
    addiu $v1, $v1, %lo(D_80051880)
    sw $v0, 0x0($v1)
.L80041BCC:
    lui $v1, %hi(D_8005187C)
    addiu $v1, $v1, %lo(D_8005187C)
    lw $v0, 0x0($v1)
    addu $a0, $zero, $zero
    ori $v0, $v0, 0x20
    sw $v0, 0x0($v1)
    lui $at, %hi(D_80051874)
    sw $a1, %lo(D_80051874)($at)
    lui $at, %hi(D_80051870)
    sw $a3, %lo(D_80051870)($at)
    jal CdSyncCallback
     nop
    addu $a0, $zero, $zero
    lui $at, %hi(D_80051894)
    sw $v0, %lo(D_80051894)($at)
    jal CdReadyCallback
     nop
    addiu $a0, $zero, -0x1
    lui $at, %hi(D_80051898)
    sw $v0, %lo(D_80051898)($at)
    jal VSync
     nop
    lui $at, %hi(D_8005188C)
    sw $v0, %lo(D_8005188C)($at)
    jal CdStatus
     nop
    andi $v0, $v0, 0xE0
    beq $v0, $zero, .L80041C4C
     ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControlB
     addu $a2, $zero, $zero
.L80041C4C:
    jal func_80041934
     addu $a0, $zero, $zero
    slt $v0, $zero, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041C68 CdReadSync
.section .text.CdReadSync, "ax", @progbits
.globl CdReadSync
CdReadSync:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_8005188C)
    addiu $s1, $s1, %lo(D_8005188C)
    sw $ra, 0x20($sp)
    sw $s0, 0x10($sp)
.L80041C90:
    jal VSync
     addiu $a0, $zero, -0x1
    lw $v1, 0x0($s1)
    nop
    addiu $v1, $v1, 0x4B0
    slt $v1, $v1, $v0
    bne $v1, $zero, .L80041CF8
     addiu $s0, $zero, -0x1
    lw $v0, -0x8($s1)
    nop
    bltz $v0, .L80041CE0
     nop
    jal VSync
     addiu $a0, $zero, -0x1
    lw $v1, -0x4($s1)
    nop
    addiu $v1, $v1, 0x3C
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80041CF4
     nop
.L80041CE0:
    jal func_80041934
     ori $a0, $zero, 0x1
    lw $s0, -0x1C($s1)
    j .L80041CF8
     nop
.L80041CF4:
    lw $s0, -0x8($s1)
.L80041CF8:
    bne $s2, $zero, .L80041D08
     ori $a0, $zero, 0x1
    bgtz $s0, .L80041C90
     nop
.L80041D08:
    jal CdReady
     addu $a1, $s3, $zero
    addu $v0, $s0, $zero
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80041D34 CdReadCallback
.section .text.CdReadCallback, "ax", @progbits
.globl CdReadCallback
CdReadCallback:
    lui $v0, %hi(D_8005186C)
    lw $v0, %lo(D_8005186C)($v0)
    lui $at, %hi(D_8005186C)
    sw $a0, %lo(D_8005186C)($at)
    jr $ra
     nop

# @library main 80041D4C DecDCTReset
.section .text.DecDCTReset, "ax", @progbits
.globl DecDCTReset
DecDCTReset:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $s0, $zero, .L80041D68
     sw $ra, 0x14($sp)
    jal ResetCallback
     nop
.L80041D68:
    jal MDEC_rest
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041D84 DecDCTGetEnv
.section .text.DecDCTGetEnv, "ax", @progbits
.globl DecDCTGetEnv
DecDCTGetEnv:
    addu $a2, $a0, $zero
    lui $a1, %hi(D_800518A0)
    addiu $a1, $a1, %lo(D_800518A0)
    ori $v1, $zero, 0xF
    addiu $a3, $zero, -0x1
.L80041D98:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041D98
     addiu $a2, $a2, 0x4
    addiu $a2, $a0, 0x40
    lui $a1, %hi(D_800518E0)
    addiu $a1, $a1, %lo(D_800518E0)
    ori $v1, $zero, 0xF
    addiu $a3, $zero, -0x1
.L80041DC4:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041DC4
     addiu $a2, $a2, 0x4
    addiu $a2, $a0, 0x80
    lui $a1, %hi(D_80051924)
    addiu $a1, $a1, %lo(D_80051924)
    ori $v1, $zero, 0x1F
    addiu $a3, $zero, -0x1
.L80041DF0:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041DF0
     addiu $a2, $a2, 0x4
    jr $ra
     addu $v0, $a0, $zero

# @library main 80041E10 DecDCTPutEnv
.section .text.DecDCTPutEnv, "ax", @progbits
.globl DecDCTPutEnv
DecDCTPutEnv:
    lui $a2, %hi(D_800518A0)
    addiu $a2, $a2, %lo(D_800518A0)
    addu $a1, $a0, $zero
    ori $v1, $zero, 0xF
    addiu $a3, $zero, -0x1
.L80041E24:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041E24
     addiu $a2, $a2, 0x4
    lui $a2, %hi(D_800518E0)
    addiu $a2, $a2, %lo(D_800518E0)
    addiu $a1, $a0, 0x40
    ori $v1, $zero, 0xF
    addiu $a3, $zero, -0x1
.L80041E50:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041E50
     addiu $a2, $a2, 0x4
    jr $ra
     addu $v0, $a0, $zero

# @library main 80041E70 DecDCTBufSize
.section .text.DecDCTBufSize, "ax", @progbits
.globl DecDCTBufSize
DecDCTBufSize:
    lhu $v0, 0x0($a0)
    jr $ra
     nop

# @library main 80041E7C DecDCTin
.section .text.DecDCTin, "ax", @progbits
.globl DecDCTin
DecDCTin:
    addiu $sp, $sp, -0x18
    andi $v0, $a1, 0x1
    beq $v0, $zero, .L80041EA0
     sw $ra, 0x10($sp)
    lui $v1, 0xF7FF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    j .L80041EAC
     and $v0, $v0, $v1
.L80041EA0:
    lw $v0, 0x0($a0)
    lui $v1, 0x800
    or $v0, $v0, $v1
.L80041EAC:
    sw $v0, 0x0($a0)
    andi $v0, $a1, 0x2
    beq $v0, $zero, .L80041EC8
     lui $v1, 0x200
    lw $v0, 0x0($a0)
    j .L80041ED8
     or $v0, $v0, $v1
.L80041EC8:
    lui $v1, 0xFDFF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
.L80041ED8:
    sw $v0, 0x0($a0)
    lhu $a1, 0x0($a0)
    jal MDEC_in
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041EF8 DecDCTout
.section .text.DecDCTout, "ax", @progbits
.globl DecDCTout
DecDCTout:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MDEC_out
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041F18 DecDCTinSync
.section .text.DecDCTinSync, "ax", @progbits
.globl DecDCTinSync
DecDCTinSync:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MDEC_in_sync
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041F38 DecDCToutSync
.section .text.DecDCToutSync, "ax", @progbits
.globl DecDCToutSync
DecDCToutSync:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MDEC_out_sync
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041F58 DecDCTinCallback
.section .text.DecDCTinCallback, "ax", @progbits
.globl DecDCTinCallback
DecDCTinCallback:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    jal DMACallback
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041F7C DecDCToutCallback
.section .text.DecDCToutCallback, "ax", @progbits
.globl DecDCToutCallback
DecDCToutCallback:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    jal DMACallback
     ori $a0, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041FA0 MDEC_rest
.section .text.MDEC_rest, "ax", @progbits
.globl MDEC_rest
MDEC_rest:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    beq $a1, $zero, .L80041FC4
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    beq $a1, $v0, .L80042028
     lui $v0, 0x8000
    j .L80042080
     nop
.L80041FC4:
    lui $v1, %hi(D_800519D8)
    lw $v1, %lo(D_800519D8)($v1)
    lui $v0, 0x8000
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_800519AC)
    lw $v0, %lo(D_800519AC)($v0)
    lui $a0, %hi(D_8005189C)
    addiu $a0, $a0, %lo(D_8005189C)
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_800519B8)
    lw $v0, %lo(D_800519B8)($v0)
    ori $a1, $zero, 0x20
    sw $zero, 0x0($v0)
    lui $v1, %hi(D_800519D8)
    lw $v1, %lo(D_800519D8)($v1)
    lui $v0, 0x6000
    sw $v0, 0x0($v1)
    jal MDEC_in
     nop
    lui $a0, %hi(D_80051920)
    addiu $a0, $a0, %lo(D_80051920)
    jal MDEC_in
     ori $a1, $zero, 0x20
    j .L80042098
     nop
.L80042028:
    lui $v1, %hi(D_800519D8)
    lw $v1, %lo(D_800519D8)($v1)
    nop
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_800519AC)
    lw $v0, %lo(D_800519AC)($v0)
    nop
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_800519B8)
    lw $v0, %lo(D_800519B8)($v0)
    nop
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_800519B8)
    lw $v0, %lo(D_800519B8)($v0)
    lui $v1, %hi(D_800519D8)
    lw $v1, %lo(D_800519D8)($v1)
    lw $v0, 0x0($v0)
    nop
    lui $v0, 0x6000
    sw $v0, 0x0($v1)
    j .L80042098
     nop
.L80042080:
    lui $a0, %hi(D_80010B10)
    addiu $a0, $a0, %lo(D_80010B10)
    jal printf
     nop
    jal exit
     nop
.L80042098:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800420A8 MDEC_in
.section .text.MDEC_in, "ax", @progbits
.globl MDEC_in
MDEC_in:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    sw $ra, 0x18($sp)
    jal MDEC_in_sync
     addu $s0, $a1, $zero
    lui $v1, %hi(D_800519DC)
    lw $v1, %lo(D_800519DC)($v1)
    srl $s0, $s0, 5
    lw $v0, 0x0($v1)
    sll $s0, $s0, 16
    ori $v0, $v0, 0x88
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_800519A4)
    lw $v1, %lo(D_800519A4)($v1)
    addiu $v0, $s1, 0x4
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_800519A8)
    lw $v0, %lo(D_800519A8)($v0)
    ori $s0, $s0, 0x20
    sw $s0, 0x0($v0)
    lui $v1, %hi(D_800519D4)
    lw $v1, %lo(D_800519D4)($v1)
    lw $v0, 0x0($s1)
    lui $a0, 0x100
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_800519AC)
    lw $v0, %lo(D_800519AC)($v0)
    ori $a0, $a0, 0x201
    sw $a0, 0x0($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8004213C MDEC_out
.section .text.MDEC_out, "ax", @progbits
.globl MDEC_out
MDEC_out:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    sw $ra, 0x18($sp)
    jal MDEC_out_sync
     addu $s0, $a1, $zero
    lui $v1, %hi(D_800519DC)
    lw $v1, %lo(D_800519DC)($v1)
    nop
    lw $v0, 0x0($v1)
    srl $s0, $s0, 5
    ori $v0, $v0, 0x88
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_800519B8)
    lw $v0, %lo(D_800519B8)($v0)
    sll $s0, $s0, 16
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_800519B0)
    lw $v0, %lo(D_800519B0)($v0)
    ori $s0, $s0, 0x20
    sw $s1, 0x0($v0)
    lui $v0, %hi(D_800519B4)
    lw $v0, %lo(D_800519B4)($v0)
    lui $v1, 0x100
    sw $s0, 0x0($v0)
    lui $v0, %hi(D_800519B8)
    lw $v0, %lo(D_800519B8)($v0)
    ori $v1, $v1, 0x200
    sw $v1, 0x0($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800421CC MDEC_in_sync
.section .text.MDEC_in_sync, "ax", @progbits
.globl MDEC_in_sync
MDEC_in_sync:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(D_800519D8)
    lw $v1, %lo(D_800519D8)($v1)
    lui $v0, 0x10
    sw $ra, 0x18($sp)
    sw $v0, 0x10($sp)
    lw $v0, 0x0($v1)
    lui $v1, 0x2000
    and $v0, $v0, $v1
    beq $v0, $zero, .L80042254
     addu $v0, $zero, $zero
    addiu $a0, $zero, -0x1
.L800421FC:
    lw $v0, 0x10($sp)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
    nop
    bne $v0, $a0, .L80042234
     nop
    lui $a0, %hi(D_80010B2C)
    addiu $a0, $a0, %lo(D_80010B2C)
    jal func_800422FC
     nop
    j .L80042254
     addiu $v0, $zero, -0x1
.L80042234:
    lui $v0, %hi(D_800519D8)
    lw $v0, %lo(D_800519D8)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800421FC
     addu $v0, $zero, $zero
.L80042254:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80042264 MDEC_out_sync
.section .text.MDEC_out_sync, "ax", @progbits
.globl MDEC_out_sync
MDEC_out_sync:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(D_800519B8)
    lw $v1, %lo(D_800519B8)($v1)
    lui $v0, 0x10
    sw $ra, 0x18($sp)
    sw $v0, 0x10($sp)
    lw $v0, 0x0($v1)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L800422EC
     addu $v0, $zero, $zero
    addiu $a0, $zero, -0x1
.L80042294:
    lw $v0, 0x10($sp)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
    nop
    bne $v0, $a0, .L800422CC
     nop
    lui $a0, %hi(D_80010B3C)
    addiu $a0, $a0, %lo(D_80010B3C)
    jal func_800422FC
     nop
    j .L800422EC
     addiu $v0, $zero, -0x1
.L800422CC:
    lui $v0, %hi(D_800519B8)
    lw $v0, %lo(D_800519B8)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L80042294
     addu $v0, $zero, $zero
.L800422EC:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800422FC func_800422FC
.section .text.func_800422FC, "ax", @progbits
.globl func_800422FC
func_800422FC:
    addiu $sp, $sp, -0x28
    addu $a1, $a0, $zero
    lui $a0, %hi(D_80010BAC)
    addiu $a0, $a0, %lo(D_80010BAC)
    sw $ra, 0x24($sp)
    jal printf
     sw $s0, 0x20($sp)
    lui $a0, %hi(D_80010B4C)
    addiu $a0, $a0, %lo(D_80010B4C)
    lui $v0, %hi(D_800519D8)
    lw $v0, %lo(D_800519D8)($v0)
    lui $v1, %hi(D_800519AC)
    lw $v1, %lo(D_800519AC)($v1)
    lw $s0, 0x0($v0)
    lw $a1, 0x0($v1)
    lui $v0, %hi(D_800519B8)
    lw $v0, %lo(D_800519B8)($v0)
    lui $v1, %hi(D_800519A4)
    lw $v1, %lo(D_800519A4)($v1)
    srl $a1, $a1, 24
    lw $a2, 0x0($v0)
    lui $v0, %hi(D_800519B0)
    lw $v0, %lo(D_800519B0)($v0)
    andi $a1, $a1, 0x1
    lw $v0, 0x0($v0)
    srl $a2, $a2, 24
    sw $v0, 0x10($sp)
    lw $a3, 0x0($v1)
    jal printf
     andi $a2, $a2, 0x1
    lui $a0, %hi(D_80010B74)
    addiu $a0, $a0, %lo(D_80010B74)
    nor $a1, $zero, $s0
    srl $a1, $a1, 31
    srl $a2, $s0, 30
    andi $a2, $a2, 0x1
    srl $a3, $s0, 29
    andi $a3, $a3, 0x1
    srl $v0, $s0, 28
    andi $v0, $v0, 0x1
    sw $v0, 0x10($sp)
    srl $v0, $s0, 27
    andi $v0, $v0, 0x1
    sw $v0, 0x14($sp)
    srl $v0, $s0, 25
    andi $v0, $v0, 0x1
    srl $s0, $s0, 23
    andi $s0, $s0, 0x1
    sw $v0, 0x18($sp)
    jal printf
     sw $s0, 0x1C($sp)
    lui $v1, %hi(D_800519D8)
    lw $v1, %lo(D_800519D8)($v1)
    lui $v0, 0x8000
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_800519AC)
    lw $v0, %lo(D_800519AC)($v0)
    nop
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_800519B8)
    lw $v0, %lo(D_800519B8)($v0)
    nop
    sw $zero, 0x0($v0)
    addu $v0, $zero, $zero
    lui $v1, %hi(D_800519B8)
    lw $v1, %lo(D_800519B8)($v1)
    lui $a0, %hi(D_800519D8)
    lw $a0, %lo(D_800519D8)($a0)
    lw $v1, 0x0($v1)
    nop
    lui $v1, 0x6000
    sw $v1, 0x0($a0)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80042434 DecDCTvlcSize
.section .text.DecDCTvlcSize, "ax", @progbits
.globl DecDCTvlcSize
DecDCTvlcSize:
    lui $t0, %hi(D_80042430)
    addiu $t0, $t0, %lo(D_80042430)
    addi $at, $a0, -0x1
    blez $at, .L80042454
     lw $v0, 0x0($t0)
    sll $at, $a0, 1
    jr $ra
     sw $at, 0x0($t0)
.L80042454:
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    jr $ra
     sw $at, 0x0($t0)

# @library main 80042464 DecDCTvlc
.section .text.DecDCTvlc, "ax", @progbits
.globl DecDCTvlc
DecDCTvlc:
    lui $t0, %hi(D_80042430)
    addiu $t0, $t0, %lo(D_80042430)
    lui $a2, %hi(D_800521E0)
    addiu $a2, $a2, %lo(D_800521E0)
    lui $a3, %hi(D_800621E0)
    addiu $a3, $a3, %lo(D_800621E0)
    bne $a0, $zero, .L800424BC
     lw $t1, 0x0($t0)
    lui $t0, %hi(D_800427A4)
    addiu $t0, $t0, %lo(D_800427A4)
    lw $a0, 0x0($t0)
    lw $a1, 0x4($t0)
    lw $v0, 0x8($t0)
    lw $v1, 0xC($t0)
    lw $t4, 0x10($t0)
    lw $t5, 0x14($t0)
    lw $t7, 0x1C($t0)
    lw $t8, 0x20($t0)
    lw $t9, 0x24($t0)
    add $t1, $t1, $t1
    bgez $zero, .L80042634
     add $t6, $a1, $t1
.L800424BC:
    add $t5, $zero, $zero
    add $t7, $zero, $zero
    add $t8, $zero, $zero
    add $t9, $zero, $zero
    add $t1, $t1, $t1
    add $t6, $a1, $t1
    lhu $t0, 0x0($a0)
    lhu $t1, 0x2($a0)
    lhu $t4, 0x4($a0)
    lhu $t2, 0x6($a0)
    lhu $v0, 0x8($a0)
    lhu $v1, 0xA($a0)
    addi $t2, $t2, -0x3
    bltz $t2, .L800424FC
     sll $t4, $t4, 10
    addi $t5, $zero, 0x1
.L800424FC:
    addi $a0, $a0, 0xC
    sll $v0, $v0, 16
    or $v0, $v0, $v1
    move $v1, $zero
    sh $t0, 0x0($a1)
    sh $t1, 0x2($a1)
    addi $a1, $a1, 0x2
.L80042518:
    beq $t5, $zero, .L800425F0
     srl $t0, $v0, 22
    xori $at, $t0, 0x3FF
    beq $at, $zero, .L8004273C
     addi $a1, $a1, 0x2
    addi $at, $t5, -0x3
    bltz $at, .L8004253C
     addi $at, $a2, -0x400
    addi $at, $at, -0x400
.L8004253C:
    srl $t0, $v0, 24
    sll $t0, $t0, 2
    add $t0, $t0, $at
    lhu $t1, 0x0($t0)
    lhu $t2, 0x2($t0)
    and $t0, $zero, $zero
    beq $t2, $zero, .L80042580
     sllv $v0, $v0, $t1
    addi $at, $zero, 0x20
    sub $at, $at, $t2
    srlv $t0, $v0, $at
    bltz $v0, .L8004257C
     sllv $v0, $v0, $t2
    addi $t3, $zero, -0x1
    srlv $t3, $t3, $at
    sub $t0, $t0, $t3
.L8004257C:
    add $v1, $v1, $t2
.L80042580:
    add $v1, $v1, $t1
    andi $at, $v1, 0x10
    beq $at, $zero, .L800425A0
     andi $v1, $v1, 0xF
    lhu $t1, 0x0($a0)
    addi $a0, $a0, 0x2
    sllv $t1, $t1, $v1
    or $v0, $v0, $t1
.L800425A0:
    addi $at, $t5, -0x2
    bgtz $at, .L800425C8
     add $t1, $t9, $t0
    beq $at, $zero, .L800425C0
     add $t1, $t8, $t0
    add $t1, $t7, $t0
    bgez $zero, .L800425CC
     add $t7, $t7, $t0
.L800425C0:
    bgez $zero, .L800425CC
     add $t8, $t8, $t0
.L800425C8:
    add $t9, $t9, $t0
.L800425CC:
    sll $t1, $t1, 2
    andi $t1, $t1, 0x3FF
    or $t1, $t4, $t1
    addi $t5, $t5, 0x1
    addi $at, $t5, -0x7
    bne $at, $zero, .L80042628
     sh $t1, 0x0($a1)
    bgez $zero, .L80042628
     addi $t5, $t5, -0x6
.L800425F0:
    xori $at, $t0, 0x1FF
    beq $at, $zero, .L8004273C
     addi $a1, $a1, 0x2
    sll $v0, $v0, 10
    addi $v1, $v1, 0xA
    andi $at, $v1, 0x10
    beq $at, $zero, .L80042620
     andi $v1, $v1, 0xF
    lhu $t1, 0x0($a0)
    addi $a0, $a0, 0x2
    sllv $t1, $t1, $v1
    or $v0, $v0, $t1
.L80042620:
    or $t0, $t4, $t0
    sh $t0, 0x0($a1)
.L80042628:
    subu $at, $a1, $t6
    bgez $at, .L80042770
     addi $a1, $a1, 0x2
.L80042634:
    srl $t0, $v0, 19
    sll $t0, $t0, 3
    add $t0, $t0, $a2
    lw $t1, 0x0($t0)
    nop
    bne $t1, $zero, .L80042690
     andi $at, $t1, 0xFF
    sll $v0, $v0, 8
    addi $v1, $v1, 0x8
    andi $at, $v1, 0x10
    beq $at, $zero, .L80042674
     andi $v1, $v1, 0xF
    lhu $t0, 0x0($a0)
    addi $a0, $a0, 0x2
    sllv $t0, $t0, $v1
    or $v0, $v0, $t0
.L80042674:
    srl $t0, $v0, 23
    sll $t0, $t0, 2
    add $t0, $t0, $a3
    lw $t1, 0x0($t0)
    add $t3, $zero, $zero
    bgez $zero, .L80042694
     andi $at, $t1, 0xFF
.L80042690:
    lw $t3, 0x4($t0)
.L80042694:
    sllv $v0, $v0, $at
    add $v1, $v1, $at
    andi $at, $v1, 0x10
    beq $at, $zero, .L800426B8
     andi $v1, $v1, 0xF
    lhu $t0, 0x0($a0)
    addi $a0, $a0, 0x2
    sllv $t0, $t0, $v1
    or $v0, $v0, $t0
.L800426B8:
    srl $t1, $t1, 16
    xori $at, $t1, 0x7C1F
    beq $at, $zero, .L80042718
     xori $at, $t1, 0xFE00
    beq $at, $zero, .L80042518
     sh $t1, 0x0($a1)
    beq $t3, $zero, .L80042634
     addi $a1, $a1, 0x2
    andi $t2, $t3, 0xFFFF
    xori $at, $t2, 0x7C1F
    beq $at, $zero, .L80042718
     xori $at, $t2, 0xFE00
    beq $at, $zero, .L80042518
     sh $t2, 0x0($a1)
    srl $t2, $t3, 16
    beq $t2, $zero, .L80042634
     addi $a1, $a1, 0x2
    xori $at, $t2, 0x7C1F
    beq $at, $zero, .L80042718
     xori $at, $t2, 0xFE00
    beq $at, $zero, .L80042518
     sh $t2, 0x0($a1)
    bgez $zero, .L80042634
     addi $a1, $a1, 0x2
.L80042718:
    srl $t0, $v0, 16
    sh $t0, 0x0($a1)
    addi $a1, $a1, 0x2
    lhu $t0, 0x0($a0)
    addi $a0, $a0, 0x2
    sll $v0, $v0, 16
    sllv $t0, $t0, $v1
    bgez $zero, .L80042634
     or $v0, $v0, $t0
.L8004273C:
    ori $t0, $zero, 0xFE00
    addi $v0, $zero, 0x40
.L80042744:
    sh $t0, 0x0($a1)
    addi $a1, $a1, 0x2
    bne $v0, $zero, .L80042744
     addi $v0, $v0, -0x1
    mfc0 $t1, $12
    nop
    lui $at, 0x2
    or $t1, $t1, $at
    mtc0 $t1, $12
    jr $ra
     add $v0, $zero, $zero
.L80042770:
    lui $t0, %hi(D_800427A4)
    addiu $t0, $t0, %lo(D_800427A4)
    sw $a0, 0x0($t0)
    sw $a1, 0x4($t0)
    sw $v0, 0x8($t0)
    sw $v1, 0xC($t0)
    sw $t4, 0x10($t0)
    sw $t5, 0x14($t0)
    sw $t7, 0x1C($t0)
    sw $t8, 0x20($t0)
    sw $t9, 0x24($t0)
    jr $ra
     addi $v0, $zero, 0x1

# @library main 800427C8 InitHeap
.section .text.InitHeap, "ax", @progbits
.globl InitHeap
InitHeap:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x39

# @library main 800427D8 FlushCache
.section .text.FlushCache, "ax", @progbits
.globl FlushCache
FlushCache:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x44

# @library main 800427EC func_800427EC
.section .text.func_800427EC, "ax", @progbits
.globl func_800427EC
func_800427EC:
    jr $t2
     addiu $t1, $zero, 0x70

# @library main 800427F8 _96_remove
.section .text._96_remove, "ax", @progbits
.globl _96_remove
_96_remove:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x72

# @library main 80042808 SetMem
.section .text.SetMem, "ax", @progbits
.globl SetMem
SetMem:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x9F

# @library main 8004281C func_8004281C
.section .text.func_8004281C, "ax", @progbits
.globl func_8004281C
func_8004281C:
    jr $t2
     addiu $t1, $zero, 0xA1

# @library main 80042828 DeliverEvent
.section .text.DeliverEvent, "ax", @progbits
.globl DeliverEvent
DeliverEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x7

# @library main 80042838 OpenEvent
.section .text.OpenEvent, "ax", @progbits
.globl OpenEvent
OpenEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x8

# @library main 80042848 CloseEvent
.section .text.CloseEvent, "ax", @progbits
.globl CloseEvent
CloseEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x9

# @library main 80042858 WaitEvent
.section .text.WaitEvent, "ax", @progbits
.globl WaitEvent
WaitEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0xA

# @library main 8004286C func_8004286C
.section .text.func_8004286C, "ax", @progbits
.globl func_8004286C
func_8004286C:
    jr $t2
     addiu $t1, $zero, 0xB

# @library main 80042878 EnableEvent
.section .text.EnableEvent, "ax", @progbits
.globl EnableEvent
EnableEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0xC

# @library main 80042888 DisableEvent
.section .text.DisableEvent, "ax", @progbits
.globl DisableEvent
DisableEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0xD

# @library main 80042898 InitPAD
.section .text.InitPAD, "ax", @progbits
.globl InitPAD
InitPAD:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x12

# @library main 800428A8 StartPAD
.section .text.StartPAD, "ax", @progbits
.globl StartPAD
StartPAD:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x13

# @library main 800428B8 StopPAD
.section .text.StopPAD, "ax", @progbits
.globl StopPAD
StopPAD:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x14

# @library main 800428C8 PAD_init
.section .text.PAD_init, "ax", @progbits
.globl PAD_init
PAD_init:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x15

# @library main 800428D8 PAD_dr
.section .text.PAD_dr, "ax", @progbits
.globl PAD_dr
PAD_dr:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x16

# @library main 800428E8 ReturnFromException
.section .text.ReturnFromException, "ax", @progbits
.globl ReturnFromException
ReturnFromException:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x17

# @library main 800428F8 ResetEntryInt
.section .text.ResetEntryInt, "ax", @progbits
.globl ResetEntryInt
ResetEntryInt:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x18

# @library main 80042908 HookEntryInt
.section .text.HookEntryInt, "ax", @progbits
.globl HookEntryInt
HookEntryInt:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x19

# @library main 80042918 UnDeliverEvent
.section .text.UnDeliverEvent, "ax", @progbits
.globl UnDeliverEvent
UnDeliverEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x20

# @library main 80042928 EnterCriticalSection
.section .text.EnterCriticalSection, "ax", @progbits
.globl EnterCriticalSection
EnterCriticalSection:
    addiu $a0, $zero, 0x1
    syscall
    jr $ra
     nop

# @library main 80042938 ExitCriticalSection
.section .text.ExitCriticalSection, "ax", @progbits
.globl ExitCriticalSection
ExitCriticalSection:
    addiu $a0, $zero, 0x2
    syscall
    jr $ra
     nop

# @library main 80042948 SetSp
.section .text.SetSp, "ax", @progbits
.globl SetSp
SetSp:
    addu $v0, $sp, $zero
    jr $ra
     addu $sp, $a0, $zero

# @library main 8004295C func_8004295C
.section .text.func_8004295C, "ax", @progbits
.globl func_8004295C
func_8004295C:
    jr $t2
     addiu $t1, $zero, 0x32

# @library main 8004296C func_8004296C
.section .text.func_8004296C, "ax", @progbits
.globl func_8004296C
func_8004296C:
    jr $t2
     addiu $t1, $zero, 0x34

# @library main 8004297C func_8004297C
.section .text.func_8004297C, "ax", @progbits
.globl func_8004297C
func_8004297C:
    jr $t2
     addiu $t1, $zero, 0x35

# @library main 8004298C func_8004298C
.section .text.func_8004298C, "ax", @progbits
.globl func_8004298C
func_8004298C:
    jr $t2
     addiu $t1, $zero, 0x36

# @library main 8004299C func_8004299C
.section .text.func_8004299C, "ax", @progbits
.globl func_8004299C
func_8004299C:
    jr $t2
     addiu $t1, $zero, 0x41

# @library main 800429AC func_800429AC
.section .text.func_800429AC, "ax", @progbits
.globl func_800429AC
func_800429AC:
    jr $t2
     addiu $t1, $zero, 0x42

# @library main 800429BC func_800429BC
.section .text.func_800429BC, "ax", @progbits
.globl func_800429BC
func_800429BC:
    jr $t2
     addiu $t1, $zero, 0x43

# @library main 800429CC func_800429CC
.section .text.func_800429CC, "ax", @progbits
.globl func_800429CC
func_800429CC:
    jr $t2
     addiu $t1, $zero, 0x45

# @library main 800429D8 ChangeClearPAD
.section .text.ChangeClearPAD, "ax", @progbits
.globl ChangeClearPAD
ChangeClearPAD:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x5B

# @library main 800429E8 ChangeClearRCnt
.section .text.ChangeClearRCnt, "ax", @progbits
.globl ChangeClearRCnt
ChangeClearRCnt:
    addiu $t2, $zero, 0xC0
    jr $t2
     addiu $t1, $zero, 0xA

# @library main 800429F8 SetRCnt
.section .text.SetRCnt, "ax", @progbits
.globl SetRCnt
SetRCnt:
    andi $t0, $a0, 0xFFFF
    slti $v0, $t0, 0x3
    bne $v0, $zero, .L80042A10
     ori $a3, $zero, 0x48
    j .L80042A90
     addu $v0, $zero, $zero
.L80042A10:
    lui $v0, %hi(D_800629E4)
    lw $v0, %lo(D_800629E4)($v0)
    sll $v1, $t0, 4
    addu $v1, $v1, $v0
    sltiu $v0, $t0, 0x2
    sh $zero, 0x4($v1)
    sh $a1, 0x8($v1)
    beq $v0, $zero, .L80042A50
     andi $v0, $a2, 0x10
    beq $v0, $zero, .L80042A40
     andi $v0, $a2, 0x1
    ori $a3, $zero, 0x49
.L80042A40:
    bne $v0, $zero, .L80042A6C
     andi $v0, $a2, 0x1000
    j .L80042A6C
     ori $a3, $a3, 0x100
.L80042A50:
    ori $v0, $zero, 0x2
    bne $t0, $v0, .L80042A6C
     andi $v0, $a2, 0x1000
    andi $v0, $a2, 0x1
    bne $v0, $zero, .L80042A6C
     andi $v0, $a2, 0x1000
    ori $a3, $zero, 0x248
.L80042A6C:
    beq $v0, $zero, .L80042A78
     sll $v1, $t0, 4
    ori $a3, $a3, 0x10
.L80042A78:
    ori $v0, $zero, 0x1
    lui $a0, %hi(D_800629E4)
    lw $a0, %lo(D_800629E4)($a0)
    nop
    addu $v1, $v1, $a0
    sh $a3, 0x4($v1)
.L80042A90:
    jr $ra
     nop

# @library main 80042A98 GetRCnt
.section .text.GetRCnt, "ax", @progbits
.globl GetRCnt
GetRCnt:
    andi $v1, $a0, 0xFFFF
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L80042AC4
     sll $v1, $v1, 4
    lui $v0, %hi(D_800629E4)
    lw $v0, %lo(D_800629E4)($v0)
    nop
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    j .L80042AC8
     nop
.L80042AC4:
    addu $v0, $zero, $zero
.L80042AC8:
    jr $ra
     nop

# @library main 80042AD0 StartRCnt
.section .text.StartRCnt, "ax", @progbits
.globl StartRCnt
StartRCnt:
    andi $v0, $a0, 0xFFFF
    sll $a0, $v0, 2
    lui $a1, %hi(D_800629E0)
    lw $a1, %lo(D_800629E0)($a1)
    lui $at, %hi(D_800629E8)
    addu $at, $at, $a0
    lw $a0, %lo(D_800629E8)($at)
    lw $v1, 0x4($a1)
    slti $v0, $v0, 0x3
    or $v1, $v1, $a0
    sw $v1, 0x4($a1)
    jr $ra
     nop

# @library main 80042B04 StopRCnt
.section .text.StopRCnt, "ax", @progbits
.globl StopRCnt
StopRCnt:
    andi $a0, $a0, 0xFFFF
    sll $a0, $a0, 2
    lui $a1, %hi(D_800629E0)
    lw $a1, %lo(D_800629E0)($a1)
    lui $at, %hi(D_800629E8)
    addu $at, $at, $a0
    lw $v0, %lo(D_800629E8)($at)
    lw $v1, 0x4($a1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    sw $v0, 0x4($a1)
    jr $ra
     ori $v0, $zero, 0x1

# @library main 80042B38 ResetRCnt
.section .text.ResetRCnt, "ax", @progbits
.globl ResetRCnt
ResetRCnt:
    andi $v1, $a0, 0xFFFF
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L80042B64
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_800629E4)
    lw $a0, %lo(D_800629E4)($a0)
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sh $zero, 0x0($v1)
    j .L80042B68
     nop
.L80042B64:
    addu $v0, $zero, $zero
.L80042B68:
    jr $ra
     nop

# @library main 80042B70 exit
.section .text.exit, "ax", @progbits
.globl exit
exit:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x38

# @library main 80042B80 puts
.section .text.puts, "ax", @progbits
.globl puts
puts:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x3F

# @library main 80042B90 setjmp
.section .text.setjmp, "ax", @progbits
.globl setjmp
setjmp:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x13

# @library main 80042BA0 strcmp
.section .text.strcmp, "ax", @progbits
.globl strcmp
strcmp:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x17

# @library main 80042BB0 strncmp
.section .text.strncmp, "ax", @progbits
.globl strncmp
strncmp:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x18

# @library main 80042BC4 func_80042BC4
.section .text.func_80042BC4, "ax", @progbits
.globl func_80042BC4
func_80042BC4:
    jr $t2
     addiu $t1, $zero, 0x27

# @library main 80042BD0 memcpy
.section .text.memcpy, "ax", @progbits
.globl memcpy
memcpy:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x2A

# @library main 80042BE4 func_80042BE4
.section .text.func_80042BE4, "ax", @progbits
.globl func_80042BE4
func_80042BE4:
    jr $t2
     addiu $t1, $zero, 0x2F

# @library main 80042BF4 func_80042BF4
.section .text.func_80042BF4, "ax", @progbits
.globl func_80042BF4
func_80042BF4:
    jr $t2
     addiu $t1, $zero, 0x30

# @library main 80042C00 printf
.section .text.printf, "ax", @progbits
.globl printf
printf:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x3F

# @library main 80042C10 sprintf
.section .text.sprintf, "ax", @progbits
.globl sprintf
sprintf:
    sw $a1, 0x4($sp)
    sw $a2, 0x8($sp)
    sw $a3, 0xC($sp)
    addiu $sp, $sp, -0x248
    sw $s3, 0x234($sp)
    addu $s3, $a0, $zero
    addiu $v0, $sp, 0x250
    sw $ra, 0x244($sp)
    sw $s6, 0x240($sp)
    sw $s5, 0x23C($sp)
    sw $s4, 0x238($sp)
    sw $s2, 0x230($sp)
    sw $s1, 0x22C($sp)
    sw $s0, 0x228($sp)
    sw $a1, 0x24C($sp)
    sw $v0, 0x220($sp)
    lbu $a1, 0x0($a1)
    nop
    beq $a1, $zero, .L80043434
     addu $s2, $zero, $zero
    ori $s6, $zero, 0x2D
    ori $s5, $zero, 0x2B
    ori $s4, $zero, 0x20
    ori $v0, $zero, 0x25
.L80042C70:
    bne $a1, $v0, .L80043374
     addu $v0, $s3, $s2
    lui $a1, %hi(D_800629F8)
    addiu $a1, $a1, %lo(D_800629F8)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x210($sp)
    sw $v1, 0x214($sp)
    sw $a0, 0x218($sp)
    ori $a2, $zero, 0x23
    ori $v1, $zero, 0x30
.L80042CA0:
    lw $a0, 0x24C($sp)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($a0)
    nop
    bne $a1, $s6, .L80042CD4
     nop
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x1
    j .L80042CA0
     sw $v0, 0x210($sp)
.L80042CD4:
    bne $a1, $s5, .L80042CF0
     nop
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x2
    j .L80042CA0
     sw $v0, 0x210($sp)
.L80042CF0:
    bne $a1, $s4, .L80042D00
     nop
    j .L80042CA0
     sb $a1, 0x211($sp)
.L80042D00:
    bne $a1, $a2, .L80042D1C
     nop
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x4
    j .L80042CA0
     sw $v0, 0x210($sp)
.L80042D1C:
    bne $a1, $v1, .L80042D38
     ori $v0, $zero, 0x2A
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x8
    j .L80042CA0
     sw $v0, 0x210($sp)
.L80042D38:
    bne $a1, $v0, .L80042DC4
     addiu $v0, $a1, -0x30
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $v0, 0x0($v1)
    nop
    bgez $v0, .L80042D74
     sw $v0, 0x214($sp)
    lw $v1, 0x210($sp)
    subu $v0, $zero, $v0
    sw $v0, 0x214($sp)
    ori $v1, $v1, 0x1
    sw $v1, 0x210($sp)
.L80042D74:
    addiu $v0, $a0, 0x2
    sw $v0, 0x24C($sp)
    lbu $a1, 0x2($a0)
    j .L80042DD0
     ori $v0, $zero, 0x2E
.L80042D88:
    lw $v1, 0x214($sp)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x30
    addu $v0, $v0, $a1
    sw $v0, 0x214($sp)
    lw $v1, 0x24C($sp)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($v1)
    nop
    addiu $v0, $a1, -0x30
.L80042DC4:
    sltiu $v0, $v0, 0xA
    bne $v0, $zero, .L80042D88
     ori $v0, $zero, 0x2E
.L80042DD0:
    bne $a1, $v0, .L80042E90
     nop
    lw $a0, 0x24C($sp)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($a0)
    ori $v0, $zero, 0x2A
    bne $a1, $v0, .L80042E64
     addiu $v0, $a1, -0x30
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $v0, 0x0($v1)
    nop
    sw $v0, 0x218($sp)
    addiu $v0, $a0, 0x2
    sw $v0, 0x24C($sp)
    lbu $a1, 0x2($a0)
    j .L80042E70
     nop
.L80042E28:
    lw $v1, 0x218($sp)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v0, $v0, -0x30
    addu $v0, $v0, $a1
    sw $v0, 0x218($sp)
    lw $v1, 0x24C($sp)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($v1)
    nop
    addiu $v0, $a1, -0x30
.L80042E64:
    sltiu $v0, $v0, 0xA
    bne $v0, $zero, .L80042E28
     nop
.L80042E70:
    lw $v0, 0x218($sp)
    nop
    bltz $v0, .L80042E90
     nop
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x10
    sw $v0, 0x210($sp)
.L80042E90:
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L80042EB0
     addiu $s1, $sp, 0x210
    addiu $v0, $zero, -0x9
    and $v0, $v1, $v0
    sw $v0, 0x210($sp)
.L80042EB0:
    addiu $v1, $a1, -0x4C
.L80042EB4:
    sltiu $v0, $v1, 0x2D
    beq $v0, $zero, .L80043368
     sll $v0, $v1, 2
    lui $at, %hi(D_80010BE4)
    addu $at, $at, $v0
    lw $v0, %lo(D_80010BE4)($at)
    nop
    jr $v0
     nop
.L80042ED8:
    lw $v0, 0x210($sp)
    j .L80042EFC
     ori $v0, $v0, 0x20
.L80042EE4:
    lw $v0, 0x210($sp)
    j .L80042EFC
     ori $v0, $v0, 0x40
.L80042EF0:
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x80
.L80042EFC:
    sw $v0, 0x210($sp)
    lw $v1, 0x24C($sp)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($v1)
    j .L80042EB4
     addiu $v1, $a1, -0x4C
.L80042F1C:
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $a0, 0x0($v1)
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L80042F48
     sll $v0, $a0, 16
    sra $a0, $v0, 16
.L80042F48:
    bgez $a0, .L80042F5C
     andi $v0, $v1, 0x2
    subu $a0, $zero, $a0
    j .L80042F98
     sb $s6, 0x211($sp)
.L80042F5C:
    beq $v0, $zero, .L80042F98
     nop
    j .L80042F98
     sb $s5, 0x211($sp)
.L80042F6C:
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $a0, 0x0($v1)
    lw $v0, 0x210($sp)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L80042F98
     sb $zero, 0x211($sp)
    andi $a0, $a0, 0xFFFF
.L80042F98:
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L80042FE4
     andi $v0, $v1, 0x8
    beq $v0, $zero, .L80042FD0
     nop
    lw $v1, 0x214($sp)
    lbu $v0, 0x211($sp)
    nop
    beq $v0, $zero, .L80042FD0
     sw $v1, 0x218($sp)
    addiu $v0, $v1, -0x1
    sw $v0, 0x218($sp)
.L80042FD0:
    lw $v0, 0x218($sp)
    nop
    bgtz $v0, .L80042FE4
     ori $v0, $zero, 0x1
    sw $v0, 0x218($sp)
.L80042FE4:
    beq $a0, $zero, .L80043028
     addu $s0, $zero, $zero
    lui $a1, 0xCCCC
    ori $a1, $a1, 0xCCCD
.L80042FF4:
    multu $a0, $a1
    addiu $s1, $s1, -0x1
    addiu $s0, $s0, 0x1
    mfhi $v1
    srl $v1, $v1, 3
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $a0, $v0
    addiu $v0, $v0, 0x30
    addu $a0, $v1, $zero
    bne $a0, $zero, .L80042FF4
     sb $v0, 0x0($s1)
.L80043028:
    lw $v0, 0x218($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L80043060
     nop
    ori $v1, $zero, 0x30
    addiu $s1, $s1, -0x1
.L80043044:
    sb $v1, 0x0($s1)
    lw $v0, 0x218($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L80043044
     addiu $s1, $s1, -0x1
    addiu $s1, $s1, 0x1
.L80043060:
    lbu $v0, 0x211($sp)
    nop
    beq $v0, $zero, .L80043380
     nop
    addiu $s1, $s1, -0x1
    lbu $v0, 0x211($sp)
    addiu $s0, $s0, 0x1
    j .L80043380
     sb $v0, 0x0($s1)
.L80043084:
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $a0, 0x0($v1)
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800430B0
     andi $v0, $v1, 0x10
    andi $a0, $a0, 0xFFFF
.L800430B0:
    bne $v0, $zero, .L800430E0
     andi $v0, $v1, 0x8
    beq $v0, $zero, .L800430CC
     nop
    lw $v0, 0x214($sp)
    nop
    sw $v0, 0x218($sp)
.L800430CC:
    lw $v0, 0x218($sp)
    nop
    bgtz $v0, .L800430E0
     ori $v0, $zero, 0x1
    sw $v0, 0x218($sp)
.L800430E0:
    beq $a0, $zero, .L80043104
     addu $s0, $zero, $zero
.L800430E8:
    addiu $s1, $s1, -0x1
    andi $v0, $a0, 0x7
    addiu $v0, $v0, 0x30
    sb $v0, 0x0($s1)
    srl $a0, $a0, 3
    bne $a0, $zero, .L800430E8
     addiu $s0, $s0, 0x1
.L80043104:
    lw $v0, 0x210($sp)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L8004313C
     nop
    beq $s0, $zero, .L8004313C
     ori $v0, $zero, 0x30
    lbu $v1, 0x0($s1)
    nop
    beq $v1, $v0, .L8004313C
     ori $v0, $zero, 0x30
    addiu $s1, $s1, -0x1
    sb $v0, 0x0($s1)
    addiu $s0, $s0, 0x1
.L8004313C:
    lw $v0, 0x218($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L80043380
     ori $v1, $zero, 0x30
    addiu $s1, $s1, -0x1
.L80043154:
    sb $v1, 0x0($s1)
    lw $v0, 0x218($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L80043154
     addiu $s1, $s1, -0x1
    j .L80043380
     addiu $s1, $s1, 0x1
.L80043174:
    lw $v1, 0x210($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x218($sp)
    ori $v1, $v1, 0x50
    sw $v1, 0x210($sp)
.L80043188:
    lui $a3, %hi(D_80010BBC)
    addiu $a3, $a3, %lo(D_80010BBC)
    j .L800431A0
     nop
.L80043198:
    lui $a3, %hi(D_80010BD0)
    addiu $a3, $a3, %lo(D_80010BD0)
.L800431A0:
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $a0, 0x0($v1)
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L800431CC
     andi $v0, $v1, 0x10
    andi $a0, $a0, 0xFFFF
.L800431CC:
    bne $v0, $zero, .L80043204
     andi $v0, $v1, 0x8
    beq $v0, $zero, .L800431F0
     andi $v0, $v1, 0x4
    lw $a2, 0x214($sp)
    beq $v0, $zero, .L800431F0
     sw $a2, 0x218($sp)
    addiu $v0, $a2, -0x2
    sw $v0, 0x218($sp)
.L800431F0:
    lw $v0, 0x218($sp)
    nop
    bgtz $v0, .L80043204
     ori $v0, $zero, 0x1
    sw $v0, 0x218($sp)
.L80043204:
    beq $a0, $zero, .L8004322C
     addu $s0, $zero, $zero
.L8004320C:
    addiu $s1, $s1, -0x1
    andi $v0, $a0, 0xF
    srl $a0, $a0, 4
    addu $v0, $a3, $v0
    lbu $v0, 0x0($v0)
    addiu $s0, $s0, 0x1
    bne $a0, $zero, .L8004320C
     sb $v0, 0x0($s1)
.L8004322C:
    lw $v0, 0x218($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L80043264
     nop
    ori $v1, $zero, 0x30
    addiu $s1, $s1, -0x1
.L80043248:
    sb $v1, 0x0($s1)
    lw $v0, 0x218($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L80043248
     addiu $s1, $s1, -0x1
    addiu $s1, $s1, 0x1
.L80043264:
    lw $v0, 0x210($sp)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80043380
     ori $v0, $zero, 0x30
    addiu $s1, $s1, -0x1
    sb $a1, 0x0($s1)
    addiu $s1, $s1, -0x1
    addiu $s0, $s0, 0x2
    j .L80043380
     sb $v0, 0x0($s1)
.L80043290:
    lw $v0, 0x220($sp)
    addiu $s1, $s1, -0x1
    addiu $v1, $v0, 0x4
    sw $v1, 0x220($sp)
    lbu $v0, 0x0($v0)
    ori $s0, $zero, 0x1
    j .L80043380
     sb $v0, 0x0($s1)
.L800432B0:
    lw $v0, 0x220($sp)
    nop
    addiu $v1, $v0, 0x4
    sw $v1, 0x220($sp)
    lw $v1, 0x210($sp)
    lw $s1, 0x0($v0)
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L800432FC
     andi $v0, $v1, 0x10
    lbu $s0, 0x0($s1)
    beq $v0, $zero, .L80043380
     addiu $s1, $s1, 0x1
    lw $v1, 0x218($sp)
    nop
    slt $v0, $v1, $s0
    beq $v0, $zero, .L80043380
     nop
    j .L80043380
     addu $s0, $v1, $zero
.L800432FC:
    bne $v0, $zero, .L80043314
     addu $a0, $s1, $zero
    jal strlen
     addu $a0, $s1, $zero
    j .L80043380
     addu $s0, $v0, $zero
.L80043314:
    lw $a2, 0x218($sp)
    jal memchr
     addu $a1, $zero, $zero
    bne $v0, $zero, .L80043380
     subu $s0, $v0, $s1
    lw $s0, 0x218($sp)
    j .L80043380
     nop
.L80043334:
    lw $v0, 0x220($sp)
    nop
    addiu $v1, $v0, 0x4
    sw $v1, 0x220($sp)
    lw $v1, 0x210($sp)
    lw $s1, 0x0($v0)
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L80043360
     nop
    j .L80043414
     sh $s2, 0x0($s1)
.L80043360:
    j .L80043414
     sw $s2, 0x0($s1)
.L80043368:
    ori $v0, $zero, 0x25
    bne $a1, $v0, .L80043434
     addu $v0, $s3, $s2
.L80043374:
    sb $a1, 0x0($v0)
    j .L80043414
     addiu $s2, $s2, 0x1
.L80043380:
    lw $v0, 0x214($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800433D4
     addu $a0, $s3, $s2
    lw $v0, 0x210($sp)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800433D8
     addu $a1, $s1, $zero
    addu $v1, $s2, $s3
.L800433AC:
    sb $s4, 0x0($v1)
    addiu $v1, $v1, 0x1
    lw $v0, 0x214($sp)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x214($sp)
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800433AC
     addiu $s2, $s2, 0x1
    addu $a0, $s3, $s2
.L800433D4:
    addu $a1, $s1, $zero
.L800433D8:
    jal memmove
     addu $a2, $s0, $zero
    lw $v0, 0x214($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L80043414
     addu $s2, $s2, $s0
    addu $v1, $s2, $s3
.L800433F8:
    sb $s4, 0x0($v1)
    addiu $v1, $v1, 0x1
    lw $v0, 0x214($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800433F8
     addiu $s2, $s2, 0x1
.L80043414:
    lw $v1, 0x24C($sp)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($v1)
    nop
    bne $a1, $zero, .L80042C70
     ori $v0, $zero, 0x25
.L80043434:
    addu $v0, $s3, $s2
    sb $zero, 0x0($v0)
    addu $v0, $s2, $zero
    lw $ra, 0x244($sp)
    lw $s6, 0x240($sp)
    lw $s5, 0x23C($sp)
    lw $s4, 0x238($sp)
    lw $s3, 0x234($sp)
    lw $s2, 0x230($sp)
    lw $s1, 0x22C($sp)
    lw $s0, 0x228($sp)
    addiu $sp, $sp, 0x248
    jr $ra
     nop

# @table main 80010BE4 D_80010BE4
.section .rodata.D_80010BE4, "a", @progbits
.globl D_80010BE4
D_80010BE4:
    .word .L80042EF0
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043188
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80043290
    .word .L80042F1C
    .word .L80043368
    .word .L80043368
    .word .L80043368
    .word .L80042ED8
    .word .L80042F1C
    .word .L80043368
    .word .L80043368
    .word .L80042EE4
    .word .L80043368
    .word .L80043334
    .word .L80043084
    .word .L80043174
    .word .L80043368
    .word .L80043368
    .word .L800432B0
    .word .L80043368
    .word .L80042F6C
    .word .L80043368
    .word .L80043368
    .word .L80043198

# @library main 8004346C strlen
.section .text.strlen, "ax", @progbits
.globl strlen
strlen:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x1B

# @library main 8004347C memchr
.section .text.memchr, "ax", @progbits
.globl memchr
memchr:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x2E

# @library main 8004348C memmove
.section .text.memmove, "ax", @progbits
.globl memmove
memmove:
    sltu $v0, $a0, $a1
    bne $v0, $zero, .L800434CC
     addu $v0, $a2, $zero
    blez $v0, .L800434F0
     addiu $a2, $a2, -0x1
    addu $a3, $a2, $a0
    addu $a1, $a2, $a1
.L800434A8:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, -0x1
    addu $v1, $a2, $zero
    addiu $a2, $a2, -0x1
    sb $v0, 0x0($a3)
    bgtz $v1, .L800434A8
     addiu $a3, $a3, -0x1
    j .L800434F0
     nop
.L800434CC:
    blez $v0, .L800434F0
     addiu $a2, $a2, -0x1
.L800434D4:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addu $v1, $a2, $zero
    addiu $a2, $a2, -0x1
    sb $v0, 0x0($a0)
    bgtz $v1, .L800434D4
     addiu $a0, $a0, 0x1
.L800434F0:
    jr $ra
     addu $v0, $a0, $zero

# @library main 800434F8 LoadTPage
.section .text.LoadTPage, "ax", @progbits
.globl LoadTPage
LoadTPage:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    lw $s3, 0x40($sp)
    lw $v1, 0x44($sp)
    lw $v0, 0x48($sp)
    addu $t0, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    sw $s2, 0x20($sp)
    addu $s2, $a2, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a3, $zero
    sw $ra, 0x28($sp)
    sh $s1, 0x10($sp)
    sh $v0, 0x16($sp)
    ori $v0, $zero, 0x1
    beq $s0, $v0, .L80043588
     sh $s3, 0x12($sp)
    slti $v0, $s0, 0x2
    beq $v0, $zero, .L8004355C
     nop
    beq $s0, $zero, .L80043570
     addiu $a0, $sp, 0x10
    j .L800435A4
     nop
.L8004355C:
    ori $v0, $zero, 0x2
    beq $s0, $v0, .L8004359C
     addiu $a0, $sp, 0x10
    j .L800435A4
     nop
.L80043570:
    bgez $v1, .L8004357C
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L8004357C:
    sra $v0, $v0, 2
    j .L800435A0
     sh $v0, 0x14($sp)
.L80043588:
    srl $v0, $v1, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    j .L800435A0
     sh $v0, 0x14($sp)
.L8004359C:
    sh $v1, 0x14($sp)
.L800435A0:
    addiu $a0, $sp, 0x10
.L800435A4:
    jal LoadImage
     addu $a1, $t0, $zero
    addu $a0, $s0, $zero
    addu $a1, $s2, $zero
    addu $a2, $s1, $zero
    jal GetTPage
     addu $a3, $s3, $zero
    andi $v0, $v0, 0xFFFF
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 800435E4 LoadClut
.section .text.LoadClut, "ax", @progbits
.globl LoadClut
LoadClut:
    addiu $sp, $sp, -0x28
    addu $v0, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a2, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $v0, $zero
    ori $v0, $zero, 0x100
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x1
    sw $ra, 0x20($sp)
    sh $s0, 0x10($sp)
    sh $s1, 0x12($sp)
    jal LoadImage
     sh $v0, 0x16($sp)
    addu $a0, $s0, $zero
    jal GetClut
     addu $a1, $s1, $zero
    andi $v0, $v0, 0xFFFF
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 8004364C SetDefDrawEnv
.section .text.SetDefDrawEnv, "ax", @progbits
.globl SetDefDrawEnv
SetDefDrawEnv:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lw $s3, 0x38($sp)
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s0, 0x10($sp)
    sw $ra, 0x24($sp)
    jal GetVideoMode
     addu $s0, $a3, $zero
    ori $v0, $zero, 0x1
    sh $s1, 0x0($s4)
    sh $s2, 0x2($s4)
    sh $s0, 0x4($s4)
    sh $zero, 0xC($s4)
    sh $zero, 0xE($s4)
    sh $zero, 0x10($s4)
    sh $zero, 0x12($s4)
    sb $zero, 0x19($s4)
    sb $zero, 0x1A($s4)
    sb $zero, 0x1B($s4)
    sb $v0, 0x16($s4)
    sb $zero, 0x17($s4)
    sh $s1, 0x8($s4)
    sh $s2, 0xA($s4)
    jal GetGraphType
     sh $s3, 0x6($s4)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800436DC
     addu $v0, $s4, $zero
    jal GetGraphType
     nop
    addu $v0, $s4, $zero
.L800436DC:
    ori $v1, $zero, 0xA
    sh $v1, 0x14($v0)
    sb $zero, 0x18($v0)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 8004370C SetDefDispEnv
.section .text.SetDefDispEnv, "ax", @progbits
.globl SetDefDispEnv
SetDefDispEnv:
    lw $v1, 0x10($sp)
    addu $v0, $a0, $zero
    sh $a1, 0x0($v0)
    sh $a2, 0x2($v0)
    sh $a3, 0x4($v0)
    sh $zero, 0x8($v0)
    sh $zero, 0xA($v0)
    sh $zero, 0xC($v0)
    sh $zero, 0xE($v0)
    sb $zero, 0x11($v0)
    sb $zero, 0x10($v0)
    sb $zero, 0x13($v0)
    sb $zero, 0x12($v0)
    jr $ra
     sh $v1, 0x6($v0)

# @library main 80043748 SetVideoMode
.section .text.SetVideoMode, "ax", @progbits
.globl SetVideoMode
SetVideoMode:
    lui $v0, %hi(D_80062A04)
    lw $v0, %lo(D_80062A04)($v0)
    lui $at, %hi(D_80062A04)
    sw $a0, %lo(D_80062A04)($at)
    jr $ra
     nop

# @library main 80043760 GetVideoMode
.section .text.GetVideoMode, "ax", @progbits
.globl GetVideoMode
GetVideoMode:
    lui $v0, %hi(D_80062A04)
    lw $v0, %lo(D_80062A04)($v0)
    jr $ra
     nop

# @library main 80043770 ResetGraph
.section .text.ResetGraph, "ax", @progbits
.globl ResetGraph
ResetGraph:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    andi $v0, $s1, 0x7
    sw $ra, 0x18($sp)
    bne $v0, $zero, .L80043864
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_80010CCC)
    addiu $a0, $a0, %lo(D_80010CCC)
    lui $a1, %hi(D_80062A08)
    addiu $a1, $a1, %lo(D_80062A08)
    lui $s0, %hi(D_80062A50)
    addiu $s0, $s0, %lo(D_80062A50)
    jal printf
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    jal func_80046368
     ori $a2, $zero, 0x80
    jal ResetCallback
     nop
    lui $v0, 0xFF
    lui $a0, %hi(D_80062A48)
    lw $a0, %lo(D_80062A48)($a0)
    ori $v0, $v0, 0xFFFF
    jal GPU_cw
     and $a0, $a0, $v0
    jal _reset
     addu $a0, $s1, $zero
    addiu $a0, $s0, 0x10
    sb $v0, 0x0($s0)
    lbu $v0, 0x0($s0)
    ori $v1, $zero, 0x1
    lui $at, %hi(D_80062A51)
    sb $v1, %lo(D_80062A51)($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_80062AD0)
    addiu $at, $at, %lo(D_80062AD0)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lbu $v0, 0x0($s0)
    addiu $a1, $zero, -0x1
    sll $v0, $v0, 2
    lui $at, %hi(D_80062A54)
    sh $v1, %lo(D_80062A54)($at)
    lui $at, %hi(D_80062AE4)
    addiu $at, $at, %lo(D_80062AE4)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80062A56)
    sh $v0, %lo(D_80062A56)($at)
    jal func_80046368
     ori $a2, $zero, 0x5C
    addiu $a0, $s0, 0x6C
    addiu $a1, $zero, -0x1
    jal func_80046368
     ori $a2, $zero, 0x14
    lbu $v0, 0x0($s0)
    j .L800438B4
     nop
.L80043864:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043898
     nop
    lui $a0, %hi(D_80010CEC)
    addiu $a0, $a0, %lo(D_80010CEC)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
.L80043898:
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    nop
    lw $v0, 0x34($v0)
    nop
    jalr $v0
     ori $a0, $zero, 0x1
.L800438B4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800438CC SetGraphReverse
.section .text.SetGraphReverse, "ax", @progbits
.globl SetGraphReverse
SetGraphReverse:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_80062A53)
    addiu $s0, $s0, %lo(D_80062A53)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    lbu $s2, 0x0($s0)
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L8004391C
     addu $s1, $a0, $zero
    lui $a0, %hi(D_80010D00)
    addiu $a0, $a0, %lo(D_80010D00)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
.L8004391C:
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    sb $s1, 0x0($s0)
    lw $v0, 0x28($v0)
    nop
    jalr $v0
     ori $a0, $zero, 0x8
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L80043954
     addu $a0, $v0, $zero
    lui $v0, 0x800
    j .L80043958
     ori $v0, $v0, 0x80
.L80043954:
    lui $v0, 0x800
.L80043958:
    or $a0, $a0, $v0
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    nop
    lw $v0, 0x10($v0)
    nop
    jalr $v0
     nop
    lui $v1, %hi(D_80062A50)
    lbu $v1, %lo(D_80062A50)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L800439C4
     addu $v0, $s2, $zero
    lui $a0, 0x2000
    lui $v0, %hi(D_80062A53)
    lbu $v0, %lo(D_80062A53)($v0)
    lui $v1, %hi(D_80062A48)
    lw $v1, %lo(D_80062A48)($v1)
    beq $v0, $zero, .L800439B0
     ori $a0, $a0, 0x504
    lui $a0, 0x2000
    ori $a0, $a0, 0x501
.L800439B0:
    lw $v0, 0x10($v1)
    nop
    jalr $v0
     nop
    addu $v0, $s2, $zero
.L800439C4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800439E0 SetGraphDebug
.section .text.SetGraphDebug, "ax", @progbits
.globl SetGraphDebug
SetGraphDebug:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_80062A52)
    addiu $v1, $v1, %lo(D_80062A52)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $s0, 0x0($v1)
    sb $a0, 0x0($v1)
    andi $a0, $a0, 0xFF
    beq $a0, $zero, .L80043A38
     addu $v0, $s0, $zero
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    lbu $a1, 0x0($v1)
    lui $a2, %hi(D_80062A50)
    lbu $a2, %lo(D_80062A50)($a2)
    lui $a3, %hi(D_80062A53)
    lbu $a3, %lo(D_80062A53)($a3)
    lui $a0, %hi(D_80010D18)
    addiu $a0, $a0, %lo(D_80010D18)
    jalr $v0
     nop
    addu $v0, $s0, $zero
.L80043A38:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80043A4C SetGraphQueue
.section .text.SetGraphQueue, "ax", @progbits
.globl SetGraphQueue
SetGraphQueue:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_80062A51)
    addiu $s1, $s1, %lo(D_80062A51)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    lbu $s2, 0x0($s1)
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043A9C
     addu $s0, $a0, $zero
    lui $a0, %hi(D_80010D44)
    addiu $a0, $a0, %lo(D_80010D44)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80043A9C:
    lbu $v0, 0x0($s1)
    nop
    beq $s0, $v0, .L80043ADC
     addu $v0, $s2, $zero
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    nop
    lw $v0, 0x34($v0)
    nop
    jalr $v0
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x2
    addu $a1, $zero, $zero
    jal DMACallback
     sb $s0, 0x0($s1)
    addu $v0, $s2, $zero
.L80043ADC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043AF8 GetGraphType
.section .text.GetGraphType, "ax", @progbits
.globl GetGraphType
GetGraphType:
    lui $v0, %hi(D_80062A50)
    lbu $v0, %lo(D_80062A50)($v0)
    jr $ra
     nop

# @library main 80043B08 GetGraphDebug
.section .text.GetGraphDebug, "ax", @progbits
.globl GetGraphDebug
GetGraphDebug:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    jr $ra
     nop

# @library main 80043B18 DrawSyncCallback
.section .text.DrawSyncCallback, "ax", @progbits
.globl DrawSyncCallback
DrawSyncCallback:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043B50
     sw $ra, 0x14($sp)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    lui $a0, %hi(D_80010D58)
    addiu $a0, $a0, %lo(D_80010D58)
    jalr $v0
     addu $a1, $s0, $zero
.L80043B50:
    lui $v0, %hi(D_80062A5C)
    lw $v0, %lo(D_80062A5C)($v0)
    lui $at, %hi(D_80062A5C)
    sw $s0, %lo(D_80062A5C)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80043B74 SetDispMask
.section .text.SetDispMask, "ax", @progbits
.globl SetDispMask
SetDispMask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_80062A52)
    addiu $s1, $s1, %lo(D_80062A52)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x0($s1)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043BBC
     addu $s0, $a0, $zero
    lui $a0, %hi(D_80010D74)
    addiu $a0, $a0, %lo(D_80010D74)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80043BBC:
    bne $s0, $zero, .L80043BD0
     addiu $a0, $s1, 0x6A
    addiu $a1, $zero, -0x1
    jal func_80046368
     ori $a2, $zero, 0x14
.L80043BD0:
    lui $a0, 0x300
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    beq $s0, $zero, .L80043BE8
     ori $a0, $a0, 0x1
    lui $a0, 0x300
.L80043BE8:
    lw $v0, 0x10($v0)
    nop
    jalr $v0
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043C10 DrawSync
.section .text.DrawSync, "ax", @progbits
.globl DrawSync
DrawSync:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043C4C
     sw $ra, 0x14($sp)
    lui $a0, %hi(D_80010D88)
    addiu $a0, $a0, %lo(D_80010D88)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80043C4C:
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    nop
    lw $v0, 0x3C($v0)
    nop
    jalr $v0
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80043C7C checkRECT
.section .text.checkRECT, "ax", @progbits
.globl checkRECT
checkRECT:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    lui $v1, %hi(D_80062A52)
    lbu $v1, %lo(D_80062A52)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L80043CB4
     sw $ra, 0x1C($sp)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80043D4C
     nop
    j .L80043D90
     nop
.L80043CB4:
    lh $a1, 0x4($s0)
    lui $v1, %hi(D_80062A54)
    lh $v1, %lo(D_80062A54)($v1)
    nop
    slt $v0, $v1, $a1
    bne $v0, $zero, .L80043D3C
     nop
    lh $a3, 0x0($s0)
    nop
    addu $v0, $a1, $a3
    slt $v0, $v1, $v0
    bne $v0, $zero, .L80043D3C
     nop
    lh $v1, 0x2($s0)
    lui $a0, %hi(D_80062A56)
    lh $a0, %lo(D_80062A56)($a0)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L80043D3C
     nop
    lh $a2, 0x6($s0)
    nop
    addu $v0, $v1, $a2
    slt $v0, $a0, $v0
    bne $v0, $zero, .L80043D3C
     nop
    blez $a1, .L80043D3C
     nop
    bltz $a3, .L80043D3C
     nop
    bltz $v1, .L80043D3C
     nop
    bgtz $a2, .L80043D90
     nop
.L80043D3C:
    lui $a0, %hi(D_80010D9C)
    addiu $a0, $a0, %lo(D_80010D9C)
    j .L80043D54
     nop
.L80043D4C:
    lui $a0, %hi(D_80010DBC)
    addiu $a0, $a0, %lo(D_80010DBC)
.L80043D54:
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $t0, $zero
    lh $a1, 0x0($s0)
    lh $a2, 0x2($s0)
    lh $a3, 0x4($s0)
    lh $v0, 0x6($s0)
    lui $v1, %hi(D_80062A4C)
    lw $v1, %lo(D_80062A4C)($v1)
    lui $a0, %hi(D_80010DA8)
    addiu $a0, $a0, %lo(D_80010DA8)
    jalr $v1
     sw $v0, 0x10($sp)
.L80043D90:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043DA4 ClearImage
.section .text.ClearImage, "ax", @progbits
.globl ClearImage
ClearImage:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    lui $a0, %hi(D_80010DC0)
    addiu $a0, $a0, %lo(D_80010DC0)
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    addu $a1, $s3, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sw $s0, 0x10($sp)
    sw $ra, 0x20($sp)
    jal checkRECT
     addu $s0, $a3, $zero
    addu $a1, $s3, $zero
    andi $s0, $s0, 0xFF
    sll $s0, $s0, 16
    andi $s1, $s1, 0xFF
    sll $s1, $s1, 8
    or $s0, $s0, $s1
    andi $s2, $s2, 0xFF
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    ori $a2, $zero, 0x8
    lw $a0, 0xC($v0)
    lw $v0, 0x8($v0)
    nop
    jalr $v0
     or $a3, $s0, $s2
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80043E38 LoadImage
.section .text.LoadImage, "ax", @progbits
.globl LoadImage
LoadImage:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(D_80010DCC)
    addiu $a0, $a0, %lo(D_80010DCC)
    sw $ra, 0x18($sp)
    jal checkRECT
     addu $a1, $s0, $zero
    addu $a1, $s0, $zero
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    ori $a2, $zero, 0x8
    lw $a0, 0x20($v0)
    lw $v0, 0x8($v0)
    nop
    jalr $v0
     addu $a3, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043E9C StoreImage
.section .text.StoreImage, "ax", @progbits
.globl StoreImage
StoreImage:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(D_80010DD8)
    addiu $a0, $a0, %lo(D_80010DD8)
    sw $ra, 0x18($sp)
    jal checkRECT
     addu $a1, $s0, $zero
    addu $a1, $s0, $zero
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    ori $a2, $zero, 0x8
    lw $a0, 0x1C($v0)
    lw $v0, 0x8($v0)
    nop
    jalr $v0
     addu $a3, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043F00 MoveImage
.section .text.MoveImage, "ax", @progbits
.globl MoveImage
MoveImage:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    lui $a0, %hi(D_80010DE4)
    addiu $a0, $a0, %lo(D_80010DE4)
    sw $ra, 0x1C($sp)
    jal checkRECT
     addu $a1, $s0, $zero
    lh $v0, 0x4($s0)
    nop
    beq $v0, $zero, .L80043FA8
     addiu $v0, $zero, -0x1
    lh $v0, 0x6($s0)
    nop
    bne $v0, $zero, .L80043F58
     sll $v0, $s1, 16
    j .L80043FA8
     addiu $v0, $zero, -0x1
.L80043F58:
    andi $v1, $s2, 0xFFFF
    or $v0, $v0, $v1
    lui $a1, %hi(D_80062B00)
    addiu $a1, $a1, %lo(D_80062B00)
    lw $a0, 0x0($s0)
    lui $v1, %hi(D_80062A48)
    lw $v1, %lo(D_80062A48)($v1)
    ori $a2, $zero, 0x14
    lui $at, %hi(D_80062B04)
    sw $v0, %lo(D_80062B04)($at)
    sw $a0, 0x0($a1)
    lw $v0, 0x4($s0)
    addu $a3, $zero, $zero
    lui $at, %hi(D_80062B08)
    sw $v0, %lo(D_80062B08)($at)
    lw $a0, 0x18($v1)
    lw $v0, 0x8($v1)
    nop
    jalr $v0
     addiu $a1, $a1, -0x8
.L80043FA8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043FC4 ClearOTag
.section .text.ClearOTag, "ax", @progbits
.globl ClearOTag
ClearOTag:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044008
     sw $ra, 0x18($sp)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    lui $a0, %hi(D_80010DF0)
    addiu $a0, $a0, %lo(D_80010DF0)
    addu $a1, $s0, $zero
    jalr $v0
     addu $a2, $s1, $zero
.L80044008:
    addiu $s1, $s1, -0x1
    beq $s1, $zero, .L8004404C
     lui $v1, 0xFF
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a2, 0xFF00
.L80044020:
    addiu $s1, $s1, -0x1
    addiu $a0, $s0, 0x4
    sb $zero, 0x3($s0)
    lw $v0, 0x0($s0)
    and $v1, $a0, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x0($s0)
    bne $s1, $zero, .L80044020
     addu $s0, $a0, $zero
    lui $v1, 0xFF
.L8004404C:
    ori $v1, $v1, 0xFFFF
    lui $v0, %hi(D_80062B0C)
    addiu $v0, $v0, %lo(D_80062B0C)
    and $v0, $v0, $v1
    sw $v0, 0x0($s0)
    addu $v0, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8004407C ClearOTagR
.section .text.ClearOTagR, "ax", @progbits
.globl ClearOTagR
ClearOTagR:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800440C4
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_80010E08)
    addiu $a0, $a0, %lo(D_80010E08)
    addu $a1, $s0, $zero
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a2, $s1, $zero
.L800440C4:
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    addu $a0, $s0, $zero
    lw $v0, 0x2C($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    addu $v0, $s0, $zero
    lui $v1, %hi(D_80062B0C)
    addiu $v1, $v1, %lo(D_80062B0C)
    and $v1, $v1, $a0
    sw $v1, 0x0($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80044114 DrawPrim
.section .text.DrawPrim, "ax", @progbits
.globl DrawPrim
DrawPrim:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x3C($v0)
    lbu $s1, 0x3($s0)
    jalr $v0
     addu $a0, $zero, $zero
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    addiu $a0, $s0, 0x4
    lw $v0, 0x14($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80044174 DrawOTag
.section .text.DrawOTag, "ax", @progbits
.globl DrawOTag
DrawOTag:
    lui $v0, %hi(D_80062A52)
    lbu $v0, %lo(D_80062A52)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800441B0
     sw $ra, 0x14($sp)
    lui $a0, %hi(D_80010E20)
    addiu $a0, $a0, %lo(D_80010E20)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L800441B0:
    addu $a1, $s0, $zero
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    addu $a2, $zero, $zero
    lw $a0, 0x18($v0)
    lw $v0, 0x8($v0)
    nop
    jalr $v0
     addu $a3, $zero, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800441E8 PutDrawEnv
.section .text.PutDrawEnv, "ax", @progbits
.globl PutDrawEnv
PutDrawEnv:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(D_80062A52)
    addiu $s2, $s2, %lo(D_80062A52)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x0($s2)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044234
     addu $s1, $a0, $zero
    lui $a0, %hi(D_80010E34)
    addiu $a0, $a0, %lo(D_80010E34)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
.L80044234:
    addiu $s0, $s1, 0x1C
    addu $a0, $s0, $zero
    jal SetDrawEnv
     addu $a1, $s1, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x40
    lw $v0, 0x1C($s1)
    lui $v1, %hi(D_80062A48)
    lw $v1, %lo(D_80062A48)($v1)
    or $v0, $v0, $a0
    sw $v0, 0x1C($s1)
    lw $a0, 0x18($v1)
    lw $v0, 0x8($v1)
    nop
    jalr $v0
     addu $a3, $zero, $zero
    addiu $a0, $s2, 0xE
    addu $a1, $s1, $zero
    jal memcpy
     ori $a2, $zero, 0x5C
    addu $v0, $s1, $zero
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800442AC GetDrawEnv
.section .text.GetDrawEnv, "ax", @progbits
.globl GetDrawEnv
GetDrawEnv:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a1, %hi(D_80062A60)
    addiu $a1, $a1, %lo(D_80062A60)
    sw $ra, 0x14($sp)
    jal memcpy
     ori $a2, $zero, 0x5C
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800442E4 PutDispEnv
.section .text.PutDispEnv, "ax", @progbits
.globl PutDispEnv
PutDispEnv:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v0, %hi(D_80062A52)
    addiu $v0, $v0, %lo(D_80062A52)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v0, 0x0($v0)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044338
     lui $s2, 0x800
    lui $a0, %hi(D_80010E4C)
    addiu $a0, $a0, %lo(D_80010E4C)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80044338:
    lui $v0, %hi(D_80062A50)
    lbu $v0, %lo(D_80062A50)($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L80044378
     nop
    jal get_dx
     addu $a0, $s0, $zero
    lhu $v1, 0x2($s0)
    andi $v0, $v0, 0xFFF
    andi $v1, $v1, 0xFFF
    sll $v1, $v1, 12
    or $v1, $v1, $v0
    j .L80044394
     lui $v0, 0x500
.L80044378:
    lhu $v0, 0x2($s0)
    lhu $v1, 0x0($s0)
    andi $v0, $v0, 0x3FF
    sll $v0, $v0, 10
    andi $v1, $v1, 0x3FF
    or $v0, $v0, $v1
    lui $v1, 0x500
.L80044394:
    or $a0, $v0, $v1
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    nop
    lw $v0, 0x10($v0)
    nop
    jalr $v0
     nop
    lui $v1, %hi(D_80062AC4)
    lw $v1, %lo(D_80062AC4)($v1)
    lw $v0, 0x8($s0)
    nop
    bne $v1, $v0, .L800443E4
     nop
    lui $v1, %hi(D_80062AC8)
    lw $v1, %lo(D_80062AC8)($v1)
    lw $v0, 0xC($s0)
    nop
    beq $v1, $v0, .L800445A0
     nop
.L800443E4:
    jal GetVideoMode
     nop
    lh $v1, 0x8($s0)
    sb $v0, 0x12($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $a1, $v0, 0x260
    lbu $v0, 0x12($s0)
    lh $a0, 0xA($s0)
    bne $v0, $zero, .L80044418
     addiu $s1, $a0, 0x13
    addiu $s1, $a0, 0x10
.L80044418:
    lh $v1, 0xC($s0)
    nop
    beq $v1, $zero, .L80044438
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    j .L8004443C
     addu $a2, $a1, $v0
.L80044438:
    addiu $a2, $a1, 0xA00
.L8004443C:
    lh $v0, 0xE($s0)
    nop
    bne $v0, $zero, .L80044450
     addu $s3, $s1, $v0
    addiu $s3, $s1, 0xF0
.L80044450:
    slti $v0, $a1, 0x1F4
    bne $v0, $zero, .L80044470
     ori $a0, $zero, 0x1F4
    addu $a0, $a1, $zero
    slti $v0, $a0, 0xCDB
    bne $v0, $zero, .L80044474
     addu $a1, $a0, $zero
    ori $a0, $zero, 0xCDA
.L80044470:
    addu $a1, $a0, $zero
.L80044474:
    addiu $v1, $a1, 0x50
    slt $v0, $a2, $v1
    bne $v0, $zero, .L80044490
     slti $v0, $a2, 0xCDB
    bne $v0, $zero, .L80044490
     addu $v1, $a2, $zero
    ori $v1, $zero, 0xCDA
.L80044490:
    bltz $s1, .L800444E4
     addu $a2, $v1, $zero
    lbu $v0, 0x12($s0)
    nop
    beq $v0, $zero, .L800444B8
     slti $v0, $s1, 0x137
    beq $v0, $zero, .L800444C4
     nop
    j .L800444E8
     addu $a0, $s1, $zero
.L800444B8:
    slti $v0, $s1, 0xFF
    bne $v0, $zero, .L800444DC
     nop
.L800444C4:
    lbu $v0, 0x12($s0)
    nop
    beq $v0, $zero, .L800444E8
     ori $a0, $zero, 0xFE
    j .L800444E8
     ori $a0, $zero, 0x136
.L800444DC:
    j .L800444E8
     addu $a0, $s1, $zero
.L800444E4:
    addu $a0, $zero, $zero
.L800444E8:
    addu $s1, $a0, $zero
    addiu $v1, $s1, 0x1
    slt $v0, $s3, $v1
    bne $v0, $zero, .L80044544
     nop
    lbu $v0, 0x12($s0)
    nop
    beq $v0, $zero, .L8004451C
     slti $v0, $s3, 0x139
    beq $v0, $zero, .L80044528
     nop
    j .L80044544
     addu $v1, $s3, $zero
.L8004451C:
    slti $v0, $s3, 0x101
    bne $v0, $zero, .L80044540
     nop
.L80044528:
    lbu $v0, 0x12($s0)
    nop
    beq $v0, $zero, .L80044544
     ori $v1, $zero, 0x100
    j .L80044544
     ori $v1, $zero, 0x138
.L80044540:
    addu $v1, $s3, $zero
.L80044544:
    addu $s3, $v1, $zero
    andi $v0, $a2, 0xFFF
    sll $v0, $v0, 12
    andi $a0, $a1, 0xFFF
    lui $v1, 0x600
    lui $a1, %hi(D_80062A48)
    lw $a1, %lo(D_80062A48)($a1)
    or $a0, $a0, $v1
    lw $v1, 0x10($a1)
    nop
    jalr $v1
     or $a0, $v0, $a0
    andi $v0, $s3, 0x3FF
    sll $v0, $v0, 10
    andi $a0, $s1, 0x3FF
    lui $v1, 0x700
    lui $a1, %hi(D_80062A48)
    lw $a1, %lo(D_80062A48)($a1)
    or $a0, $a0, $v1
    lw $v1, 0x10($a1)
    nop
    jalr $v1
     or $a0, $v0, $a0
.L800445A0:
    lui $v1, %hi(D_80062ACC)
    lw $v1, %lo(D_80062ACC)($v1)
    lw $v0, 0x10($s0)
    nop
    bne $v1, $v0, .L800445E8
     nop
    lui $v1, %hi(D_80062ABC)
    lw $v1, %lo(D_80062ABC)($v1)
    lw $v0, 0x0($s0)
    nop
    bne $v1, $v0, .L800445E8
     nop
    lui $v1, %hi(D_80062AC0)
    lw $v1, %lo(D_80062AC0)($v1)
    lw $v0, 0x4($s0)
    nop
    beq $v1, $v0, .L800446D0
     nop
.L800445E8:
    jal GetVideoMode
     nop
    sb $v0, 0x12($s0)
    lbu $v1, 0x12($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80044608
     nop
    ori $s2, $s2, 0x8
.L80044608:
    lbu $v0, 0x11($s0)
    nop
    beq $v0, $zero, .L8004461C
     nop
    ori $s2, $s2, 0x10
.L8004461C:
    lbu $v0, 0x10($s0)
    nop
    beq $v0, $zero, .L80044630
     nop
    ori $s2, $s2, 0x20
.L80044630:
    lui $v0, %hi(D_80062A53)
    addiu $v0, $v0, %lo(D_80062A53)
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L8004464C
     nop
    ori $s2, $s2, 0x80
.L8004464C:
    lh $v1, 0x4($s0)
    nop
    slti $v0, $v1, 0x119
    bne $v0, $zero, .L80044694
     slti $v0, $v1, 0x161
    beq $v0, $zero, .L80044670
     slti $v0, $v1, 0x191
    j .L80044694
     ori $s2, $s2, 0x1
.L80044670:
    beq $v0, $zero, .L80044680
     slti $v0, $v1, 0x231
    j .L80044694
     ori $s2, $s2, 0x40
.L80044680:
    beq $v0, $zero, .L80044690
     nop
    j .L80044694
     ori $s2, $s2, 0x2
.L80044690:
    ori $s2, $s2, 0x3
.L80044694:
    lbu $v0, 0x12($s0)
    lh $v1, 0x6($s0)
    bne $v0, $zero, .L800446A8
     slti $v0, $v1, 0x121
    slti $v0, $v1, 0x101
.L800446A8:
    bne $v0, $zero, .L800446B4
     nop
    ori $s2, $s2, 0x24
.L800446B4:
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    nop
    lw $v0, 0x10($v0)
    nop
    jalr $v0
     addu $a0, $s2, $zero
.L800446D0:
    lui $a0, %hi(D_80062ABC)
    addiu $a0, $a0, %lo(D_80062ABC)
    addu $a1, $s0, $zero
    jal memcpy
     ori $a2, $zero, 0x14
    addu $v0, $s0, $zero
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80044708 GetDispEnv
.section .text.GetDispEnv, "ax", @progbits
.globl GetDispEnv
GetDispEnv:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a1, %hi(D_80062ABC)
    addiu $a1, $a1, %lo(D_80062ABC)
    sw $ra, 0x14($sp)
    jal memcpy
     ori $a2, $zero, 0x14
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80044740 GetODE
.section .text.GetODE, "ax", @progbits
.globl GetODE
GetODE:
    lui $v0, %hi(D_80062A48)
    lw $v0, %lo(D_80062A48)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x38($v0)
    nop
    jalr $v0
     nop
    srl $v0, $v0, 31
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80044774 SetTexWindow
.section .text.SetTexWindow, "ax", @progbits
.globl SetTexWindow
SetTexWindow:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $v0, $zero, 0x2
    addu $a0, $a1, $zero
    sw $ra, 0x14($sp)
    jal get_tw
     sb $v0, 0x3($s0)
    sw $v0, 0x4($s0)
    sw $zero, 0x8($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800447B0 SetDrawArea
.section .text.SetDrawArea, "ax", @progbits
.globl SetDrawArea
SetDrawArea:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    ori $v0, $zero, 0x2
    sw $ra, 0x18($sp)
    sb $v0, 0x3($s1)
    lh $a0, 0x0($s0)
    lh $a1, 0x2($s0)
    jal get_cs
     nop
    sw $v0, 0x4($s1)
    lhu $a0, 0x0($s0)
    lhu $v0, 0x4($s0)
    lhu $a1, 0x2($s0)
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    lhu $v0, 0x6($s0)
    sra $a0, $a0, 16
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x1
    sll $a1, $a1, 16
    jal get_ce
     sra $a1, $a1, 16
    sw $v0, 0x8($s1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80044834 SetDrawOffset
.section .text.SetDrawOffset, "ax", @progbits
.globl SetDrawOffset
SetDrawOffset:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $v0, $zero, 0x2
    sw $ra, 0x14($sp)
    sb $v0, 0x3($s0)
    lh $a0, 0x0($a1)
    lh $a1, 0x2($a1)
    jal get_ofs
     nop
    sw $v0, 0x4($s0)
    sw $zero, 0x8($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80044878 SetPriority
.section .text.SetPriority, "ax", @progbits
.globl SetPriority
SetPriority:
    ori $v0, $zero, 0x2
    sb $v0, 0x3($a0)
    beq $a1, $zero, .L8004488C
     lui $v1, 0xE600
    ori $v1, $v1, 0x2
.L8004488C:
    sltu $v0, $zero, $a2
    or $v0, $v1, $v0
    sw $v0, 0x4($a0)
    jr $ra
     sw $zero, 0x8($a0)

# @library main 800448A0 SetDrawMode
.section .text.SetDrawMode, "ax", @progbits
.globl SetDrawMode
SetDrawMode:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addu $a0, $a1, $zero
    ori $v0, $zero, 0x2
    addu $a1, $a2, $zero
    sw $s1, 0x14($sp)
    lw $s1, 0x30($sp)
    andi $a2, $a3, 0xFFFF
    sw $ra, 0x18($sp)
    jal get_mode
     sb $v0, 0x3($s0)
    sw $v0, 0x4($s0)
    jal get_tw
     addu $a0, $s1, $zero
    sw $v0, 0x8($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800448F8 SetDrawEnv
.section .text.SetDrawEnv, "ax", @progbits
.globl SetDrawEnv
SetDrawEnv:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x20($sp)
    lh $a0, 0x0($s0)
    lh $a1, 0x2($s0)
    jal get_cs
     nop
    sw $v0, 0x4($s1)
    lhu $a0, 0x4($s0)
    lhu $v0, 0x0($s0)
    lhu $a1, 0x2($s0)
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1
    sll $a0, $a0, 16
    lhu $v0, 0x6($s0)
    sra $a0, $a0, 16
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x1
    sll $a1, $a1, 16
    jal get_ce
     sra $a1, $a1, 16
    sw $v0, 0x8($s1)
    lh $a0, 0x8($s0)
    lh $a1, 0xA($s0)
    jal get_ofs
     nop
    sw $v0, 0xC($s1)
    lbu $a0, 0x17($s0)
    lbu $a1, 0x16($s0)
    lhu $a2, 0x14($s0)
    jal get_mode
     nop
    addiu $a0, $s0, 0xC
    jal get_tw
     sw $v0, 0x10($s1)
    sw $v0, 0x14($s1)
    lui $v0, 0xE600
    sw $v0, 0x18($s1)
    lbu $v0, 0x18($s0)
    nop
    beq $v0, $zero, .L80044B7C
     ori $t0, $zero, 0x7
    lhu $v0, 0x0($s0)
    nop
    sh $v0, 0x10($sp)
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x12($sp)
    lhu $v0, 0x4($s0)
    nop
    sh $v0, 0x14($sp)
    lhu $v1, 0x6($s0)
    sll $v0, $v0, 16
    sh $v1, 0x16($sp)
    sra $v1, $v0, 16
    bltz $v1, .L80044A18
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80062A54)
    addiu $v0, $v0, %lo(D_80062A54)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a0, $v0, -0x1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L80044A18
     addu $v0, $v1, $zero
    addu $v1, $a0, $zero
    addu $v0, $v1, $zero
.L80044A18:
    lh $v1, 0x16($sp)
    nop
    bltz $v1, .L80044A5C
     sh $v0, 0x14($sp)
    lui $v0, %hi(D_80062A56)
    addiu $v0, $v0, %lo(D_80062A56)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a0, $v0, -0x1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L80044A60
     addu $v0, $v1, $zero
    addu $v1, $a0, $zero
    j .L80044A60
     addu $v0, $v1, $zero
.L80044A5C:
    addu $v0, $zero, $zero
.L80044A60:
    lhu $v1, 0x10($sp)
    sh $v0, 0x16($sp)
    andi $v0, $v1, 0x3F
    bne $v0, $zero, .L80044A88
     sll $a2, $t0, 2
    lhu $v0, 0x14($sp)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L80044B24
     sll $a1, $t0, 2
.L80044A88:
    addiu $t0, $t0, 0x1
    sll $a1, $t0, 2
    addiu $t0, $t0, 0x1
    lhu $v0, 0x8($s0)
    addu $a2, $a2, $s1
    subu $v0, $v1, $v0
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0xA($s0)
    lui $a0, 0x6000
    subu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lbu $v0, 0x1B($s0)
    lbu $v1, 0x1A($s0)
    sll $v0, $v0, 16
    sll $v1, $v1, 8
    or $v1, $v1, $a0
    lbu $a0, 0x19($s0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x0($a2)
    lw $v0, 0x10($sp)
    addu $a1, $a1, $s1
    sw $v0, 0x0($a1)
    sll $v0, $t0, 2
    lw $v1, 0x14($sp)
    addu $v0, $v0, $s1
    sw $v1, 0x0($v0)
    lhu $v0, 0x10($sp)
    lhu $v1, 0x8($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0xA($s0)
    addiu $t0, $t0, 0x1
    addu $v0, $v0, $v1
    j .L80044B7C
     sh $v0, 0x12($sp)
.L80044B24:
    addiu $t0, $t0, 0x1
    sll $a2, $t0, 2
    addiu $t0, $t0, 0x1
    sll $a3, $t0, 2
    addiu $t0, $t0, 0x1
    addu $a1, $a1, $s1
    lui $a0, 0x200
    lbu $v0, 0x1B($s0)
    lbu $v1, 0x1A($s0)
    sll $v0, $v0, 16
    sll $v1, $v1, 8
    or $v1, $v1, $a0
    lbu $a0, 0x19($s0)
    or $v0, $v0, $v1
    or $v0, $v0, $a0
    sw $v0, 0x0($a1)
    lw $v0, 0x10($sp)
    addu $a2, $a2, $s1
    sw $v0, 0x0($a2)
    lw $v0, 0x14($sp)
    addu $a3, $a3, $s1
    sw $v0, 0x0($a3)
.L80044B7C:
    addiu $v0, $t0, -0x1
    sb $v0, 0x3($s1)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80044B9C get_mode
.section .text.get_mode, "ax", @progbits
.globl get_mode
get_mode:
    lui $v0, %hi(D_80062A50)
    addiu $v0, $v0, %lo(D_80062A50)
    lbu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L80044BD8
     nop
    beq $a1, $zero, .L80044BC8
     lui $v1, 0xE100
    ori $v1, $v1, 0x800
.L80044BC8:
    beq $a0, $zero, .L80044BF0
     andi $v0, $a2, 0x27FF
    j .L80044BF0
     ori $v0, $v0, 0x1000
.L80044BD8:
    beq $a1, $zero, .L80044BE4
     lui $v1, 0xE100
    ori $v1, $v1, 0x200
.L80044BE4:
    beq $a0, $zero, .L80044BF0
     andi $v0, $a2, 0x9FF
    ori $v0, $v0, 0x400
.L80044BF0:
    jr $ra
     or $v0, $v1, $v0

# @library main 80044BF8 get_cs
.section .text.get_cs, "ax", @progbits
.globl get_cs
get_cs:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    bltz $a0, .L80044C38
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80062A54)
    addiu $v0, $v0, %lo(D_80062A54)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a2, $v0, -0x1
    slt $v0, $a2, $a0
    beq $v0, $zero, .L80044C38
     addu $v0, $a0, $zero
    addu $a0, $a2, $zero
    addu $v0, $a0, $zero
.L80044C38:
    addu $a0, $v0, $zero
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    bltz $v1, .L80044C7C
     addu $a1, $zero, $zero
    lui $v0, %hi(D_80062A56)
    addiu $v0, $v0, %lo(D_80062A56)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a1, $v0, -0x1
    slt $v0, $a1, $v1
    beq $v0, $zero, .L80044C78
     nop
    addu $v1, $a1, $zero
.L80044C78:
    addu $a1, $v1, $zero
.L80044C7C:
    lui $v0, %hi(D_80062A50)
    addiu $v0, $v0, %lo(D_80062A50)
    lbu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044CAC
     andi $v1, $a1, 0xFFF
    andi $v1, $a1, 0x3FF
    sll $v1, $v1, 10
    j .L80044CB4
     andi $v0, $a0, 0x3FF
.L80044CAC:
    sll $v1, $v1, 12
    andi $v0, $a0, 0xFFF
.L80044CB4:
    lui $a0, 0xE300
    or $v0, $v0, $a0
    jr $ra
     or $v0, $v1, $v0

# @library main 80044CC4 get_ce
.section .text.get_ce, "ax", @progbits
.globl get_ce
get_ce:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    bltz $a0, .L80044D04
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80062A54)
    addiu $v0, $v0, %lo(D_80062A54)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a2, $v0, -0x1
    slt $v0, $a2, $a0
    beq $v0, $zero, .L80044D04
     addu $v0, $a0, $zero
    addu $a0, $a2, $zero
    addu $v0, $a0, $zero
.L80044D04:
    addu $a0, $v0, $zero
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    bltz $v1, .L80044D48
     addu $a1, $zero, $zero
    lui $v0, %hi(D_80062A56)
    addiu $v0, $v0, %lo(D_80062A56)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a1, $v0, -0x1
    slt $v0, $a1, $v1
    beq $v0, $zero, .L80044D44
     nop
    addu $v1, $a1, $zero
.L80044D44:
    addu $a1, $v1, $zero
.L80044D48:
    lui $v0, %hi(D_80062A50)
    addiu $v0, $v0, %lo(D_80062A50)
    lbu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044D78
     andi $v1, $a1, 0xFFF
    andi $v1, $a1, 0x3FF
    sll $v1, $v1, 10
    j .L80044D80
     andi $v0, $a0, 0x3FF
.L80044D78:
    sll $v1, $v1, 12
    andi $v0, $a0, 0xFFF
.L80044D80:
    lui $a0, 0xE400
    or $v0, $v0, $a0
    jr $ra
     or $v0, $v1, $v0

# @library main 80044D90 get_ofs
.section .text.get_ofs, "ax", @progbits
.globl get_ofs
get_ofs:
    lui $v0, %hi(D_80062A50)
    addiu $v0, $v0, %lo(D_80062A50)
    lbu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044DC0
     andi $v1, $a1, 0xFFF
    andi $v1, $a1, 0x7FF
    sll $v1, $v1, 11
    j .L80044DC8
     andi $v0, $a0, 0x7FF
.L80044DC0:
    sll $v1, $v1, 12
    andi $v0, $a0, 0xFFF
.L80044DC8:
    lui $a0, 0xE500
    or $v0, $v0, $a0
    jr $ra
     or $v0, $v1, $v0

# @library main 80044DD8 get_tw
.section .text.get_tw, "ax", @progbits
.globl get_tw
get_tw:
    bne $a0, $zero, .L80044DE8
     addiu $sp, $sp, -0x10
    j .L80044E50
     addu $v0, $zero, $zero
.L80044DE8:
    lbu $a1, 0x0($a0)
    nop
    srl $a1, $a1, 3
    sw $a1, 0x0($sp)
    lh $a2, 0x4($a0)
    nop
    subu $a2, $zero, $a2
    andi $a2, $a2, 0xFF
    sra $a2, $a2, 3
    sw $a2, 0x8($sp)
    lbu $v0, 0x2($a0)
    sll $a1, $a1, 10
    srl $v0, $v0, 3
    sw $v0, 0x4($sp)
    sll $v0, $v0, 15
    lh $v1, 0x6($a0)
    lui $a0, 0xE200
    or $a1, $a1, $a0
    or $v0, $v0, $a1
    subu $v1, $zero, $v1
    andi $v1, $v1, 0xFF
    sra $v1, $v1, 3
    sll $a0, $v1, 5
    or $v0, $v0, $a0
    or $v0, $v0, $a2
    sw $v1, 0xC($sp)
.L80044E50:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @library main 80044E5C get_dx
.section .text.get_dx, "ax", @progbits
.globl get_dx
get_dx:
    lui $v0, %hi(D_80062A50)
    addiu $v0, $v0, %lo(D_80062A50)
    lbu $v0, 0x0($v0)
    nop
    andi $v1, $v0, 0xFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L80044E8C
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L80044EB4
     nop
    j .L80044F0C
     nop
.L80044E8C:
    lui $v0, %hi(D_80062A53)
    lbu $v0, %lo(D_80062A53)($v0)
    nop
    beq $v0, $zero, .L80044F0C
     ori $v0, $zero, 0x400
    lh $v1, 0x4($a0)
    lh $a0, 0x0($a0)
.L80044EA8:
    subu $v0, $v0, $v1
    j .L80044F10
     subu $v0, $v0, $a0
.L80044EB4:
    lui $v0, %hi(D_80062A53)
    lbu $v0, %lo(D_80062A53)($v0)
    nop
    beq $v0, $zero, .L80044EEC
     nop
    lhu $v0, 0x4($a0)
    lh $a0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    j .L80044EA8
     ori $v0, $zero, 0x400
.L80044EEC:
    lhu $v0, 0x0($a0)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    j .L80044F10
     sra $v0, $v1, 1
.L80044F0C:
    lh $v0, 0x0($a0)
.L80044F10:
    jr $ra
     nop

# @library main 80044F18 _status
.section .text._status, "ax", @progbits
.globl _status
_status:
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    lw $v0, 0x0($v0)
    jr $ra
     nop

# @library main 80044F30 _otc
.section .text._otc, "ax", @progbits
.globl _otc
_otc:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a1, %hi(D_80062B40)
    lw $a1, %lo(D_80062B40)($a1)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x0($a1)
    lui $v1, 0x800
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    lui $v0, %hi(D_80062B3C)
    lw $v0, %lo(D_80062B3C)($v0)
    nop
    sw $zero, 0x0($v0)
    sll $v0, $s0, 2
    addiu $v0, $v0, -0x4
    lui $v1, %hi(D_80062B34)
    lw $v1, %lo(D_80062B34)($v1)
    addu $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lui $v0, %hi(D_80062B38)
    lw $v0, %lo(D_80062B38)($v0)
    lui $v1, 0x1100
    sw $s0, 0x0($v0)
    lui $v0, %hi(D_80062B3C)
    lw $v0, %lo(D_80062B3C)($v0)
    ori $v1, $v1, 0x2
    sw $v1, 0x0($v0)
    jal set_alarm
     nop
    lui $v0, %hi(D_80062B3C)
    lw $v0, %lo(D_80062B3C)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L80045000
     addu $v0, $s0, $zero
    lui $s1, 0x100
.L80044FD0:
    jal get_alarm
     nop
    bne $v0, $zero, .L80045000
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80062B3C)
    lw $v0, %lo(D_80062B3C)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s1
    bne $v0, $zero, .L80044FD0
     addu $v0, $s0, $zero
.L80045000:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80045018 _clr
.section .text._clr, "ax", @progbits
.globl _clr
_clr:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lh $v1, 0x4($t0)
    nop
    bltz $v1, .L80045070
     addu $t1, $a1, $zero
    lui $v0, %hi(D_80062A54)
    addiu $v0, $v0, %lo(D_80062A54)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a0, $v0, -0x1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L80045074
     addu $v0, $v1, $zero
    addu $v1, $a0, $zero
    j .L80045074
     addu $v0, $v1, $zero
.L80045070:
    addu $v0, $zero, $zero
.L80045074:
    lh $v1, 0x6($t0)
    nop
    bltz $v1, .L800450B4
     sh $v0, 0x4($t0)
    lui $v0, %hi(D_80062A56)
    addiu $v0, $v0, %lo(D_80062A56)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a0, $v0, -0x1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800450B8
     nop
    j .L800450B8
     addu $v1, $a0, $zero
.L800450B4:
    addu $v1, $zero, $zero
.L800450B8:
    lhu $v0, 0x0($t0)
    nop
    andi $v0, $v0, 0x3F
    bne $v0, $zero, .L800450E0
     sh $v1, 0x6($t0)
    lhu $v0, 0x4($t0)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L800451B8
     lui $v0, 0x4FF
.L800450E0:
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xE4FF
    ori $a1, $a1, 0xFFFF
    lui $a3, 0x3FF
    lui $a2, %hi(D_800703D8)
    addiu $a2, $a2, %lo(D_800703D8)
    and $v0, $a2, $a0
    lui $v1, 0x700
    or $v0, $v0, $v1
    lui $s0, 0xE300
    lui $s1, 0xE500
    lui $at, %hi(D_800703B8)
    sw $v0, %lo(D_800703B8)($at)
    lui $v0, 0xE600
    and $a0, $t1, $a0
    lui $at, %hi(D_800703C8)
    sw $v0, %lo(D_800703C8)($at)
    lui $v0, 0x6000
    or $a0, $a0, $v0
    lui $at, %hi(D_800703BC)
    sw $s0, %lo(D_800703BC)($at)
    lui $at, %hi(D_800703C0)
    sw $a1, %lo(D_800703C0)($at)
    lui $at, %hi(D_800703C4)
    sw $s1, %lo(D_800703C4)($at)
    lui $at, %hi(D_800703CC)
    sw $a0, %lo(D_800703CC)($at)
    lw $v0, 0x0($t0)
    ori $a3, $a3, 0xFFFF
    lui $at, %hi(D_800703D0)
    sw $v0, %lo(D_800703D0)($at)
    lw $v0, 0x4($t0)
    sw $a3, 0x0($a2)
    lui $at, %hi(D_800703D4)
    sw $v0, %lo(D_800703D4)($at)
    jal _param
     ori $a0, $zero, 0x3
    or $v0, $v0, $s0
    lui $at, %hi(D_800703DC)
    sw $v0, %lo(D_800703DC)($at)
    jal _param
     ori $a0, $zero, 0x4
    lui $v1, 0xE400
    or $v0, $v0, $v1
    lui $at, %hi(D_800703E0)
    sw $v0, %lo(D_800703E0)($at)
    jal _param
     ori $a0, $zero, 0x5
    or $v0, $v0, $s1
    lui $at, %hi(D_800703E4)
    sw $v0, %lo(D_800703E4)($at)
    j .L8004520C
     nop
.L800451B8:
    ori $v0, $v0, 0xFFFF
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $at, %hi(D_800703B8)
    sw $v0, %lo(D_800703B8)($at)
    lui $v0, 0xE600
    and $v1, $t1, $v1
    lui $at, %hi(D_800703BC)
    sw $v0, %lo(D_800703BC)($at)
    lui $v0, 0x200
    or $v1, $v1, $v0
    lui $at, %hi(D_800703C0)
    sw $v1, %lo(D_800703C0)($at)
    lw $v0, 0x0($t0)
    nop
    lui $at, %hi(D_800703C4)
    sw $v0, %lo(D_800703C4)($at)
    lw $v0, 0x4($t0)
    nop
    lui $at, %hi(D_800703C8)
    sw $v0, %lo(D_800703C8)($at)
.L8004520C:
    lui $a0, %hi(D_800703B8)
    addiu $a0, $a0, %lo(D_800703B8)
    jal _cwc
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80045238 _dws
.section .text._dws, "ax", @progbits
.globl _dws
_dws:
    addiu $sp, $sp, -0x40
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    jal set_alarm
     sw $s0, 0x20($sp)
    lh $a0, 0x4($s1)
    addu $s5, $zero, $zero
    bltz $a0, .L800452A4
     addu $v1, $a0, $zero
    lui $a1, %hi(D_80062A54)
    addiu $a1, $a1, %lo(D_80062A54)
    lhu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800452A8
     nop
    lhu $v1, 0x0($a1)
    j .L800452A8
     nop
.L800452A4:
    addu $v1, $zero, $zero
.L800452A8:
    lh $a1, 0x6($s1)
    sh $v1, 0x4($s1)
    bltz $a1, .L800452E8
     addu $v1, $a1, $zero
    lui $a2, %hi(D_80062A56)
    addiu $a2, $a2, %lo(D_80062A56)
    lhu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a1
    beq $v0, $zero, .L800452EC
     addu $a0, $v1, $zero
    lhu $a0, 0x0($a2)
    j .L800452F0
     sll $v0, $a0, 16
.L800452E8:
    addu $a0, $zero, $zero
.L800452EC:
    sll $v0, $a0, 16
.L800452F0:
    lh $v1, 0x4($s1)
    sra $v0, $v0, 16
    mult $v1, $v0
    sh $a0, 0x6($s1)
    mflo $v0
    addiu $v0, $v0, 0x1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a0, $v0, 1
    bgtz $a0, .L80045324
     sra $s0, $v0, 5
    j .L80045464
     addiu $v0, $zero, -0x1
.L80045324:
    addu $v1, $s0, $zero
    sll $v0, $v1, 4
    subu $s0, $a0, $v0
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    addu $s4, $v1, $zero
    lw $v0, 0x0($v0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045384
     lui $a0, 0xA000
    lui $s3, 0x400
.L80045354:
    jal get_alarm
     nop
    bne $v0, $zero, .L80045464
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s3
    beq $v0, $zero, .L80045354
     lui $a0, 0xA000
.L80045384:
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lui $v0, 0x400
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B20)
    lw $v1, %lo(D_80062B20)($v1)
    lui $v0, 0x100
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062B20)
    lw $v0, %lo(D_80062B20)($v0)
    beq $s5, $zero, .L800453B8
     nop
    lui $a0, 0xB000
.L800453B8:
    sw $a0, 0x0($v0)
    lui $v1, %hi(D_80062B20)
    lw $v1, %lo(D_80062B20)($v1)
    lw $v0, 0x0($s1)
    nop
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B20)
    lw $v1, %lo(D_80062B20)($v1)
    lw $v0, 0x4($s1)
    addiu $s0, $s0, -0x1
    sw $v0, 0x0($v1)
    addiu $v0, $zero, -0x1
    beq $s0, $v0, .L80045414
     nop
    addiu $a0, $zero, -0x1
.L800453F4:
    lw $v1, 0x0($s2)
    addiu $s2, $s2, 0x4
    lui $v0, %hi(D_80062B20)
    lw $v0, %lo(D_80062B20)($v0)
    addiu $s0, $s0, -0x1
    sw $v1, 0x0($v0)
    bne $s0, $a0, .L800453F4
     nop
.L80045414:
    beq $s4, $zero, .L80045460
     lui $v1, 0x400
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    ori $v1, $v1, 0x2
    sw $v1, 0x0($v0)
    lui $v0, %hi(D_80062B28)
    lw $v0, %lo(D_80062B28)($v0)
    lui $a0, 0x100
    sw $s2, 0x0($v0)
    sll $v0, $s4, 16
    lui $v1, %hi(D_80062B2C)
    lw $v1, %lo(D_80062B2C)($v1)
    ori $v0, $v0, 0x10
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    ori $a0, $a0, 0x201
    sw $a0, 0x0($v0)
.L80045460:
    addu $v0, $zero, $zero
.L80045464:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @library main 8004548C _drs
.section .text._drs, "ax", @progbits
.globl _drs
_drs:
    addiu $sp, $sp, -0x38
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a1, $zero
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    jal set_alarm
     sw $s0, 0x20($sp)
    lh $a0, 0x4($s1)
    nop
    bltz $a0, .L800454F4
     addu $v1, $a0, $zero
    lui $a1, %hi(D_80062A54)
    addiu $a1, $a1, %lo(D_80062A54)
    lhu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800454F8
     nop
    lhu $v1, 0x0($a1)
    j .L800454F8
     nop
.L800454F4:
    addu $v1, $zero, $zero
.L800454F8:
    lh $a1, 0x6($s1)
    sh $v1, 0x4($s1)
    bltz $a1, .L80045538
     addu $v1, $a1, $zero
    lui $a2, %hi(D_80062A56)
    addiu $a2, $a2, %lo(D_80062A56)
    lhu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a1
    beq $v0, $zero, .L8004553C
     addu $a0, $v1, $zero
    lhu $a0, 0x0($a2)
    j .L80045540
     sll $v0, $a0, 16
.L80045538:
    addu $a0, $zero, $zero
.L8004553C:
    sll $v0, $a0, 16
.L80045540:
    lh $v1, 0x4($s1)
    sra $v0, $v0, 16
    mult $v1, $v0
    sh $a0, 0x6($s1)
    mflo $v0
    addiu $v0, $v0, 0x1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a0, $v0, 1
    bgtz $a0, .L80045574
     sra $s0, $v0, 5
    j .L80045704
     addiu $v0, $zero, -0x1
.L80045574:
    addu $v1, $s0, $zero
    sll $v0, $v1, 4
    subu $s0, $a0, $v0
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    addu $s4, $v1, $zero
    lw $v0, 0x0($v0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L800455D4
     nop
    lui $s3, 0x400
.L800455A4:
    jal get_alarm
     nop
    bne $v0, $zero, .L80045704
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s3
    beq $v0, $zero, .L800455A4
     nop
.L800455D4:
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lui $v0, 0x400
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B20)
    lw $v1, %lo(D_80062B20)($v1)
    lui $v0, 0x100
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B20)
    lw $v1, %lo(D_80062B20)($v1)
    lui $v0, 0xC000
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B20)
    lw $v1, %lo(D_80062B20)($v1)
    lw $v0, 0x0($s1)
    nop
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B20)
    lw $v1, %lo(D_80062B20)($v1)
    lw $v0, 0x4($s1)
    nop
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x800
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045680
     nop
    lui $s1, 0x800
.L80045650:
    jal get_alarm
     nop
    bne $v0, $zero, .L80045704
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s1
    beq $v0, $zero, .L80045650
     nop
.L80045680:
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    beq $s0, $v0, .L800456B4
     nop
    addiu $v1, $zero, -0x1
.L80045694:
    lui $v0, %hi(D_80062B20)
    lw $v0, %lo(D_80062B20)($v0)
    nop
    lw $v0, 0x0($v0)
    addiu $s0, $s0, -0x1
    sw $v0, 0x0($s2)
    bne $s0, $v1, .L80045694
     addiu $s2, $s2, 0x4
.L800456B4:
    beq $s4, $zero, .L80045700
     lui $v1, 0x400
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    ori $v1, $v1, 0x3
    sw $v1, 0x0($v0)
    lui $v0, %hi(D_80062B28)
    lw $v0, %lo(D_80062B28)($v0)
    lui $a0, 0x100
    sw $s2, 0x0($v0)
    sll $v0, $s4, 16
    lui $v1, %hi(D_80062B2C)
    lw $v1, %lo(D_80062B2C)($v1)
    ori $v0, $v0, 0x10
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    ori $a0, $a0, 0x200
    sw $a0, 0x0($v0)
.L80045700:
    addu $v0, $zero, $zero
.L80045704:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @library main 80045728 _ctl
.section .text._ctl, "ax", @progbits
.globl _ctl
_ctl:
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    sw $a0, 0x0($v0)
    srl $v0, $a0, 24
    lui $at, %hi(D_800703F8)
    addiu $at, $at, %lo(D_800703F8)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    jr $ra
     nop

# @library main 80045754 _getctl
.section .text._getctl, "ax", @progbits
.globl _getctl
_getctl:
    lui $at, %hi(D_800703F8)
    addiu $at, $at, %lo(D_800703F8)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    jr $ra
     nop

# @library main 8004576C _cwb
.section .text._cwb, "ax", @progbits
.globl _cwb
_cwb:
    addiu $sp, $sp, -0x8
    addiu $a2, $a1, -0x1
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lui $v0, 0x400
    sw $v0, 0x0($v1)
    beq $a1, $zero, .L800457B0
     addu $v0, $zero, $zero
    addiu $a1, $zero, -0x1
.L80045790:
    lw $v1, 0x0($a0)
    addiu $a0, $a0, 0x4
    lui $v0, %hi(D_80062B20)
    lw $v0, %lo(D_80062B20)($v0)
    addiu $a2, $a2, -0x1
    sw $v1, 0x0($v0)
    bne $a2, $a1, .L80045790
     addu $v0, $zero, $zero
.L800457B0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 800457BC _cwc
.section .text._cwc, "ax", @progbits
.globl _cwc
_cwc:
    lui $v1, 0x400
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    ori $v1, $v1, 0x2
    sw $v1, 0x0($v0)
    lui $v0, %hi(D_80062B28)
    lw $v0, %lo(D_80062B28)($v0)
    nop
    sw $a0, 0x0($v0)
    lui $v0, %hi(D_80062B2C)
    lw $v0, %lo(D_80062B2C)($v0)
    lui $v1, 0x100
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    ori $v1, $v1, 0x401
    sw $v1, 0x0($v0)
    jr $ra
     nop

# @library main 80045808 _param
.section .text._param, "ax", @progbits
.globl _param
_param:
    lui $v0, 0x1000
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lui $v0, %hi(D_80062B20)
    lw $v0, %lo(D_80062B20)($v0)
    lui $v1, 0xFF
    lw $v0, 0x0($v0)
    ori $v1, $v1, 0xFFFF
    jr $ra
     and $v0, $v0, $v1

# @library main 80045838 _addque
.section .text._addque, "ax", @progbits
.globl _addque
_addque:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a3, $a2, $zero
    jal _addque2
     addu $a2, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8004585C _addque2
.section .text._addque2, "ax", @progbits
.globl _addque2
_addque2:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    sw $s2, 0x18($sp)
    sw $ra, 0x20($sp)
    jal set_alarm
     addu $s2, $a3, $zero
    j .L800458A8
     nop
.L80045890:
    jal get_alarm
     nop
    bne $v0, $zero, .L80045B30
     addiu $v0, $zero, -0x1
    jal _exeque
     nop
.L800458A8:
    lui $v0, %hi(D_80062B54)
    lw $v0, %lo(D_80062B54)($v0)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3F
    beq $v0, $v1, .L80045890
     nop
    jal SetIntrMask
     addu $a0, $zero, $zero
    lui $v1, %hi(D_80062A58)
    addiu $v1, $v1, %lo(D_80062A58)
    ori $a0, $zero, 0x1
    sw $a0, 0x0($v1)
    lui $v1, %hi(D_80062A51)
    lbu $v1, %lo(D_80062A51)($v1)
    lui $at, %hi(D_80062B5C)
    sw $v0, %lo(D_80062B5C)($at)
    beq $v1, $zero, .L80045948
     lui $a0, 0x400
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    lui $v0, %hi(D_80062B58)
    lw $v0, %lo(D_80062B58)($v0)
    nop
    bne $v1, $v0, .L800459A8
     nop
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    bne $v0, $zero, .L800459A8
     nop
    lui $v0, %hi(D_80062A5C)
    lw $v0, %lo(D_80062A5C)($v0)
    nop
    bne $v0, $zero, .L800459A8
     nop
.L80045948:
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
.L80045950:
    nop
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a0
    beq $v0, $zero, .L80045950
     nop
    addu $a0, $s0, $zero
    jalr $s3
     addu $a1, $s2, $zero
    lui $a0, %hi(D_80062B5C)
    lw $a0, %lo(D_80062B5C)($a0)
    lui $v0, %hi(D_80062B44)
    addiu $v0, $v0, %lo(D_80062B44)
    sw $s3, 0x0($v0)
    lui $at, %hi(D_80062B48)
    sw $s0, %lo(D_80062B48)($at)
    lui $at, %hi(D_80062B4C)
    sw $s2, %lo(D_80062B4C)($at)
    jal SetIntrMask
     nop
    j .L80045B30
     addu $v0, $zero, $zero
.L800459A8:
    lui $a1, %hi(_exeque)
    addiu $a1, $a1, %lo(_exeque)
    jal DMACallback
     ori $a0, $zero, 0x2
    beq $s1, $zero, .L80045A6C
     addu $a2, $zero, $zero
    lui $t0, %hi(D_8009A39C)
    addiu $t0, $t0, %lo(D_8009A39C)
    addu $a3, $s0, $zero
    addu $v0, $s1, $zero
.L800459D0:
    bgez $v0, .L800459DC
     nop
    addiu $v0, $v0, 0x3
.L800459DC:
    sra $v0, $v0, 2
    slt $v0, $a2, $v0
    beq $v0, $zero, .L80045A20
     sll $a0, $a2, 2
    lw $a1, 0x0($a3)
    addiu $a3, $a3, 0x4
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    addiu $a2, $a2, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $t0
    addu $a0, $a0, $v0
    sw $a1, 0x0($a0)
    j .L800459D0
     addu $v0, $s1, $zero
.L80045A20:
    lui $v0, %hi(D_80062B54)
    lw $v0, %lo(D_80062B54)($v0)
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 5
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $v1, %hi(D_8009A39C)
    addiu $v1, $v1, %lo(D_8009A39C)
    addu $v0, $v0, $v1
    lui $at, %hi(D_8009A394)
    addiu $at, $at, %lo(D_8009A394)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    j .L80045A94
     nop
.L80045A6C:
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009A394)
    addiu $at, $at, %lo(D_8009A394)
    addu $at, $at, $v0
    sw $s0, 0x0($at)
.L80045A94:
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009A398)
    addiu $at, $at, %lo(D_8009A398)
    addu $at, $at, $v0
    sw $s2, 0x0($at)
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009A390)
    addiu $at, $at, %lo(D_8009A390)
    addu $at, $at, $v0
    sw $s3, 0x0($at)
    lui $v0, %hi(D_80062B54)
    lw $v0, %lo(D_80062B54)($v0)
    lui $a0, %hi(D_80062B5C)
    lw $a0, %lo(D_80062B5C)($a0)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3F
    lui $at, %hi(D_80062B54)
    sw $v0, %lo(D_80062B54)($at)
    jal SetIntrMask
     nop
    jal _exeque
     nop
    lui $v0, %hi(D_80062B54)
    lw $v0, %lo(D_80062B54)($v0)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    nop
    subu $v0, $v0, $v1
    andi $v0, $v0, 0x3F
.L80045B30:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80045B50 _exeque
.section .text._exeque, "ax", @progbits
.globl _exeque
_exeque:
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($v0)
    lui $s0, 0x100
    and $v0, $v0, $s0
    bne $v0, $zero, .L80045E50
     ori $v0, $zero, 0x1
    jal SetIntrMask
     addu $a0, $zero, $zero
    lui $a0, %hi(D_80062B54)
    lw $a0, %lo(D_80062B54)($a0)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    lui $at, %hi(D_80062B60)
    sw $v0, %lo(D_80062B60)($at)
    beq $a0, $v1, .L80045DA4
     nop
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s0
    bne $v0, $zero, .L80045DA4
     nop
    lui $s0, %hi(D_80062B44)
    addiu $s0, $s0, %lo(D_80062B44)
.L80045BC8:
    lui $v0, %hi(D_80062B58)
    lw $v0, %lo(D_80062B58)($v0)
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3F
    bne $v0, $v1, .L80045C08
     nop
    lui $v0, %hi(D_80062A5C)
    addiu $v0, $v0, %lo(D_80062A5C)
    lw $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80045C08
     ori $a0, $zero, 0x2
    jal DMACallback
     addu $a1, $zero, $zero
.L80045C08:
    lui $a0, %hi(D_80062B24)
    lw $a0, %lo(D_80062B24)($a0)
    nop
    lw $v0, 0x0($a0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045C40
     addu $v1, $a0, $zero
    lui $a0, 0x400
.L80045C2C:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a0
    beq $v0, $zero, .L80045C2C
     nop
.L80045C40:
    lui $a1, %hi(D_80062B58)
    lw $a1, %lo(D_80062B58)($a1)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_8009A394)
    addiu $at, $at, %lo(D_8009A394)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    lui $a1, %hi(D_80062B58)
    lw $a1, %lo(D_80062B58)($a1)
    sll $v1, $v1, 5
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009A398)
    addiu $at, $at, %lo(D_8009A398)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $at, %hi(D_8009A390)
    addiu $at, $at, %lo(D_8009A390)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009A390)
    addiu $at, $at, %lo(D_8009A390)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x0($s0)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009A394)
    addiu $at, $at, %lo(D_8009A394)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x4($s0)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009A398)
    addiu $at, $at, %lo(D_8009A398)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x8($s0)
    lui $v0, %hi(D_80062B58)
    lw $v0, %lo(D_80062B58)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3F
    lui $at, %hi(D_80062B58)
    sw $v0, %lo(D_80062B58)($at)
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    lui $v0, %hi(D_80062B58)
    lw $v0, %lo(D_80062B58)($v0)
    nop
    beq $v1, $v0, .L80045DA4
     nop
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L80045BC8
     nop
.L80045DA4:
    lui $a0, %hi(D_80062B60)
    lw $a0, %lo(D_80062B60)($a0)
    jal SetIntrMask
     nop
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    lui $v0, %hi(D_80062B58)
    lw $v0, %lo(D_80062B58)($v0)
    nop
    bne $v1, $v0, .L80045E34
     nop
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045E34
     nop
    lui $v1, %hi(D_80062A58)
    addiu $v1, $v1, %lo(D_80062A58)
    lw $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L80045E34
     nop
    lui $v0, %hi(D_80062A5C)
    lw $v0, %lo(D_80062A5C)($v0)
    nop
    beq $v0, $zero, .L80045E34
     nop
    sw $zero, 0x0($v1)
    lui $v0, %hi(D_80062A5C)
    lw $v0, %lo(D_80062A5C)($v0)
    nop
    jalr $v0
     nop
.L80045E34:
    lui $v0, %hi(D_80062B54)
    lw $v0, %lo(D_80062B54)($v0)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    nop
    subu $v0, $v0, $v1
    andi $v0, $v0, 0x3F
.L80045E50:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80045E64 _reset
.section .text._reset, "ax", @progbits
.globl _reset
_reset:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal SetIntrMask
     addu $a0, $zero, $zero
    lui $at, %hi(D_80062B58)
    sw $zero, %lo(D_80062B58)($at)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    lui $at, %hi(D_80062B64)
    sw $v0, %lo(D_80062B64)($at)
    lui $at, %hi(D_80062B54)
    sw $v1, %lo(D_80062B54)($at)
    andi $v1, $s0, 0x7
    beq $v1, $zero, .L80045EB8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L80045F1C
     ori $v0, $zero, 0x401
    j .L80045F68
     nop
.L80045EB8:
    lui $v1, %hi(D_80062B30)
    lw $v1, %lo(D_80062B30)($v1)
    ori $v0, $zero, 0x401
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B40)
    lw $v1, %lo(D_80062B40)($v1)
    lui $a0, %hi(D_800703F8)
    addiu $a0, $a0, %lo(D_800703F8)
    lw $v0, 0x0($v1)
    addu $a1, $zero, $zero
    ori $v0, $v0, 0x800
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    ori $a2, $zero, 0x100
    sw $zero, 0x0($v0)
    jal func_80046368
     nop
    lui $a0, %hi(D_8009A390)
    addiu $a0, $a0, %lo(D_8009A390)
    addu $a1, $zero, $zero
    jal func_80046368
     ori $a2, $zero, 0x1800
    j .L80045F68
     nop
.L80045F1C:
    lui $v1, %hi(D_80062B30)
    lw $v1, %lo(D_80062B30)($v1)
    nop
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B40)
    lw $v1, %lo(D_80062B40)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x800
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lui $v0, 0x200
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lui $v0, 0x100
    sw $v0, 0x0($v1)
.L80045F68:
    lui $a0, %hi(D_80062B64)
    lw $a0, %lo(D_80062B64)($a0)
    jal SetIntrMask
     nop
    andi $v0, $s0, 0x7
    bne $v0, $zero, .L80045F8C
     addu $v0, $zero, $zero
    jal _version
     addu $a0, $s0, $zero
.L80045F8C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80045FA0 _sync
.section .text._sync, "ax", @progbits
.globl _sync
_sync:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $a0, $zero, .L80046054
     sw $s0, 0x10($sp)
    jal set_alarm
     nop
    j .L80045FD8
     nop
.L80045FC0:
    jal _exeque
     nop
    jal get_alarm
     nop
    bne $v0, $zero, .L800460D4
     addiu $v0, $zero, -0x1
.L80045FD8:
    lui $v1, %hi(D_80062B54)
    lw $v1, %lo(D_80062B54)($v1)
    lui $v0, %hi(D_80062B58)
    lw $v0, %lo(D_80062B58)($v0)
    nop
    beq $v1, $v0, .L8004600C
     nop
    j .L80045FC0
     nop
.L80045FFC:
    jal get_alarm
     nop
    bne $v0, $zero, .L800460D4
     addiu $v0, $zero, -0x1
.L8004600C:
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045FFC
     nop
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    beq $v0, $zero, .L80045FFC
     addu $v0, $zero, $zero
    j .L800460D4
     nop
.L80046054:
    lui $v0, %hi(D_80062B54)
    lw $v0, %lo(D_80062B54)($v0)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    nop
    subu $v0, $v0, $v1
    andi $s0, $v0, 0x3F
    beq $s0, $zero, .L80046080
     nop
    jal _exeque
     nop
.L80046080:
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    bne $v0, $zero, .L800460C0
     nop
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L800460D0
     nop
.L800460C0:
    bne $s0, $zero, .L800460D4
     addu $v0, $s0, $zero
    j .L800460D4
     ori $v0, $zero, 0x1
.L800460D0:
    addu $v0, $s0, $zero
.L800460D4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800460E8 set_alarm
.section .text.set_alarm, "ax", @progbits
.globl set_alarm
set_alarm:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal VSync
     addiu $a0, $zero, -0x1
    addiu $v0, $v0, 0xF0
    lui $at, %hi(D_80062B68)
    sw $v0, %lo(D_80062B68)($at)
    lui $at, %hi(D_80062B6C)
    sw $zero, %lo(D_80062B6C)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8004611C get_alarm
.section .text.get_alarm, "ax", @progbits
.globl get_alarm
get_alarm:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_80062B68)
    lw $v1, %lo(D_80062B68)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8004616C
     nop
    lui $v1, %hi(D_80062B6C)
    lw $v1, %lo(D_80062B6C)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80062B6C)
    sw $v0, %lo(D_80062B6C)($at)
    lui $v0, 0xF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L80046274
     nop
.L8004616C:
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lui $a0, %hi(D_80010E64)
    addiu $a0, $a0, %lo(D_80010E64)
    lw $v0, 0x0($v1)
    lui $a1, %hi(D_80062B54)
    lw $a1, %lo(D_80062B54)($a1)
    lui $v0, %hi(D_80062B28)
    lw $v0, %lo(D_80062B28)($v0)
    lui $t0, %hi(D_80062B58)
    lw $t0, %lo(D_80062B58)($t0)
    lw $v0, 0x0($v0)
    subu $a1, $a1, $t0
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_80062B30)
    lw $v0, %lo(D_80062B30)($v0)
    lw $a2, 0x0($v1)
    lw $a3, 0x0($v0)
    jal printf
     andi $a1, $a1, 0x3F
    lui $v0, %hi(D_80062B44)
    addiu $v0, $v0, %lo(D_80062B44)
    lw $a1, 0x0($v0)
    lui $a2, %hi(D_80062B48)
    lw $a2, %lo(D_80062B48)($a2)
    lui $a3, %hi(D_80062B4C)
    lw $a3, %lo(D_80062B4C)($a3)
    lui $a0, %hi(D_80010E98)
    addiu $a0, $a0, %lo(D_80010E98)
    jal printf
     nop
    jal SetIntrMask
     addu $a0, $zero, $zero
    lui $at, %hi(D_80062B58)
    sw $zero, %lo(D_80062B58)($at)
    lui $v1, %hi(D_80062B58)
    lw $v1, %lo(D_80062B58)($v1)
    lui $at, %hi(D_80062B64)
    sw $v0, %lo(D_80062B64)($at)
    lui $at, %hi(D_80062B54)
    sw $v1, %lo(D_80062B54)($at)
    lui $v1, %hi(D_80062B30)
    lw $v1, %lo(D_80062B30)($v1)
    ori $v0, $zero, 0x401
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B40)
    lw $v1, %lo(D_80062B40)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x800
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lui $v0, 0x200
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lui $v0, 0x100
    sw $v0, 0x0($v1)
    lui $a0, %hi(D_80062B64)
    lw $a0, %lo(D_80062B64)($a0)
    jal SetIntrMask
     nop
    j .L80046278
     addiu $v0, $zero, -0x1
.L80046274:
    addu $v0, $zero, $zero
.L80046278:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046288 _version
.section .text._version, "ax", @progbits
.globl _version
_version:
    lui $v1, 0x1000
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    ori $v1, $v1, 0x7
    sw $v1, 0x0($v0)
    lui $a1, %hi(D_80062B20)
    lw $a1, %lo(D_80062B20)($a1)
    lui $v1, 0xFF
    lw $v0, 0x0($a1)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L80046334
     lui $v1, 0xE100
    lui $v0, %hi(D_80062B24)
    lw $v0, %lo(D_80062B24)($v0)
    nop
    lw $v0, 0x0($v0)
    ori $v1, $v1, 0x1000
    andi $v0, $v0, 0x3FFF
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    lui $v0, %hi(D_80062B20)
    lw $v0, %lo(D_80062B20)($v0)
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    lw $v0, 0x0($v0)
    nop
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x1000
    bne $v0, $zero, .L80046314
     andi $v0, $a0, 0x8
    j .L80046360
     addu $v0, $zero, $zero
.L80046314:
    bne $v0, $zero, .L80046324
     lui $v0, 0x2000
    j .L80046360
     ori $v0, $zero, 0x1
.L80046324:
    ori $v0, $v0, 0x504
    sw $v0, 0x0($v1)
    j .L80046360
     ori $v0, $zero, 0x2
.L80046334:
    andi $v0, $a0, 0x8
    beq $v0, $zero, .L8004635C
     lui $a0, 0x900
    ori $a0, $a0, 0x1
    lui $v1, %hi(D_80062B24)
    lw $v1, %lo(D_80062B24)($v1)
    ori $v0, $zero, 0x4
    sw $a0, 0x0($v1)
    j .L80046360
     nop
.L8004635C:
    ori $v0, $zero, 0x3
.L80046360:
    jr $ra
     nop

# @library main 80046368 func_80046368
.section .text.func_80046368, "ax", @progbits
.globl func_80046368
func_80046368:
    addiu $sp, $sp, -0x8
    beq $a2, $zero, .L80046388
     addiu $v0, $a2, -0x1
    addiu $v1, $zero, -0x1
.L80046378:
    sb $a1, 0x0($a0)
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L80046378
     addiu $a0, $a0, 0x1
.L80046388:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80046394 GPU_cw
.section .text.GPU_cw, "ax", @progbits
.globl GPU_cw
GPU_cw:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x49

# @library main 800463A4 GetTPage
.section .text.GetTPage, "ax", @progbits
.globl GetTPage
GetTPage:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a2, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x20($sp)
    jal GetGraphType
     addu $s1, $a3, $zero
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800463F0
     andi $v1, $s0, 0x3
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80046418
     andi $v1, $s0, 0x3
.L800463F0:
    sll $v1, $v1, 9
    andi $v0, $s2, 0x3
    sll $v0, $v0, 7
    or $v1, $v1, $v0
    andi $v0, $s1, 0x300
    sra $v0, $v0, 3
    or $v1, $v1, $v0
    andi $v0, $s3, 0x3FF
    j .L80046448
     sra $v0, $v0, 6
.L80046418:
    sll $v1, $v1, 7
    andi $v0, $s2, 0x3
    sll $v0, $v0, 5
    or $v1, $v1, $v0
    andi $v0, $s1, 0x100
    sra $v0, $v0, 4
    or $v1, $v1, $v0
    andi $v0, $s3, 0x3FF
    sra $v0, $v0, 6
    or $v1, $v1, $v0
    andi $v0, $s1, 0x200
    sll $v0, $v0, 2
.L80046448:
    or $v0, $v1, $v0
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 8004646C GetClut
.section .text.GetClut, "ax", @progbits
.globl GetClut
GetClut:
    sll $v0, $a1, 6
    sra $a0, $a0, 4
    andi $a0, $a0, 0x3F
    or $v0, $v0, $a0
    jr $ra
     andi $v0, $v0, 0xFFFF

# @library main 80046484 DumpTPage
.section .text.DumpTPage, "ax", @progbits
.globl DumpTPage
DumpTPage:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    sw $ra, 0x1C($sp)
    jal GetGraphType
     addu $s0, $a0, $zero
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800464B8
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800464FC
     andi $v0, $s0, 0xFFFF
.L800464B8:
    lui $a0, %hi(D_80010EB0)
    addiu $a0, $a0, %lo(D_80010EB0)
    andi $v0, $s0, 0xFFFF
    srl $a1, $v0, 9
    andi $a1, $a1, 0x3
    srl $a2, $v0, 7
    andi $a2, $a2, 0x3
    sll $a3, $v0, 6
    andi $a3, $a3, 0x7C0
    sll $v0, $v0, 3
    lui $v1, %hi(D_80062A4C)
    lw $v1, %lo(D_80062A4C)($v1)
    andi $v0, $v0, 0x300
    jalr $v1
     sw $v0, 0x10($sp)
    j .L80046540
     nop
.L800464FC:
    lui $a0, %hi(D_80010EB0)
    addiu $a0, $a0, %lo(D_80010EB0)
    srl $a1, $v0, 7
    andi $a1, $a1, 0x3
    srl $a2, $v0, 5
    andi $a2, $a2, 0x3
    sll $a3, $v0, 6
    andi $a3, $a3, 0x7C0
    sll $v1, $v0, 4
    andi $v1, $v1, 0x100
    srl $v0, $v0, 2
    andi $v0, $v0, 0x200
    lui $t0, %hi(D_80062A4C)
    lw $t0, %lo(D_80062A4C)($t0)
    addu $v1, $v1, $v0
    jalr $t0
     sw $v1, 0x10($sp)
.L80046540:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046554 DumpClut
.section .text.DumpClut, "ax", @progbits
.globl DumpClut
DumpClut:
    addiu $sp, $sp, -0x18
    addu $a2, $a0, $zero
    andi $a1, $a2, 0x3F
    andi $a2, $a2, 0xFFFF
    lui $a0, %hi(D_80010EC8)
    addiu $a0, $a0, %lo(D_80010EC8)
    sll $a1, $a1, 4
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    sw $ra, 0x10($sp)
    jalr $v0
     srl $a2, $a2, 6
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80046594 NextPrim
.section .text.NextPrim, "ax", @progbits
.globl NextPrim
NextPrim:
    lui $v1, 0xFF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    lui $v1, 0x8000
    jr $ra
     or $v0, $v0, $v1

# @library main 800465B0 IsEndPrim
.section .text.IsEndPrim, "ax", @progbits
.globl IsEndPrim
IsEndPrim:
    lui $v1, 0xFF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    xor $v0, $v0, $v1
    jr $ra
     sltiu $v0, $v0, 0x1

# @library main 800465CC AddPrim
.section .text.AddPrim, "ax", @progbits
.globl AddPrim
AddPrim:
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $a3, 0xFF00
    lw $v1, 0x0($a1)
    lw $v0, 0x0($a0)
    and $v1, $v1, $a3
    and $v0, $v0, $a2
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $v0, 0x0($a0)
    and $a1, $a1, $a2
    and $v0, $v0, $a3
    or $v0, $v0, $a1
    jr $ra
     sw $v0, 0x0($a0)

# @library main 80046608 AddPrims
.section .text.AddPrims, "ax", @progbits
.globl AddPrims
AddPrims:
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0xFF00
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a0)
    and $v1, $v1, $t0
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
    lw $v0, 0x0($a0)
    and $a1, $a1, $a3
    and $v0, $v0, $t0
    or $v0, $v0, $a1
    jr $ra
     sw $v0, 0x0($a0)

# @library main 80046644 CatPrim
.section .text.CatPrim, "ax", @progbits
.globl CatPrim
CatPrim:
    lui $a2, 0xFF
    ori $a2, $a2, 0xFFFF
    lui $v1, 0xFF00
    lw $v0, 0x0($a0)
    and $a1, $a1, $a2
    and $v0, $v0, $v1
    or $v0, $v0, $a1
    jr $ra
     sw $v0, 0x0($a0)

# @library main 80046668 TermPrim
.section .text.TermPrim, "ax", @progbits
.globl TermPrim
TermPrim:
    lui $v1, 0xFF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    or $v0, $v0, $v1
    jr $ra
     sw $v0, 0x0($a0)

# @library main 80046680 SetSemiTrans
.section .text.SetSemiTrans, "ax", @progbits
.globl SetSemiTrans
SetSemiTrans:
    beq $a1, $zero, .L80046694
     nop
    lbu $v0, 0x7($a0)
    j .L800466A0
     ori $v0, $v0, 0x2
.L80046694:
    lbu $v0, 0x7($a0)
    nop
    andi $v0, $v0, 0xFD
.L800466A0:
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800466A8 SetShadeTex
.section .text.SetShadeTex, "ax", @progbits
.globl SetShadeTex
SetShadeTex:
    beq $a1, $zero, .L800466BC
     nop
    lbu $v0, 0x7($a0)
    j .L800466C8
     ori $v0, $v0, 0x1
.L800466BC:
    lbu $v0, 0x7($a0)
    nop
    andi $v0, $v0, 0xFE
.L800466C8:
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800466D0 SetPolyF3
.section .text.SetPolyF3, "ax", @progbits
.globl SetPolyF3
SetPolyF3:
    ori $v0, $zero, 0x4
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x20
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800466E4 SetPolyFT3
.section .text.SetPolyFT3, "ax", @progbits
.globl SetPolyFT3
SetPolyFT3:
    ori $v0, $zero, 0x7
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x24
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800466F8 SetPolyG3
.section .text.SetPolyG3, "ax", @progbits
.globl SetPolyG3
SetPolyG3:
    ori $v0, $zero, 0x6
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x30
    jr $ra
     sb $v0, 0x7($a0)

# @library main 8004670C SetPolyGT3
.section .text.SetPolyGT3, "ax", @progbits
.globl SetPolyGT3
SetPolyGT3:
    ori $v0, $zero, 0x9
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x34
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046720 SetPolyF4
.section .text.SetPolyF4, "ax", @progbits
.globl SetPolyF4
SetPolyF4:
    ori $v0, $zero, 0x5
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x28
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046734 SetPolyFT4
.section .text.SetPolyFT4, "ax", @progbits
.globl SetPolyFT4
SetPolyFT4:
    ori $v0, $zero, 0x9
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x2C
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046748 SetPolyG4
.section .text.SetPolyG4, "ax", @progbits
.globl SetPolyG4
SetPolyG4:
    ori $v0, $zero, 0x8
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x38
    jr $ra
     sb $v0, 0x7($a0)

# @library main 8004675C SetPolyGT4
.section .text.SetPolyGT4, "ax", @progbits
.globl SetPolyGT4
SetPolyGT4:
    ori $v0, $zero, 0xC
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x3C
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046770 SetSprt8
.section .text.SetSprt8, "ax", @progbits
.globl SetSprt8
SetSprt8:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x74
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046784 SetSprt16
.section .text.SetSprt16, "ax", @progbits
.globl SetSprt16
SetSprt16:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x7C
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046798 SetSprt
.section .text.SetSprt, "ax", @progbits
.globl SetSprt
SetSprt:
    ori $v0, $zero, 0x4
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x64
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800467AC SetTile1
.section .text.SetTile1, "ax", @progbits
.globl SetTile1
SetTile1:
    ori $v0, $zero, 0x2
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x68
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800467C0 SetTile8
.section .text.SetTile8, "ax", @progbits
.globl SetTile8
SetTile8:
    ori $v0, $zero, 0x2
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x70
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800467D4 SetTile16
.section .text.SetTile16, "ax", @progbits
.globl SetTile16
SetTile16:
    ori $v0, $zero, 0x2
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x78
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800467E8 SetTile
.section .text.SetTile, "ax", @progbits
.globl SetTile
SetTile:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x60
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800467FC SetLineF2
.section .text.SetLineF2, "ax", @progbits
.globl SetLineF2
SetLineF2:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x40
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046810 SetLineG2
.section .text.SetLineG2, "ax", @progbits
.globl SetLineG2
SetLineG2:
    ori $v0, $zero, 0x4
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x50
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046824 SetLineF3
.section .text.SetLineF3, "ax", @progbits
.globl SetLineF3
SetLineF3:
    lui $v1, 0x5555
    ori $v1, $v1, 0x5555
    ori $v0, $zero, 0x5
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x48
    sb $v0, 0x7($a0)
    jr $ra
     sw $v1, 0x14($a0)

# @library main 80046844 SetLineG3
.section .text.SetLineG3, "ax", @progbits
.globl SetLineG3
SetLineG3:
    lui $v1, 0x5555
    ori $v1, $v1, 0x5555
    ori $v0, $zero, 0x7
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x58
    sb $v0, 0x7($a0)
    jr $ra
     sw $v1, 0x1C($a0)

# @library main 80046864 SetLineF4
.section .text.SetLineF4, "ax", @progbits
.globl SetLineF4
SetLineF4:
    lui $v1, 0x5555
    ori $v1, $v1, 0x5555
    ori $v0, $zero, 0x6
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x4C
    sb $v0, 0x7($a0)
    jr $ra
     sw $v1, 0x18($a0)

# @library main 80046884 SetLineG4
.section .text.SetLineG4, "ax", @progbits
.globl SetLineG4
SetLineG4:
    lui $v1, 0x5555
    ori $v1, $v1, 0x5555
    ori $v0, $zero, 0x9
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x5C
    sb $v0, 0x7($a0)
    jr $ra
     sw $v1, 0x24($a0)

# @library main 800468A4 SetBlockFill
.section .text.SetBlockFill, "ax", @progbits
.globl SetBlockFill
SetBlockFill:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x2
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800468B8 SetPictureMove
.section .text.SetPictureMove, "ax", @progbits
.globl SetPictureMove
SetPictureMove:
    ori $v0, $zero, 0x5
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x1
    sb $v0, 0x7($a0)
    lui $v0, 0x8000
    jr $ra
     sw $v0, 0x8($a0)

# @library main 800468D4 MargePrim
.section .text.MargePrim, "ax", @progbits
.globl MargePrim
MargePrim:
    lbu $v0, 0x3($a0)
    lbu $v1, 0x3($a1)
    nop
    addu $v0, $v0, $v1
    addiu $v1, $v0, 0x1
    slti $v0, $v1, 0x21
    beq $v0, $zero, .L800468FC
     addu $v0, $zero, $zero
    j .L80046900
     sb $v1, 0x3($a0)
.L800468FC:
    addiu $v0, $zero, -0x1
.L80046900:
    jr $ra
     nop

# @library main 80046908 DumpDrawEnv
.section .text.DumpDrawEnv, "ax", @progbits
.globl DumpDrawEnv
DumpDrawEnv:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    lh $a1, 0x0($s0)
    lh $a2, 0x2($s0)
    lh $a3, 0x4($s0)
    lh $v0, 0x6($s0)
    lui $v1, %hi(D_80062A4C)
    lw $v1, %lo(D_80062A4C)($v1)
    lui $a0, %hi(D_80010ED8)
    addiu $a0, $a0, %lo(D_80010ED8)
    jalr $v1
     sw $v0, 0x10($sp)
    lh $a1, 0x8($s0)
    lh $a2, 0xA($s0)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    lui $a0, %hi(D_80010EF0)
    addiu $a0, $a0, %lo(D_80010EF0)
    jalr $v0
     nop
    lh $a1, 0xC($s0)
    lh $a2, 0xE($s0)
    lh $a3, 0x10($s0)
    lh $v0, 0x12($s0)
    lui $v1, %hi(D_80062A4C)
    lw $v1, %lo(D_80062A4C)($v1)
    lui $a0, %hi(D_80010F00)
    addiu $a0, $a0, %lo(D_80010F00)
    jalr $v1
     sw $v0, 0x10($sp)
    lbu $a1, 0x16($s0)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    lui $a0, %hi(D_80010F18)
    addiu $a0, $a0, %lo(D_80010F18)
    jalr $v0
     nop
    lbu $a1, 0x17($s0)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    lui $a0, %hi(D_80010F24)
    addiu $a0, $a0, %lo(D_80010F24)
    jalr $v0
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800469E8
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80046A2C
     nop
.L800469E8:
    lui $a0, %hi(D_80010EB0)
    addiu $a0, $a0, %lo(D_80010EB0)
    lhu $v0, 0x14($s0)
    lui $v1, %hi(D_80062A4C)
    lw $v1, %lo(D_80062A4C)($v1)
    srl $a1, $v0, 9
    andi $a1, $a1, 0x3
    srl $a2, $v0, 7
    andi $a2, $a2, 0x3
    sll $a3, $v0, 6
    andi $a3, $a3, 0x7C0
    sll $v0, $v0, 3
    andi $v0, $v0, 0x300
    jalr $v1
     sw $v0, 0x10($sp)
    j .L80046A74
     nop
.L80046A2C:
    lui $a0, %hi(D_80010EB0)
    addiu $a0, $a0, %lo(D_80010EB0)
    lhu $v0, 0x14($s0)
    lui $t0, %hi(D_80062A4C)
    lw $t0, %lo(D_80062A4C)($t0)
    srl $a1, $v0, 7
    andi $a1, $a1, 0x3
    srl $a2, $v0, 5
    andi $a2, $a2, 0x3
    sll $a3, $v0, 6
    andi $a3, $a3, 0x7C0
    sll $v1, $v0, 4
    andi $v1, $v1, 0x100
    srl $v0, $v0, 2
    andi $v0, $v0, 0x200
    addu $v1, $v1, $v0
    jalr $t0
     sw $v1, 0x10($sp)
.L80046A74:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046A88 DumpDispEnv
.section .text.DumpDispEnv, "ax", @progbits
.globl DumpDispEnv
DumpDispEnv:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x1C($sp)
    lh $a1, 0x0($s0)
    lh $a2, 0x2($s0)
    lh $a3, 0x4($s0)
    lh $v0, 0x6($s0)
    lui $v1, %hi(D_80062A4C)
    lw $v1, %lo(D_80062A4C)($v1)
    lui $a0, %hi(D_80010F30)
    addiu $a0, $a0, %lo(D_80010F30)
    jalr $v1
     sw $v0, 0x10($sp)
    lh $a1, 0x8($s0)
    lh $a2, 0xA($s0)
    lh $a3, 0xC($s0)
    lh $v0, 0xE($s0)
    lui $v1, %hi(D_80062A4C)
    lw $v1, %lo(D_80062A4C)($v1)
    lui $a0, %hi(D_80010F4C)
    addiu $a0, $a0, %lo(D_80010F4C)
    jalr $v1
     sw $v0, 0x10($sp)
    lbu $a1, 0x10($s0)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    lui $a0, %hi(D_80010F68)
    addiu $a0, $a0, %lo(D_80010F68)
    jalr $v0
     nop
    lbu $a1, 0x11($s0)
    lui $v0, %hi(D_80062A4C)
    lw $v0, %lo(D_80062A4C)($v0)
    lui $a0, %hi(D_80010F74)
    addiu $a0, $a0, %lo(D_80010F74)
    jalr $v0
     nop
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046B34 OpenTIM
.section .text.OpenTIM, "ax", @progbits
.globl OpenTIM
OpenTIM:
    lui $at, %hi(D_800704F8)
    sw $a0, %lo(D_800704F8)($at)
    jr $ra
     addu $v0, $zero, $zero

# @library main 80046B44 ReadTIM
.section .text.ReadTIM, "ax", @progbits
.globl ReadTIM
ReadTIM:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(D_800704F8)
    lw $a0, %lo(D_800704F8)($a0)
    sw $ra, 0x14($sp)
    jal func_80046E98
     addu $a1, $s0, $zero
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L80046B94
     sll $v1, $v1, 2
    lui $a0, %hi(D_800704F8)
    lw $a0, %lo(D_800704F8)($a0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_800704F8)
    sw $v1, %lo(D_800704F8)($at)
    j .L80046B98
     addu $v0, $s0, $zero
.L80046B94:
    addu $v0, $zero, $zero
.L80046B98:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80046BAC OpenTMD
.section .text.OpenTMD, "ax", @progbits
.globl OpenTMD
OpenTMD:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(D_80070500)
    addiu $v0, $v0, %lo(D_80070500)
    lui $a2, %hi(D_80070504)
    addiu $a2, $a2, %lo(D_80070504)
    lui $a3, %hi(D_800704FC)
    addiu $a3, $a3, %lo(D_800704FC)
    sw $ra, 0x18($sp)
    jal func_80046FB8
     sw $v0, 0x10($sp)
    lui $at, %hi(D_80070508)
    sw $v0, %lo(D_80070508)($at)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046BEC ReadTMD
.section .text.ReadTMD, "ax", @progbits
.globl ReadTMD
ReadTMD:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(D_80070504)
    lw $a0, %lo(D_80070504)($a0)
    sw $ra, 0x14($sp)
    jal func_80047150
     addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    bltz $a2, .L80046E84
     addu $v0, $zero, $zero
    lui $a1, %hi(D_800704FC)
    lw $a1, %lo(D_800704FC)($a1)
    lhu $v0, 0x70($s0)
    lui $a0, %hi(D_80070500)
    lw $a0, %lo(D_80070500)($a0)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sw $a1, 0x60($s0)
    sw $a0, 0x64($s0)
    lhu $v1, 0x0($v0)
    lhu $v0, 0x70($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x40($s0)
    lhu $v1, 0x2($v0)
    lhu $v0, 0x70($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x42($s0)
    lhu $v1, 0x4($v0)
    lhu $v0, 0x72($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x44($s0)
    lhu $v1, 0x0($v0)
    lhu $v0, 0x72($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x48($s0)
    lhu $v1, 0x2($v0)
    lhu $v0, 0x72($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x4A($s0)
    lhu $v1, 0x4($v0)
    lhu $v0, 0x74($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x4C($s0)
    lhu $v1, 0x0($v0)
    lhu $v0, 0x74($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x50($s0)
    lhu $v1, 0x2($v0)
    lhu $v0, 0x74($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x52($s0)
    lhu $v1, 0x76($s0)
    lhu $v0, 0x4($v0)
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sh $v0, 0x54($s0)
    lui $v0, %hi(D_80070504)
    lw $v0, %lo(D_80070504)($v0)
    lhu $v1, 0x0($v1)
    addu $v0, $a2, $v0
    lui $at, %hi(D_80070504)
    sw $v0, %lo(D_80070504)($at)
    sh $v1, 0x58($s0)
    lhu $v0, 0x76($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    lhu $v1, 0x2($v0)
    lhu $v0, 0x76($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    sh $v1, 0x5A($s0)
    lhu $v1, 0x4($v0)
    lhu $v0, 0x68($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x5C($s0)
    lhu $v1, 0x0($v0)
    lhu $v0, 0x68($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x20($s0)
    lhu $v1, 0x2($v0)
    lhu $v0, 0x68($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x22($s0)
    lhu $v1, 0x4($v0)
    lhu $v0, 0x6A($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x24($s0)
    lhu $v1, 0x0($v0)
    lhu $v0, 0x6A($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x28($s0)
    lhu $v1, 0x2($v0)
    lhu $v0, 0x6A($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x2A($s0)
    lhu $v1, 0x4($v0)
    lhu $v0, 0x6C($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x2C($s0)
    lhu $v1, 0x0($v0)
    lhu $v0, 0x6C($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x30($s0)
    lhu $v1, 0x2($v0)
    lhu $v0, 0x6C($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x32($s0)
    lhu $v1, 0x4($v0)
    lhu $v0, 0x6E($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x34($s0)
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x38($s0)
    lhu $v0, 0x6E($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    lhu $v1, 0x2($v0)
    lhu $v0, 0x6E($s0)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a1
    sh $v1, 0x3A($s0)
    lhu $v1, 0x4($v0)
    addu $v0, $s0, $zero
    sh $v1, 0x3C($v0)
.L80046E84:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80046E98 func_80046E98
.section .text.func_80046E98, "ax", @progbits
.globl func_80046E98
func_80046E98:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x10
    beq $v1, $v0, .L80046ECC
     addiu $s0, $s0, 0x4
    j .L80046F9C
     addiu $v0, $zero, -0x1
.L80046ECC:
    lw $v0, 0x0($s0)
    addiu $s0, $s0, 0x4
    jal GetGraphDebug
     sw $v0, 0x0($s1)
    ori $s2, $zero, 0x2
    bne $v0, $s2, .L80046EF8
     nop
    lui $a0, %hi(D_80010F80)
    addiu $a0, $a0, %lo(D_80010F80)
    jal printf
     ori $a1, $zero, 0x10
.L80046EF8:
    jal GetGraphDebug
     nop
    bne $v0, $s2, .L80046F1C
     nop
    lw $a1, 0x0($s1)
    lui $a0, %hi(D_80010F8C)
    addiu $a0, $a0, %lo(D_80010F8C)
    jal printf
     nop
.L80046F1C:
    jal GetGraphDebug
     nop
    bne $v0, $s2, .L80046F3C
     nop
    lui $a0, %hi(D_80010F98)
    addiu $a0, $a0, %lo(D_80010F98)
    jal printf
     addu $a1, $s0, $zero
.L80046F3C:
    lw $v0, 0x0($s1)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L80046F70
     addiu $v0, $s0, 0x4
    lw $v1, 0x0($s0)
    sw $v0, 0x4($s1)
    addiu $v0, $s0, 0xC
    sw $v0, 0x8($s1)
    srl $a0, $v1, 2
    sll $v0, $a0, 2
    j .L80046F7C
     addu $s0, $s0, $v0
.L80046F70:
    addu $a0, $zero, $zero
    sw $zero, 0x4($s1)
    sw $zero, 0x8($s1)
.L80046F7C:
    lw $v0, 0x0($s0)
    addiu $v1, $s0, 0x4
    sw $v1, 0xC($s1)
    addiu $v1, $s0, 0xC
    sw $v1, 0x10($s1)
    srl $v0, $v0, 2
    addiu $v0, $v0, 0x2
    addu $v0, $a0, $v0
.L80046F9C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046FB8 func_80046FB8
.section .text.func_80046FB8, "ax", @progbits
.globl func_80046FB8
func_80046FB8:
    addiu $sp, $sp, -0x38
    sw $s6, 0x30($sp)
    lw $s6, 0x48($sp)
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    sw $s5, 0x2C($sp)
    addu $s5, $a2, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a3, $zero
    sw $ra, 0x34($sp)
    sw $s3, 0x24($sp)
    jal GetGraphDebug
     sw $s2, 0x20($sp)
    ori $s3, $zero, 0x2
    bne $v0, $s3, .L80047010
     addiu $s2, $s0, 0xC
    lui $a0, %hi(D_80010FA8)
    addiu $a0, $a0, %lo(D_80010FA8)
    jal printf
     nop
.L80047010:
    jal GetGraphDebug
     nop
    bne $v0, $s3, .L80047040
     nop
    sw $s1, 0x10($sp)
    lw $a1, 0x0($s0)
    lw $a2, 0x4($s0)
    lw $a3, 0x8($s0)
    lui $a0, %hi(D_80010FBC)
    addiu $a0, $a0, %lo(D_80010FBC)
    jal printf
     nop
.L80047040:
    jal GetGraphDebug
     nop
    bne $v0, $s3, .L80047074
     sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a1, 0x0($v0)
    lw $a2, 0x4($v0)
    lui $a0, %hi(D_80010FE4)
    addiu $a0, $a0, %lo(D_80010FE4)
    jal printf
     nop
.L80047074:
    jal GetGraphDebug
     nop
    bne $v0, $s3, .L800470A8
     sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a1, 0x8($v0)
    lw $a2, 0xC($v0)
    lui $a0, %hi(D_80010FFC)
    addiu $a0, $a0, %lo(D_80010FFC)
    jal printf
     nop
.L800470A8:
    jal GetGraphDebug
     nop
    bne $v0, $s3, .L800470E4
     sll $v1, $s1, 3
    sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a1, 0x10($v0)
    lw $a2, 0x14($v0)
    lui $a0, %hi(D_80011014)
    addiu $a0, $a0, %lo(D_80011014)
    jal printf
     nop
    sll $v1, $s1, 3
.L800470E4:
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    addu $v1, $v1, $s2
    lw $v0, 0x0($v1)
    nop
    addu $v0, $s2, $v0
    sw $v0, 0x0($s4)
    lw $v0, 0x8($v1)
    nop
    addu $v0, $s2, $v0
    sw $v0, 0x0($s6)
    lw $v0, 0x10($v1)
    nop
    addu $v0, $s2, $v0
    sw $v0, 0x0($s5)
    lw $v0, 0x14($v1)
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

# @library main 80047150 func_80047150
.section .text.func_80047150, "ax", @progbits
.globl func_80047150
func_80047150:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    sw $ra, 0x18($sp)
    jal memset
     ori $a2, $zero, 0x4
    lui $v1, 0xFDFF
    ori $v1, $v1, 0xFFFF
    lui $a0, 0x2D01
    lw $v0, 0x0($s0)
    ori $a0, $a0, 0x709
    and $v1, $v0, $v1
    beq $v1, $a0, .L80047FDC
     sw $v0, 0x0($s1)
    sltu $v0, $a0, $v1
    bne $v0, $zero, .L80047240
     lui $v0, 0x3501
    lui $v0, 0x2501
    ori $v0, $v0, 0x607
    beq $v1, $v0, .L800477AC
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L80047200
     lui $v0, 0x2901
    lui $v0, 0x2101
    ori $v0, $v0, 0x304
    beq $v1, $v0, .L8004763C
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L800471EC
     lui $v0, 0x2400
    lui $v0, 0x2000
    ori $v0, $v0, 0x304
    beq $v1, $v0, .L800472E4
     lui $v0, 0xFDFF
    j .L8004829C
     nop
.L800471EC:
    ori $v0, $v0, 0x507
    beq $v1, $v0, .L8004749C
     lui $v0, 0xFDFF
    j .L8004829C
     nop
.L80047200:
    ori $v0, $v0, 0x305
    beq $v1, $v0, .L80047E0C
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L8004722C
     lui $v0, 0x2C00
    lui $v0, 0x2800
    ori $v0, $v0, 0x405
    beq $v1, $v0, .L800479DC
     lui $v0, 0xFDFF
    j .L8004829C
     nop
.L8004722C:
    ori $v0, $v0, 0x709
    beq $v1, $v0, .L80047C0C
     lui $v0, 0xFDFF
    j .L8004829C
     nop
.L80047240:
    ori $v0, $v0, 0x809
    beq $v1, $v0, .L800478C4
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L80047298
     lui $v0, 0x3901
    lui $v0, 0x3101
    ori $v0, $v0, 0x506
    beq $v1, $v0, .L800476F4
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L80047284
     lui $v0, 0x3400
    lui $v0, 0x3000
    ori $v0, $v0, 0x406
    beq $v1, $v0, .L800473C0
     lui $v0, 0xFDFF
    j .L8004829C
     nop
.L80047284:
    ori $v0, $v0, 0x609
    beq $v1, $v0, .L8004756C
     lui $v0, 0xFDFF
    j .L8004829C
     nop
.L80047298:
    ori $v0, $v0, 0x608
    beq $v1, $v0, .L80047EF4
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L800472C4
     lui $v0, 0x3C00
    lui $v0, 0x3800
    ori $v0, $v0, 0x508
    beq $v1, $v0, .L80047AF4
     lui $v0, 0xFDFF
    j .L8004829C
     nop
.L800472C4:
    ori $v0, $v0, 0x80C
    beq $v1, $v0, .L80047D0C
     lui $v0, 0x3D01
    ori $v0, $v0, 0xA0C
    beq $v1, $v0, .L8004813C
     lui $v0, 0xFDFF
    j .L8004829C
     nop
.L800472E4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047308
     nop
    lui $a0, %hi(D_8001102C)
    addiu $a0, $a0, %lo(D_8001102C)
    jal printf
     nop
.L80047308:
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xE($s1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x70($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x72($s1)
    lhu $v1, 0x8($s0)
    ori $v0, $zero, 0x10
    j .L800482B8
     sh $v1, 0x74($s1)
.L800473C0:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800473E4
     nop
    lui $a0, %hi(D_80011034)
    addiu $a0, $a0, %lo(D_80011034)
    jal printf
     nop
.L800473E4:
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xE($s1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x12($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x70($s1)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0x72($s1)
    lhu $v1, 0x10($s0)
    ori $v0, $zero, 0x14
    j .L800482B8
     sh $v1, 0x74($s1)
.L8004749C:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800474C0
     nop
    lui $a0, %hi(D_8001103C)
    addiu $a0, $a0, %lo(D_8001103C)
    jal printf
     nop
.L800474C0:
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x16($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x18($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x19($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x1A($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x1B($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x1C($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x1D($s1)
    lhu $v0, 0x12($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x70($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x72($s1)
    lhu $v1, 0x10($s0)
    ori $v0, $zero, 0x18
    j .L800482B8
     sh $v1, 0x74($s1)
.L8004756C:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047590
     nop
    lui $a0, %hi(D_80011044)
    addiu $a0, $a0, %lo(D_80011044)
    jal printf
     nop
.L80047590:
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x16($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x18($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x19($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x1A($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x1B($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x1C($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x1D($s1)
    lhu $v0, 0x12($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x1A($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x70($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x72($s1)
    lhu $v1, 0x18($s0)
    ori $v0, $zero, 0x1C
    j .L800482B8
     sh $v1, 0x74($s1)
.L8004763C:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047660
     nop
    lui $a0, %hi(D_8001104C)
    addiu $a0, $a0, %lo(D_8001104C)
    jal printf
     nop
.L80047660:
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xE($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v1, 0xC($s0)
    ori $v0, $zero, 0x10
    j .L800482B8
     sh $v1, 0x6C($s1)
.L800476F4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047718
     nop
    lui $a0, %hi(D_80011050)
    addiu $a0, $a0, %lo(D_80011050)
    jal printf
     nop
.L80047718:
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0xA($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0xE($s0)
    nop
    sb $v0, 0xE($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x12($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v1, 0x14($s0)
    ori $v0, $zero, 0x18
    j .L800482B8
     sh $v1, 0x6C($s1)
.L800477AC:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800477D0
     nop
    lui $a0, %hi(D_80011054)
    addiu $a0, $a0, %lo(D_80011054)
    jal printf
     nop
.L800477D0:
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x16($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x18($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x19($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x1A($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x1B($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x1C($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x1D($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x12($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x12($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x12($s0)
    nop
    sb $v0, 0xE($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v1, 0x18($s0)
    ori $v0, $zero, 0x1C
    j .L800482B8
     sh $v1, 0x6C($s1)
.L800478C4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800478E8
     nop
    lui $a0, %hi(D_8001105C)
    addiu $a0, $a0, %lo(D_8001105C)
    jal printf
     nop
.L800478E8:
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x16($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x18($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x19($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x1A($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x1B($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x1C($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x1D($s1)
    lhu $v0, 0x1C($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x1E($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x20($s0)
    nop
    sh $v0, 0x6C($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x12($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x14($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x15($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x16($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x18($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x19($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v1, 0x1A($s0)
    ori $v0, $zero, 0x24
    j .L800482B8
     sb $v1, 0xE($s1)
.L800479DC:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047A00
     nop
    lui $a0, %hi(D_80011064)
    addiu $a0, $a0, %lo(D_80011064)
    jal printf
     nop
.L80047A00:
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xE($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x10($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x11($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x12($s1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x6E($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x70($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x72($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x74($s1)
    lhu $v1, 0x8($s0)
    ori $v0, $zero, 0x14
    j .L800482B8
     sh $v1, 0x76($s1)
.L80047AF4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047B18
     nop
    lui $a0, %hi(D_8001106C)
    addiu $a0, $a0, %lo(D_8001106C)
    jal printf
     nop
.L80047B18:
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xE($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x10($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x11($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x12($s1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0xE($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x12($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x6E($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x70($s1)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0x72($s1)
    lhu $v0, 0x10($s0)
    nop
    sh $v0, 0x74($s1)
    lhu $v1, 0x14($s0)
    ori $v0, $zero, 0x18
    j .L800482B8
     sh $v1, 0x76($s1)
.L80047C0C:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047C30
     nop
    lui $a0, %hi(D_80011074)
    addiu $a0, $a0, %lo(D_80011074)
    jal printf
     nop
.L80047C30:
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x16($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x18($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x19($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x1A($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x1B($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x1C($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x1D($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x1E($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0x1F($s1)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x18($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x1A($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x1C($s0)
    nop
    sh $v0, 0x6E($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x70($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x72($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x74($s1)
    lhu $v1, 0x14($s0)
    ori $v0, $zero, 0x20
    j .L800482B8
     sh $v1, 0x76($s1)
.L80047D0C:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047D30
     nop
    lui $a0, %hi(D_8001107C)
    addiu $a0, $a0, %lo(D_8001107C)
    jal printf
     nop
.L80047D30:
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x16($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x18($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x19($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x1A($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x1B($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x1C($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x1D($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x1E($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0x1F($s1)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x1A($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x1E($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x22($s0)
    nop
    sh $v0, 0x6E($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x70($s1)
    lhu $v0, 0x18($s0)
    nop
    sh $v0, 0x72($s1)
    lhu $v0, 0x1C($s0)
    nop
    sh $v0, 0x74($s1)
    lhu $v1, 0x20($s0)
    ori $v0, $zero, 0x24
    j .L800482B8
     sh $v1, 0x76($s1)
.L80047E0C:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047E30
     nop
    lui $a0, %hi(D_80011084)
    addiu $a0, $a0, %lo(D_80011084)
    jal printf
     nop
.L80047E30:
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0xE($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x10($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x11($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x12($s1)
    lhu $v0, 0x8($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0xC($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v1, 0xE($s0)
    ori $v0, $zero, 0x10
    j .L800482B8
     sh $v1, 0x6E($s1)
.L80047EF4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047F18
     nop
    lui $a0, %hi(D_80011088)
    addiu $a0, $a0, %lo(D_80011088)
    jal printf
     nop
.L80047F18:
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x6($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0xA($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0xE($s0)
    nop
    sb $v0, 0xE($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x10($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0x11($s1)
    lbu $v0, 0x12($s0)
    nop
    sb $v0, 0x12($s1)
    lhu $v0, 0x14($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x18($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v1, 0x1A($s0)
    ori $v0, $zero, 0x1C
    j .L800482B8
     sh $v1, 0x6E($s1)
.L80047FDC:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80048000
     nop
    lui $a0, %hi(D_8001108C)
    addiu $a0, $a0, %lo(D_8001108C)
    jal printf
     nop
.L80048000:
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x16($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x18($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x19($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x1A($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x1B($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x1C($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x1D($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x1E($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0x1F($s1)
    lbu $v0, 0x14($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x15($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x16($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x14($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x15($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x16($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x14($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x15($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x16($s0)
    nop
    sb $v0, 0xE($s1)
    lbu $v0, 0x14($s0)
    nop
    sb $v0, 0x10($s1)
    lbu $v0, 0x15($s0)
    nop
    sb $v0, 0x11($s1)
    lbu $v0, 0x16($s0)
    nop
    sb $v0, 0x12($s1)
    lhu $v0, 0x18($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x1A($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x1C($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v1, 0x1E($s0)
    ori $v0, $zero, 0x20
    j .L800482B8
     sh $v1, 0x6E($s1)
.L8004813C:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80048160
     nop
    lui $a0, %hi(D_80011094)
    addiu $a0, $a0, %lo(D_80011094)
    jal printf
     nop
.L80048160:
    lhu $v0, 0xA($s0)
    nop
    sh $v0, 0x14($s1)
    lhu $v0, 0x6($s0)
    nop
    sh $v0, 0x16($s1)
    lbu $v0, 0x4($s0)
    nop
    sb $v0, 0x18($s1)
    lbu $v0, 0x5($s0)
    nop
    sb $v0, 0x19($s1)
    lbu $v0, 0x8($s0)
    nop
    sb $v0, 0x1A($s1)
    lbu $v0, 0x9($s0)
    nop
    sb $v0, 0x1B($s1)
    lbu $v0, 0xC($s0)
    nop
    sb $v0, 0x1C($s1)
    lbu $v0, 0xD($s0)
    nop
    sb $v0, 0x1D($s1)
    lbu $v0, 0x10($s0)
    nop
    sb $v0, 0x1E($s1)
    lbu $v0, 0x11($s0)
    nop
    sb $v0, 0x1F($s1)
    lhu $v0, 0x24($s0)
    nop
    sh $v0, 0x68($s1)
    lhu $v0, 0x26($s0)
    nop
    sh $v0, 0x6A($s1)
    lhu $v0, 0x28($s0)
    nop
    sh $v0, 0x6C($s1)
    lhu $v0, 0x2A($s0)
    nop
    sh $v0, 0x6E($s1)
    lbu $v0, 0x14($s0)
    nop
    sb $v0, 0x4($s1)
    lbu $v0, 0x15($s0)
    nop
    sb $v0, 0x5($s1)
    lbu $v0, 0x16($s0)
    nop
    sb $v0, 0x6($s1)
    lbu $v0, 0x18($s0)
    nop
    sb $v0, 0x8($s1)
    lbu $v0, 0x19($s0)
    nop
    sb $v0, 0x9($s1)
    lbu $v0, 0x1A($s0)
    nop
    sb $v0, 0xA($s1)
    lbu $v0, 0x1C($s0)
    nop
    sb $v0, 0xC($s1)
    lbu $v0, 0x1D($s0)
    nop
    sb $v0, 0xD($s1)
    lbu $v0, 0x1E($s0)
    nop
    sb $v0, 0xE($s1)
    lbu $v0, 0x20($s0)
    nop
    sb $v0, 0x10($s1)
    lbu $v0, 0x21($s0)
    nop
    sb $v0, 0x11($s1)
    lbu $v1, 0x22($s0)
    ori $v0, $zero, 0x2C
    j .L800482B8
     sb $v1, 0x12($s1)
.L8004829C:
    ori $v0, $v0, 0xFFFF
    lw $a1, 0x0($s1)
    lui $a0, %hi(D_8001109C)
    addiu $a0, $a0, %lo(D_8001109C)
    jal printf
     and $a1, $a1, $v0
    addiu $v0, $zero, -0x1
.L800482B8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800482D0 memset
.section .text.memset, "ax", @progbits
.globl memset
memset:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x2B

# @library main 800482E0 BreakDraw
.section .text.BreakDraw, "ax", @progbits
.globl BreakDraw
BreakDraw:
    lui $a0, %hi(D_80062B78)
    lw $a0, %lo(D_80062B78)($a0)
    addiu $sp, $sp, -0x8
    lw $v0, 0x0($a0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L8004836C
     addu $v0, $zero, $zero
    lw $v0, 0x0($a0)
    ori $v1, $zero, 0x4
    andi $v0, $v0, 0x700
    srl $v0, $v0, 8
    bne $v0, $v1, .L8004836C
     addiu $v0, $zero, -0x1
    lui $v1, 0xFEFF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lui $v0, %hi(D_80062B78)
    lw $v0, %lo(D_80062B78)($v0)
    lui $v1, %hi(D_80062B70)
    lw $v1, %lo(D_80062B70)($v1)
    lw $v0, 0x0($v0)
    nop
    sw $v0, 0x0($sp)
    lw $v0, 0x0($v1)
    lui $v1, 0xFF
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    beq $v0, $v1, .L8004836C
     addu $v0, $zero, $zero
    lw $v0, 0x0($sp)
.L8004836C:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80048378 IsIdleGPU
.section .text.IsIdleGPU, "ax", @progbits
.globl IsIdleGPU
IsIdleGPU:
    lui $a2, %hi(D_80062B80)
    lw $a2, %lo(D_80062B80)($a2)
    addu $a1, $zero, $zero
    lw $v0, 0x0($a2)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L800483D0
     addu $v0, $zero, $zero
    addu $v1, $a2, $zero
    lui $a2, 0x400
    addu $v0, $a1, $zero
.L800483A4:
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800483B8
     addiu $a1, $a1, 0x1
    j .L800483D0
     addiu $v0, $zero, -0x1
.L800483B8:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a2
    beq $v0, $zero, .L800483A4
     addu $v0, $a1, $zero
    addu $v0, $zero, $zero
.L800483D0:
    jr $ra
     nop

# @library main 800483D8 ContinueDraw
.section .text.ContinueDraw, "ax", @progbits
.globl ContinueDraw
ContinueDraw:
    addu $t0, $a0, $zero
    addu $t1, $a1, $zero
    lui $a0, 0x1000
    ori $a0, $a0, 0x2
    lui $a1, 0xF
    ori $a1, $a1, 0xFFFF
    ori $v0, $zero, 0x5
    lui $a2, 0x1000
    lui $v1, %hi(D_80062B80)
    lw $v1, %lo(D_80062B80)($v1)
    ori $a2, $a2, 0x3
    lui $at, %hi(D_80095C47)
    sb $v0, %lo(D_80095C47)($at)
    sw $a0, 0x0($v1)
    lui $v0, %hi(D_80062B7C)
    lw $v0, %lo(D_80062B7C)($v0)
    lui $v1, 0xE200
    lw $v0, 0x0($v0)
    lui $a0, %hi(D_80062B80)
    lw $a0, %lo(D_80062B80)($a0)
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    lui $at, %hi(D_80095C48)
    sw $v0, %lo(D_80095C48)($at)
    sw $a2, 0x0($a0)
    lui $a2, 0x1000
    ori $a2, $a2, 0x4
    lui $v0, %hi(D_80062B7C)
    lw $v0, %lo(D_80062B7C)($v0)
    lui $v1, 0xE300
    lw $v0, 0x0($v0)
    lui $a0, %hi(D_80062B80)
    lw $a0, %lo(D_80062B80)($a0)
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    lui $at, %hi(D_80095C4C)
    sw $v0, %lo(D_80095C4C)($at)
    sw $a2, 0x0($a0)
    lui $a2, 0x1000
    ori $a2, $a2, 0x5
    lui $v0, %hi(D_80062B7C)
    lw $v0, %lo(D_80062B7C)($v0)
    lui $v1, 0xE400
    lw $v0, 0x0($v0)
    lui $a0, %hi(D_80062B80)
    lw $a0, %lo(D_80062B80)($a0)
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    lui $v1, 0x7F
    lui $at, %hi(D_80095C50)
    sw $v0, %lo(D_80095C50)($at)
    sw $a2, 0x0($a0)
    lui $v0, %hi(D_80062B7C)
    lw $v0, %lo(D_80062B7C)($v0)
    ori $v1, $v1, 0xFFFF
    lw $v0, 0x0($v0)
    lui $a0, %hi(D_80062B80)
    lw $a0, %lo(D_80062B80)($a0)
    and $v0, $v0, $v1
    lui $v1, 0xE500
    or $v0, $v0, $v1
    lui $at, %hi(D_80095C54)
    sw $v0, %lo(D_80095C54)($at)
    lw $v0, 0x0($a0)
    lui $a0, 0xFF
    lui $v1, 0xE100
    ori $a0, $a0, 0xFFFF
    andi $v0, $v0, 0x7FF
    or $v0, $v0, $v1
    lui $at, %hi(D_80095C58)
    sw $v0, %lo(D_80095C58)($at)
    lw $v0, 0x0($t0)
    lui $v1, 0x8000
    and $v0, $v0, $a0
    or $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $a0
    beq $v0, $a0, .L80048558
     addu $a3, $t0, $zero
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $a0, 0x8000
.L80048524:
    lw $v0, 0x0($a3)
    nop
    and $v0, $v0, $v1
    or $a3, $v0, $a0
    lw $v0, 0x0($a3)
    nop
    and $v0, $v0, $v1
    or $v0, $v0, $a0
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $v1, .L80048524
     nop
.L80048558:
    beq $t1, $zero, .L80048588
     lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, %hi(D_80095C44)
    addiu $a1, $a1, %lo(D_80095C44)
    lui $v1, 0xFF00
    lw $v0, 0x0($a1)
    and $a0, $t1, $a0
    and $v0, $v0, $v1
    or $v0, $v0, $a0
    j .L800485B4
     sw $v0, 0x0($a1)
.L80048588:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a2, %hi(D_80095C44)
    addiu $a2, $a2, %lo(D_80095C44)
    lui $a0, 0xFF00
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a3)
    and $v1, $v1, $a0
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
.L800485B4:
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0x400
    ori $a1, $a1, 0x2
    lw $v1, 0x0($a3)
    lui $v0, 0xFF00
    and $v1, $v1, $v0
    lui $v0, %hi(D_80095C44)
    addiu $v0, $v0, %lo(D_80095C44)
    and $v0, $v0, $a0
    lui $a0, %hi(D_80062B80)
    lw $a0, %lo(D_80062B80)($a0)
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    sw $a1, 0x0($a0)
    lui $v0, %hi(D_80062B70)
    lw $v0, %lo(D_80062B70)($v0)
    nop
    sw $t0, 0x0($v0)
    lui $v0, %hi(D_80062B74)
    lw $v0, %lo(D_80062B74)($v0)
    lui $v1, 0x100
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80062B78)
    lw $v0, %lo(D_80062B78)($v0)
    ori $v1, $v1, 0x401
    sw $v1, 0x0($v0)
    jr $ra
     nop

# @library main 80048628 func_80048628
.section .text.func_80048628, "ax", @progbits
.globl func_80048628
func_80048628:
    addu $t0, $a0, $zero
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x2
    lui $a0, 0xFF
    lui $v1, %hi(D_80062B80)
    lw $v1, %lo(D_80062B80)($v1)
    ori $a0, $a0, 0xFFFF
    lui $at, %hi(D_80095C47)
    sb $v0, %lo(D_80095C47)($at)
    lw $v0, 0x0($v1)
    lui $v1, 0xE100
    lui $at, %hi(D_80095C4C)
    sw $zero, %lo(D_80095C4C)($at)
    andi $v0, $v0, 0x7FF
    or $v0, $v0, $v1
    lui $at, %hi(D_80095C48)
    sw $v0, %lo(D_80095C48)($at)
    lw $v0, 0x0($t0)
    lui $v1, 0x8000
    and $v0, $v0, $a0
    or $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $a0
    beq $v0, $a0, .L800486D0
     addu $a3, $t0, $zero
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $a0, 0x8000
.L8004869C:
    lw $v0, 0x0($a3)
    nop
    and $v0, $v0, $v1
    or $a3, $v0, $a0
    lw $v0, 0x0($a3)
    nop
    and $v0, $v0, $v1
    or $v0, $v0, $a0
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $v1, .L8004869C
     nop
.L800486D0:
    beq $a2, $zero, .L80048700
     lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, %hi(D_80095C44)
    addiu $a1, $a1, %lo(D_80095C44)
    lui $v1, 0xFF00
    lw $v0, 0x0($a1)
    and $a0, $a2, $a0
    and $v0, $v0, $v1
    or $v0, $v0, $a0
    j .L8004872C
     sw $v0, 0x0($a1)
.L80048700:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a2, %hi(D_80095C44)
    addiu $a2, $a2, %lo(D_80095C44)
    lui $a0, 0xFF00
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a3)
    and $v1, $v1, $a0
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
.L8004872C:
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0x400
    ori $a1, $a1, 0x2
    lw $v1, 0x0($a3)
    lui $v0, 0xFF00
    and $v1, $v1, $v0
    lui $v0, %hi(D_80095C44)
    addiu $v0, $v0, %lo(D_80095C44)
    and $v0, $v0, $a0
    lui $a0, %hi(D_80062B80)
    lw $a0, %lo(D_80062B80)($a0)
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    sw $a1, 0x0($a0)
    lui $v0, %hi(D_80062B70)
    lw $v0, %lo(D_80062B70)($v0)
    nop
    sw $t0, 0x0($v0)
    lui $v0, %hi(D_80062B74)
    lw $v0, %lo(D_80062B74)($v0)
    lui $v1, 0x100
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80062B78)
    lw $v0, %lo(D_80062B78)($v0)
    ori $v1, $v1, 0x401
    sw $v1, 0x0($v0)
    jr $ra
     nop

# @library main 800487A0 _card_info
.section .text._card_info, "ax", @progbits
.globl _card_info
_card_info:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0xAB

# @library main 800487B4 func_800487B4
.section .text.func_800487B4, "ax", @progbits
.globl func_800487B4
func_800487B4:
    jr $t2
     addiu $t1, $zero, 0xAC

# @library main 800487C4 func_800487C4
.section .text.func_800487C4, "ax", @progbits
.globl func_800487C4
func_800487C4:
    jr $t2
     addiu $t1, $zero, 0xAD

# @library main 800487D0 _card_clear
.section .text._card_clear, "ax", @progbits
.globl _card_clear
_card_clear:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal _new_card
     addu $s0, $a0, $zero
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3F
    jal _card_write
     addu $a2, $zero, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80048808 _card_write
.section .text._card_write, "ax", @progbits
.globl _card_write
_card_write:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x4E

# @library main 80048818 _new_card
.section .text._new_card, "ax", @progbits
.globl _new_card
_new_card:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x50

# @library main 80048828 InitCARD
.section .text.InitCARD, "ax", @progbits
.globl InitCARD
InitCARD:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal ChangeClearPAD
     addu $a0, $zero, $zero
    jal EnterCriticalSection
     nop
    jal InitCARD2
     addu $a0, $s0, $zero
    jal func_8004896C
     nop
    jal func_80048A24
     nop
    jal ExitCriticalSection
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8004887C StartCARD
.section .text.StartCARD, "ax", @progbits
.globl StartCARD
StartCARD:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal EnterCriticalSection
     nop
    jal StartCARD2
     nop
    jal ChangeClearPAD
     addu $a0, $zero, $zero
    jal ExitCriticalSection
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800488B4 StopCARD
.section .text.StopCARD, "ax", @progbits
.globl StopCARD
StopCARD:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StopCARD2
     nop
    jal func_80048A24
     nop
    jal func_80048AB4
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800488E4 InitCARD2
.section .text.InitCARD2, "ax", @progbits
.globl InitCARD2
InitCARD2:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x4A

# @library main 800488F4 StartCARD2
.section .text.StartCARD2, "ax", @progbits
.globl StartCARD2
StartCARD2:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x4B

# @library main 80048904 StopCARD2
.section .text.StopCARD2, "ax", @progbits
.globl StopCARD2
StopCARD2:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x4C

# @library main 80048914 func_80048914
.section .text.func_80048914, "ax", @progbits
.globl func_80048914
func_80048914:
    lui $v0, %hi(func_80048928)
    addiu $v0, $v0, %lo(func_80048928)
    jr $v0
     nop

# @library main 80048928 func_80048928
.section .text.func_80048928, "ax", @progbits
.globl func_80048928
func_80048928:
    lw $v0, 0x1074($v1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L80048964
     nop
.L8004893C:
    lw $v0, 0x1044($v1)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L8004893C
     nop
    lui $v0, %hi(D_80062D60)
    lw $v0, %lo(D_80062D60)($v0)
    nop
    jr $v0
     nop
.L80048964:
    jr $ra
     nop

# @library main 8004896C func_8004896C
.section .text.func_8004896C, "ax", @progbits
.globl func_8004896C
func_8004896C:
    lui $at, %hi(D_80062D5C)
    sw $ra, %lo(D_80062D5C)($at)
    jal EnterCriticalSection
     nop
    addiu $t2, $zero, 0xB0
    jalr $t2
     addiu $t1, $zero, 0x56
    lw $v0, 0x18($v0)
    nop
    lw $v1, 0x70($v0)
    nop
    andi $t1, $v1, 0xFFFF
    lw $v1, 0x74($v0)
    sll $t1, $t1, 16
    andi $t2, $v1, 0xFFFF
    addu $v1, $t1, $t2
    lui $t2, %hi(func_80048914)
    lui $t1, %hi(func_80048928)
    addiu $v0, $v1, 0x28
    addiu $t2, $t2, %lo(func_80048914)
    addiu $t1, $t1, %lo(func_80048928)
.L800489C0:
    lw $v1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addiu $v0, $v0, 0x4
    bne $t2, $t1, .L800489C0
     sw $v1, -0x4($v0)
    lui $at, %hi(D_80062D60)
    jal FlushCache
     sw $v0, %lo(D_80062D60)($at)
    lui $ra, %hi(D_80062D5C)
    lw $ra, %lo(D_80062D5C)($ra)
    nop
    jr $ra
     nop

# @library main 800489F4 func_800489F4
.section .text.func_800489F4, "ax", @progbits
.globl func_800489F4
func_800489F4:
    lui $t0, %hi(func_800489F4)
    addiu $t0, $t0, %lo(func_800489F4)
    jalr $t0
     nop
    nop
    nop
    addiu $t0, $zero, 0xC8
.L80048A10:
    addiu $t0, $t0, -0x1
    bne $t0, $zero, .L80048A10
     nop
    jr $ra
     nop

# @library main 80048A24 func_80048A24
.section .text.func_80048A24, "ax", @progbits
.globl func_80048A24
func_80048A24:
    lui $at, %hi(D_80062D5C)
    sw $ra, %lo(D_80062D5C)($at)
    jal EnterCriticalSection
     nop
    addiu $t2, $zero, 0xB0
    jalr $t2
     addiu $t1, $zero, 0x57
    lw $v0, 0x16C($v0)
    lui $t2, %hi(func_800489F4)
    lui $t1, %hi(D_80048A08)
    lw $v1, 0x9C8($v0)
    addiu $t2, $t2, %lo(func_800489F4)
    addiu $t1, $t1, %lo(D_80048A08)
.L80048A58:
    lw $v1, 0x9C8($v0)
    lw $t0, 0x0($t2)
    addiu $t2, $t2, 0x4
    sw $v1, -0x4($t2)
    addiu $v0, $v0, 0x4
    bne $t2, $t1, .L80048A58
     sw $t0, 0x9C4($v0)
    jal FlushCache
     nop
    lui $ra, %hi(D_80062D5C)
    lw $ra, %lo(D_80062D5C)($ra)
    nop
    jr $ra
     nop

# @library main 80048A90 func_80048A90
.section .text.func_80048A90, "ax", @progbits
.globl func_80048A90
func_80048A90:
    lui $t6, 0x32
    addiu $t6, $t6, -0x1
.L80048A98:
    bne $t6, $zero, .L80048A98
     addiu $t6, $t6, -0x1
    jr $ra
     nop

# @library main 80048AB4 func_80048AB4
.section .text.func_80048AB4, "ax", @progbits
.globl func_80048AB4
func_80048AB4:
    lui $at, %hi(D_80062D6C)
    sw $ra, %lo(D_80062D6C)($at)
    jal EnterCriticalSection
     nop
    addiu $t2, $zero, 0xB0
    jalr $t2
     addiu $t1, $zero, 0x56
    lui $t2, %hi(D_80048B1C)
    lui $t1, %hi(D_80048B28)
    lw $v0, 0x18($v0)
    addiu $t2, $t2, %lo(D_80048B1C)
    addiu $t1, $t1, %lo(D_80048B28)
.L80048AE4:
    lw $v1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addiu $v0, $v0, 0x4
    bne $t2, $t1, .L80048AE4
     sw $v1, 0x6C($v0)
    jal FlushCache
     nop
    jal ExitCriticalSection
     nop
    lui $ra, %hi(D_80062D6C)
    lw $ra, %lo(D_80062D6C)($ra)
    nop
    jr $ra
     nop
