# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @library main 80036298 SpuInit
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

# @library main 800362B8 _SpuInit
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
    bne $s0, $zero, .L800362F8
     ori $a0, $zero, 0xC000
    ori $v1, $zero, 0x17
    lui $v0, %hi(D_8004A6EA)
    addiu $v0, $v0, %lo(D_8004A6EA)
.L800362E8:
    sh $a0, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800362E8
     addiu $v0, $v0, -0x2
.L800362F8:
    jal SpuStart
     nop
    ori $a0, $zero, 0xD1
    lui $a1, %hi(D_8004AB5C)
    lw $a1, %lo(D_8004AB5C)($a1)
    lui $at, %hi(D_8004A694)
    sw $zero, %lo(D_8004A694)($at)
    lui $at, %hi(D_8004A698)
    sw $zero, %lo(D_8004A698)($at)
    lui $at, %hi(D_8004A6A4)
    sw $zero, %lo(D_8004A6A4)($at)
    lui $at, %hi(D_8004A6A8)
    sh $zero, %lo(D_8004A6A8)($at)
    lui $at, %hi(D_8004A6AA)
    sh $zero, %lo(D_8004A6AA)($at)
    lui $at, %hi(D_8004A6AC)
    sw $zero, %lo(D_8004A6AC)($at)
    lui $at, %hi(D_8004A6B0)
    sw $zero, %lo(D_8004A6B0)($at)
    lui $at, %hi(D_8004A69C)
    sw $a1, %lo(D_8004A69C)($at)
    jal _spu_FsetRXX
     addu $a2, $zero, $zero
    lui $at, %hi(D_8004AB50)
    sw $zero, %lo(D_8004AB50)($at)
    lui $at, %hi(D_8004AB54)
    sw $zero, %lo(D_8004AB54)($at)
    lui $at, %hi(D_8004AB58)
    sw $zero, %lo(D_8004AB58)($at)
    lui $at, %hi(D_8004A690)
    sw $zero, %lo(D_8004A690)($at)
    lui $at, %hi(D_8004AB10)
    sw $zero, %lo(D_8004AB10)($at)
    lui $at, %hi(D_8004A68C)
    sw $zero, %lo(D_8004A68C)($at)
    lui $at, %hi(D_8004A6B8)
    sw $zero, %lo(D_8004A6B8)($at)
    lui $at, %hi(D_8004A6B4)
    sw $zero, %lo(D_8004A6B4)($at)
    lui $at, %hi(D_8004AAEC)
    sw $zero, %lo(D_8004AAEC)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800363B0 SpuStart
.section .text.SpuStart, "ax", @progbits
.globl SpuStart
SpuStart:
    lui $v0, %hi(D_8004AAF0)
    lw $v0, %lo(D_8004AAF0)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L8003641C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8004AAF0)
    sw $v0, %lo(D_8004AAF0)($at)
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
    lui $at, %hi(D_8004A688)
    sw $a0, %lo(D_8004A688)($at)
    jal EnableEvent
     nop
    jal ExitCriticalSection
     nop
.L8003641C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003642C _spu_init
.section .text._spu_init, "ax", @progbits
.globl _spu_init
_spu_init:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(D_8004AB04)
    lw $a0, %lo(D_8004AB04)($a0)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x0($a0)
    lui $v1, 0xB
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    lui $at, %hi(D_8004AB10)
    sw $zero, %lo(D_8004AB10)($at)
    lui $at, %hi(D_8004AB14)
    sw $zero, %lo(D_8004AB14)($at)
    lui $at, %hi(D_8004AB0C)
    sh $zero, %lo(D_8004AB0C)($at)
    sh $zero, 0x180($v0)
    sh $zero, 0x182($v0)
    sh $zero, 0x1AA($v0)
    jal _spu_Fw1ts
     nop
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    sh $zero, 0x180($v0)
    sh $zero, 0x182($v0)
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x7FF
    beq $v0, $zero, .L80036504
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L800364B8:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L800364E4
     nop
    lui $a0, %hi(D_800104B4)
    addiu $a0, $a0, %lo(D_800104B4)
    lui $a1, %hi(D_800104C4)
    addiu $a1, $a1, %lo(D_800104C4)
    jal printf
     nop
    j .L80036508
     addu $a0, $zero, $zero
.L800364E4:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x7FF
    bne $v0, $zero, .L800364B8
     addiu $v1, $v1, 0x1
.L80036504:
    addu $a0, $zero, $zero
.L80036508:
    lui $a1, %hi(D_80077F28)
    addiu $a1, $a1, %lo(D_80077F28)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8004AB18)
    sw $v0, %lo(D_8004AB18)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(D_8004AB1C)
    sw $v0, %lo(D_8004AB1C)($at)
    ori $v0, $zero, 0x8
    lui $at, %hi(D_8004AB20)
    sw $v0, %lo(D_8004AB20)($at)
    ori $v0, $zero, 0x7
    lui $at, %hi(D_8004AB24)
    sw $v0, %lo(D_8004AB24)($at)
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    ori $v1, $zero, 0x4
    sh $v1, 0x1AC($v0)
    ori $v1, $zero, 0xFFFF
    sh $zero, 0x184($v0)
    sh $zero, 0x186($v0)
    sh $v1, 0x18C($v0)
    sh $v1, 0x18E($v0)
    sh $zero, 0x198($v0)
    sh $zero, 0x19A($v0)
.L8003656C:
    sh $zero, 0x0($a1)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L8003656C
     addiu $a1, $a1, 0x2
    bne $s0, $zero, .L8003667C
     addu $v0, $zero, $zero
    lui $a0, %hi(D_8004AB34)
    addiu $a0, $a0, %lo(D_8004AB34)
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    ori $v1, $zero, 0x200
    lui $at, %hi(D_8004AB0C)
    sh $v1, %lo(D_8004AB0C)($at)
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
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
.L800365E0:
    nop
    sh $zero, 0x0($v1)
    sh $zero, 0x2($v1)
    sh $a2, 0x4($v1)
    sh $a1, 0x6($v1)
    sh $zero, 0x8($v1)
    sh $zero, 0xA($v1)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x18
    bne $v0, $zero, .L800365E0
     addiu $v1, $v1, 0x10
    ori $s1, $zero, 0xFFFF
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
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
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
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
.L8003667C:
    lui $a0, %hi(D_8004AAF4)
    lw $a0, %lo(D_8004AAF4)($a0)
    ori $v1, $zero, 0x1
    lui $at, %hi(D_8004AB28)
    sw $v1, %lo(D_8004AB28)($at)
    ori $v1, $zero, 0xC000
    sh $v1, 0x1AA($a0)
    lui $at, %hi(D_8004AB2C)
    sw $zero, %lo(D_8004AB2C)($at)
    lui $at, %hi(D_8004AB30)
    sw $zero, %lo(D_8004AB30)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800366C0 _spu_writeByIO
.section .text._spu_writeByIO, "ax", @progbits
.globl _spu_writeByIO
_spu_writeByIO:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    lui $v1, %hi(D_8004AB0C)
    lhu $v1, %lo(D_8004AB0C)($v1)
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
    beq $s1, $zero, .L800367F0
     sltiu $v0, $s1, 0x41
.L80036708:
    bne $v0, $zero, .L80036714
     addu $s0, $s1, $zero
    ori $s0, $zero, 0x40
.L80036714:
    blez $s0, .L80036740
     addu $v1, $zero, $zero
    lui $a0, %hi(D_8004AAF4)
    lw $a0, %lo(D_8004AAF4)($a0)
.L80036724:
    lhu $v0, 0x0($s2)
    addiu $s2, $s2, 0x2
    addiu $v1, $v1, 0x2
    sh $v0, 0x1A8($a0)
    slt $v0, $v1, $s0
    bne $v0, $zero, .L80036724
     nop
.L80036740:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    nop
    lhu $a0, 0x1AA($v1)
    nop
    andi $v0, $a0, 0xFFCF
    ori $a0, $v0, 0x10
    sh $a0, 0x1AA($v1)
    jal _spu_Fw1ts
     nop
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x400
    beq $v0, $zero, .L800367D8
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L8003678C:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L800367B8
     nop
    lui $a0, %hi(D_800104B4)
    addiu $a0, $a0, %lo(D_800104B4)
    lui $a1, %hi(D_800104D4)
    addiu $a1, $a1, %lo(D_800104D4)
    jal printf
     nop
    j .L800367D8
     nop
.L800367B8:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x400
    bne $v0, $zero, .L8003678C
     addiu $v1, $v1, 0x1
.L800367D8:
    jal _spu_Fw1ts
     subu $s1, $s1, $s0
    jal _spu_Fw1ts
     nop
    bne $s1, $zero, .L80036708
     sltiu $v0, $s1, 0x41
.L800367F0:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $a0, 0x1AA($v0)
    addu $v1, $zero, $zero
    andi $a0, $a0, 0xFFCF
    sh $a0, 0x1AA($v0)
    lhu $v0, 0x1AE($v0)
    andi $a1, $s3, 0xFFFF
    andi $v0, $v0, 0x7FF
    beq $v0, $a1, .L8003686C
     addiu $v1, $v1, 0x1
.L80036820:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L8003684C
     nop
    lui $a0, %hi(D_800104B4)
    addiu $a0, $a0, %lo(D_800104B4)
    lui $a1, %hi(D_800104E8)
    addiu $a1, $a1, %lo(D_800104E8)
    jal printf
     nop
    j .L8003686C
     nop
.L8003684C:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v0, 0x1AE($v0)
    nop
    andi $v0, $v0, 0x7FF
    bne $v0, $a1, .L80036820
     addiu $v1, $v1, 0x1
.L8003686C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 8003688C _spu_FiDMA
.section .text._spu_FiDMA, "ax", @progbits
.globl _spu_FiDMA
_spu_FiDMA:
    lui $v0, %hi(D_8004AB44)
    lw $v0, %lo(D_8004AB44)($v0)
    addiu $sp, $sp, -0x18
    bne $v0, $zero, .L800368B8
     sw $ra, 0x10($sp)
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
    jal _spu_Fw1ts
     nop
.L800368B8:
    lui $a0, %hi(D_8004AAF4)
    lw $a0, %lo(D_8004AAF4)($a0)
    nop
    lhu $v0, 0x1AA($a0)
    nop
    andi $v0, $v0, 0xFFCF
    sh $v0, 0x1AA($a0)
    lhu $v0, 0x1AA($a0)
    nop
    andi $v0, $v0, 0x30
    beq $v0, $zero, .L80036910
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L800368EC:
    sltiu $v0, $v1, 0xF01
    beq $v0, $zero, .L80036910
     nop
    lhu $v0, 0x1AA($a0)
    nop
    andi $v0, $v0, 0x30
    bne $v0, $zero, .L800368EC
     addiu $v1, $v1, 0x1
    addiu $v1, $v1, -0x1
.L80036910:
    lui $v0, %hi(D_8004AB2C)
    lw $v0, %lo(D_8004AB2C)($v0)
    nop
    beq $v0, $zero, .L80036940
     lui $a0, 0xF000
    lui $v0, %hi(D_8004AB2C)
    lw $v0, %lo(D_8004AB2C)($v0)
    nop
    jalr $v0
     nop
    j .L8003694C
     nop
.L80036940:
    ori $a0, $a0, 0x9
    jal DeliverEvent
     ori $a1, $zero, 0x20
.L8003694C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003695C _spu_Fr_
.section .text._spu_Fr_, "ax", @progbits
.globl _spu_Fr_
_spu_Fr_:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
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
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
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
    lui $v0, %hi(D_8004AAF8)
    lw $v0, %lo(D_8004AAF8)($v0)
    nop
    sw $s1, 0x0($v0)
    lui $v0, %hi(D_8004AAFC)
    lw $v0, %lo(D_8004AAFC)($v0)
    ori $s0, $s0, 0x10
    sw $s0, 0x0($v0)
    lui $v1, %hi(D_8004AB00)
    lw $v1, %lo(D_8004AB00)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8004AB44)
    sw $v0, %lo(D_8004AB44)($at)
    sw $a0, 0x0($v1)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80036A18 _spu_t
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
    beq $a0, $a2, .L80036AA8
     sw $a0, 0x18($sp)
    slti $v0, $a0, 0x2
    beq $v0, $zero, .L80036A60
     nop
    beq $a0, $zero, .L80036B18
     addu $v0, $zero, $zero
    j .L80036C94
     nop
.L80036A60:
    ori $v0, $zero, 0x2
    beq $a0, $v0, .L80036A7C
     ori $v0, $zero, 0x3
    beq $a0, $v0, .L80036B84
     addu $v0, $zero, $zero
    j .L80036C94
     nop
.L80036A7C:
    lw $a0, 0x1C($sp)
    lui $v0, %hi(D_8004AB1C)
    lw $v0, %lo(D_8004AB1C)($v0)
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    srlv $v0, $a0, $v0
    lui $at, %hi(D_8004AB0C)
    sh $v0, %lo(D_8004AB0C)($at)
    sh $v0, 0x1A6($v1)
    j .L80036C94
     addu $v0, $zero, $zero
.L80036AA8:
    lui $a1, %hi(D_8004AAF4)
    lw $a1, %lo(D_8004AAF4)($a1)
    lui $a0, %hi(D_8004AB0C)
    lhu $a0, %lo(D_8004AB0C)($a0)
    lhu $v0, 0x1A6($a1)
    lui $at, %hi(D_8004AB44)
    sw $zero, %lo(D_8004AB44)($at)
    andi $v0, $v0, 0xFFFF
    beq $v0, $a0, .L80036AF0
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L80036AD4:
    sltiu $v0, $v1, 0xF01
    beq $v0, $zero, .L80036C94
     addiu $v0, $zero, -0x2
    lhu $v0, 0x1A6($a1)
    nop
    bne $v0, $a0, .L80036AD4
     addiu $v1, $v1, 0x1
.L80036AF0:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    nop
    lhu $a0, 0x1AA($v1)
    nop
    andi $v0, $a0, 0xFFCF
    ori $a0, $v0, 0x20
    sh $a0, 0x1AA($v1)
    j .L80036C94
     addu $v0, $zero, $zero
.L80036B18:
    lui $a1, %hi(D_8004AAF4)
    lw $a1, %lo(D_8004AAF4)($a1)
    lui $a0, %hi(D_8004AB0C)
    lhu $a0, %lo(D_8004AB0C)($a0)
    lhu $v0, 0x1A6($a1)
    lui $at, %hi(D_8004AB44)
    sw $a2, %lo(D_8004AB44)($at)
    andi $v0, $v0, 0xFFFF
    beq $v0, $a0, .L80036B60
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L80036B44:
    sltiu $v0, $v1, 0xF01
    beq $v0, $zero, .L80036C94
     addiu $v0, $zero, -0x2
    lhu $v0, 0x1A6($a1)
    nop
    bne $v0, $a0, .L80036B44
     addiu $v1, $v1, 0x1
.L80036B60:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $a0, 0x1AA($v0)
    nop
    ori $a0, $a0, 0x30
    sh $a0, 0x1AA($v0)
    j .L80036C94
     addu $v0, $zero, $zero
.L80036B84:
    lui $v0, %hi(D_8004AB44)
    lw $v0, %lo(D_8004AB44)($v0)
    nop
    bne $v0, $a2, .L80036B9C
     ori $a0, $zero, 0x20
    ori $a0, $zero, 0x30
.L80036B9C:
    lui $a1, %hi(D_8004AAF4)
    lw $a1, %lo(D_8004AAF4)($a1)
    addu $v1, $zero, $zero
    lhu $v0, 0x1AA($a1)
    andi $a0, $a0, 0xFFFF
    andi $v0, $v0, 0x30
    beq $v0, $a0, .L80036BDC
     addiu $v1, $v1, 0x1
.L80036BBC:
    sltiu $v0, $v1, 0xF01
    beq $v0, $zero, .L80036C94
     addiu $v0, $zero, -0x2
    lhu $v0, 0x1AA($a1)
    nop
    andi $v0, $v0, 0x30
    bne $v0, $a0, .L80036BBC
     addiu $v1, $v1, 0x1
.L80036BDC:
    lui $v1, %hi(D_8004AB44)
    lw $v1, %lo(D_8004AB44)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80036C00
     nop
    jal _spu_FsetDelayR
     addiu $s0, $s0, 0x4
    j .L80036C0C
     lui $a2, 0x100
.L80036C00:
    jal _spu_FsetDelayW
     addiu $s0, $s0, 0x4
    lui $a2, 0x100
.L80036C0C:
    lw $a0, -0x4($s0)
    lui $at, %hi(D_8004AB48)
    sw $a0, %lo(D_8004AB48)($at)
    lw $a0, 0x0($s0)
    lui $a1, %hi(D_8004AAF8)
    lw $a1, %lo(D_8004AAF8)($a1)
    srl $v1, $a0, 6
    andi $v0, $a0, 0x3F
    sltu $v0, $zero, $v0
    lui $a0, %hi(D_8004AB48)
    lw $a0, %lo(D_8004AB48)($a0)
    addu $v1, $v1, $v0
    lui $at, %hi(D_8004AB4C)
    sw $v1, %lo(D_8004AB4C)($at)
    sw $a0, 0x0($a1)
    lui $v0, %hi(D_8004AB4C)
    lw $v0, %lo(D_8004AB4C)($v0)
    lui $v1, %hi(D_8004AAFC)
    lw $v1, %lo(D_8004AAFC)($v1)
    sll $v0, $v0, 16
    ori $v0, $v0, 0x10
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_8004AB44)
    lw $v1, %lo(D_8004AB44)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80036C80
     ori $a2, $a2, 0x201
    lui $a2, 0x100
    ori $a2, $a2, 0x200
.L80036C80:
    lui $v0, %hi(D_8004AB00)
    lw $v0, %lo(D_8004AB00)($v0)
    nop
    sw $a2, 0x0($v0)
    addu $v0, $zero, $zero
.L80036C94:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80036CA8 _spu_Fw
.section .text._spu_Fw, "ax", @progbits
.globl _spu_Fw
_spu_Fw:
    lui $v0, %hi(D_8004AB10)
    lw $v0, %lo(D_8004AB10)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    bne $v0, $zero, .L80036D08
     sw $ra, 0x18($sp)
    lui $v0, %hi(D_8004AB0C)
    lhu $v0, %lo(D_8004AB0C)($v0)
    lui $a1, %hi(D_8004AB1C)
    lw $a1, %lo(D_8004AB1C)($a1)
    ori $a0, $zero, 0x2
    jal _spu_t
     sllv $a1, $v0, $a1
    jal _spu_t
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x3
    addu $a1, $s1, $zero
    jal _spu_t
     addu $a2, $s0, $zero
    j .L80036D18
     addu $v0, $s0, $zero
.L80036D08:
    addu $a0, $s1, $zero
    jal _spu_writeByIO
     addu $a1, $s0, $zero
    addu $v0, $s0, $zero
.L80036D18:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80036D30 _spu_Fr
.section .text._spu_Fr, "ax", @progbits
.globl _spu_Fr
_spu_Fr:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $v0, %hi(D_8004AB0C)
    lhu $v0, %lo(D_8004AB0C)($v0)
    lui $a1, %hi(D_8004AB1C)
    lw $a1, %lo(D_8004AB1C)($a1)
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

# @library main 80036D98 _spu_FsetRXX
.section .text._spu_FsetRXX, "ax", @progbits
.globl _spu_FsetRXX
_spu_FsetRXX:
    bne $a2, $zero, .L80036DBC
     sll $v0, $a0, 1
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    nop
    addu $v0, $v0, $v1
    sh $a1, 0x0($v0)
    j .L80036DD8
     nop
.L80036DBC:
    lui $a0, %hi(D_8004AAF4)
    lw $a0, %lo(D_8004AAF4)($a0)
    lui $v1, %hi(D_8004AB1C)
    lw $v1, %lo(D_8004AB1C)($v1)
    addu $v0, $v0, $a0
    srlv $v1, $a1, $v1
    sh $v1, 0x0($v0)
.L80036DD8:
    jr $ra
     nop

# @library main 80036DE0 _spu_FsetRXXa
.section .text._spu_FsetRXXa, "ax", @progbits
.globl _spu_FsetRXXa
_spu_FsetRXXa:
    lui $v0, %hi(D_8004AB18)
    lw $v0, %lo(D_8004AB18)($v0)
    nop
    beq $v0, $zero, .L80036E34
     addu $a2, $a0, $zero
    lui $a0, %hi(D_8004AB20)
    lw $a0, %lo(D_8004AB20)($a0)
    nop
    divu $zero, $a1, $a0
    bne $a0, $zero, .L80036E10
     nop
    break 7
.L80036E10:
    mfhi $v0
    nop
    beq $v0, $zero, .L80036E34
     nop
    lui $v0, %hi(D_8004AB24)
    lw $v0, %lo(D_8004AB24)($v0)
    addu $a1, $a1, $a0
    nor $v0, $zero, $v0
    and $a1, $a1, $v0
.L80036E34:
    lui $v0, %hi(D_8004AB1C)
    lw $v0, %lo(D_8004AB1C)($v0)
    nop
    srlv $a3, $a1, $v0
    addiu $v0, $zero, -0x2
    beq $a2, $v0, .L80036E60
     addiu $v0, $zero, -0x1
    bne $a2, $v0, .L80036E68
     addu $v0, $a1, $zero
    j .L80036E7C
     andi $v0, $a3, 0xFFFF
.L80036E60:
    j .L80036E7C
     addu $v0, $a1, $zero
.L80036E68:
    lui $a0, %hi(D_8004AAF4)
    lw $a0, %lo(D_8004AAF4)($a0)
    sll $v1, $a2, 1
    addu $v1, $v1, $a0
    sh $a3, 0x0($v1)
.L80036E7C:
    jr $ra
     nop

# @library main 80036E84 _spu_FgetRXXa
.section .text._spu_FgetRXXa, "ax", @progbits
.globl _spu_FgetRXXa
_spu_FgetRXXa:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    sll $a0, $a0, 1
    addu $a0, $a0, $v0
    addiu $v0, $zero, -0x1
    lhu $a0, 0x0($a0)
    beq $a1, $v0, .L80036EB4
     nop
    lui $v0, %hi(D_8004AB1C)
    lw $v0, %lo(D_8004AB1C)($v0)
    j .L80036EB8
     sllv $v0, $a0, $v0
.L80036EB4:
    addu $v0, $a0, $zero
.L80036EB8:
    jr $ra
     nop

# @library main 80036EC0 _spu_FsetPCR
.section .text._spu_FsetPCR, "ax", @progbits
.globl _spu_FsetPCR
_spu_FsetPCR:
    lui $a1, %hi(D_8004AB04)
    lw $a1, %lo(D_8004AB04)($a1)
    lui $v1, 0xFFF8
    lw $v0, 0x0($a1)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x0($a1)
    beq $a0, $zero, .L80036EFC
     nop
    lui $v0, %hi(D_8004AB04)
    lw $v0, %lo(D_8004AB04)($v0)
    nop
    lw $v1, 0x0($v0)
    j .L80036F10
     lui $a0, 0x3
.L80036EFC:
    lui $v0, %hi(D_8004AB04)
    lw $v0, %lo(D_8004AB04)($v0)
    nop
    lw $v1, 0x0($v0)
    lui $a0, 0x5
.L80036F10:
    or $v1, $v1, $a0
    sw $v1, 0x0($v0)
    jr $ra
     nop

# @library main 80036F20 _spu_FsetDelayW
.section .text._spu_FsetDelayW, "ax", @progbits
.globl _spu_FsetDelayW
_spu_FsetDelayW:
    lui $a0, %hi(D_8004AB08)
    lw $a0, %lo(D_8004AB08)($a0)
    lui $v1, 0xF0FF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    lui $v1, 0x2000
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    jr $ra
     nop

# @library main 80036F4C _spu_FsetDelayR
.section .text._spu_FsetDelayR, "ax", @progbits
.globl _spu_FsetDelayR
_spu_FsetDelayR:
    lui $a0, %hi(D_8004AB08)
    lw $a0, %lo(D_8004AB08)($a0)
    lui $v1, 0xF0FF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    lui $v1, 0x2200
    or $v0, $v0, $v1
    sw $v0, 0x0($a0)
    jr $ra
     nop

# @library main 80036F78 _spu_Fw1ts
.section .text._spu_Fw1ts, "ax", @progbits
.globl _spu_Fw1ts
_spu_Fw1ts:
    addiu $sp, $sp, -0x8
    ori $v0, $zero, 0xD
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L80036FB8
     nop
.L80036F90:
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
.L80036FB8:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0xF0
    bne $v0, $zero, .L80036F90
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80036FD8 _SpuDataCallback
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

# @library main 80036FFC SpuInitMalloc
.section .text.SpuInitMalloc, "ax", @progbits
.globl SpuInitMalloc
SpuInitMalloc:
    addu $v0, $a0, $zero
    bgtz $v0, .L80037010
     lui $v1, 0x4000
    j .L80037048
     addu $v0, $zero, $zero
.L80037010:
    lui $a0, %hi(D_8004AB1C)
    lw $a0, %lo(D_8004AB1C)($a0)
    ori $v1, $v1, 0x1010
    sw $v1, 0x0($a1)
    lui $v1, 0x1
    lui $at, %hi(D_8004AB58)
    sw $a1, %lo(D_8004AB58)($at)
    lui $at, %hi(D_8004AB54)
    sw $zero, %lo(D_8004AB54)($at)
    lui $at, %hi(D_8004AB50)
    sw $v0, %lo(D_8004AB50)($at)
    sllv $v1, $v1, $a0
    addiu $v1, $v1, -0x1010
    sw $v1, 0x4($a1)
.L80037048:
    jr $ra
     nop

# @library main 80037050 func_80037050
.section .text.func_80037050, "ax", @progbits
.globl func_80037050
func_80037050:
    addiu $sp, $sp, -0x18
    addu $t2, $a0, $zero
    lui $a0, 0xFFF
    ori $a0, $a0, 0xFFFF
    addu $t0, $a2, $zero
    lui $v1, %hi(D_8004AB58)
    lw $v1, %lo(D_8004AB58)($v1)
    sll $v0, $t2, 3
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $ra, 0x14($sp)
    addu $v0, $v0, $v1
    lw $t3, 0x0($v0)
    lui $v1, %hi(D_8004A698)
    lw $v1, %lo(D_8004A698)($v1)
    lw $t4, 0x4($v0)
    and $a0, $t3, $a0
    bne $v1, $zero, .L800370A4
     subu $t1, $s0, $a0
    j .L800370C0
     addu $v1, $zero, $zero
.L800370A4:
    lui $v0, 0x1
    lui $v1, %hi(D_8004A69C)
    lw $v1, %lo(D_8004A69C)($v1)
    lui $a0, %hi(D_8004AB1C)
    lw $a0, %lo(D_8004AB1C)($a0)
    subu $v0, $v0, $v1
    sllv $v1, $v0, $a0
.L800370C0:
    lui $v0, 0x4000
    and $v0, $t3, $v0
    beq $v0, $zero, .L800370D8
     subu $v0, $t4, $t1
    j .L800370DC
     subu $a3, $v0, $v1
.L800370D8:
    subu $a3, $t4, $t1
.L800370DC:
    slt $v0, $a3, $t0
    bne $v0, $zero, .L80037398
     addiu $v0, $zero, -0x1
    lui $v0, 0x4000
    and $v0, $t3, $v0
    beq $v0, $zero, .L8003720C
     nop
    blez $t1, .L80037170
     nop
    lui $v0, %hi(D_8004AB50)
    lw $v0, %lo(D_8004AB50)($v0)
    lui $a3, %hi(D_8004AB54)
    lw $a3, %lo(D_8004AB54)($a3)
    addiu $v0, $v0, -0x2
    slt $v0, $v0, $a3
    bne $v0, $zero, .L80037398
     addiu $v0, $zero, -0x1
    lui $v1, 0xFFF
    ori $v1, $v1, 0xFFFF
    sll $a1, $a3, 3
    lui $a2, %hi(D_8004AB58)
    lw $a2, %lo(D_8004AB58)($a2)
    addiu $v0, $a3, 0x1
    lui $at, %hi(D_8004AB54)
    sw $v0, %lo(D_8004AB54)($at)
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
    j .L800371B8
     sw $t0, 0x4($v0)
.L80037170:
    lui $v0, %hi(D_8004AB50)
    lw $v0, %lo(D_8004AB50)($v0)
    lui $a1, %hi(D_8004AB54)
    lw $a1, %lo(D_8004AB54)($a1)
    addiu $v0, $v0, -0x1
    slt $v0, $v0, $a1
    bne $v0, $zero, .L80037398
     addiu $v0, $zero, -0x1
    lui $a0, 0xFFF
    lui $v1, %hi(D_8004AB58)
    lw $v1, %lo(D_8004AB58)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $v1
    lw $v1, 0x0($v0)
    ori $a0, $a0, 0xFFFF
    sw $t0, 0x4($v0)
    and $v1, $v1, $a0
    sw $v1, 0x0($v0)
.L800371B8:
    lui $v0, 0xFFF
    ori $v0, $v0, 0xFFFF
    and $v0, $t3, $v0
    addu $v0, $v0, $t1
    addu $v0, $v0, $t0
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    lui $a0, %hi(D_8004AB58)
    lw $a0, %lo(D_8004AB58)($a0)
    addiu $v1, $v1, 0x1
    lui $at, %hi(D_8004AB54)
    sw $v1, %lo(D_8004AB54)($at)
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    lui $a0, 0x4000
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    subu $v0, $t4, $t1
    subu $v0, $v0, $t0
    j .L8003738C
     sw $v0, 0x4($v1)
.L8003720C:
    blez $t1, .L800372F0
     slt $v0, $t0, $a3
    bne $a3, $t0, .L80037234
     nop
    lui $v0, %hi(D_8004AB50)
    lw $v0, %lo(D_8004AB50)($v0)
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    j .L80037248
     addiu $v0, $v0, -0x2
.L80037234:
    lui $v0, %hi(D_8004AB50)
    lw $v0, %lo(D_8004AB50)($v0)
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    addiu $v0, $v0, -0x1
.L80037248:
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80037398
     addiu $v0, $zero, -0x1
    sll $v0, $t2, 3
    lui $a1, %hi(D_8004AB58)
    lw $a1, %lo(D_8004AB58)($a1)
    lui $t2, %hi(D_8004AB54)
    lw $t2, %lo(D_8004AB54)($t2)
    addu $v0, $v0, $a1
    sw $t1, 0x4($v0)
    sll $v0, $t2, 3
    addu $v0, $v0, $a1
    lw $v1, 0x0($v0)
    lw $a0, 0x4($v0)
    addiu $a2, $t2, 0x1
    sw $s0, 0x0($v0)
    sw $t0, 0x4($v0)
    lui $at, %hi(D_8004AB54)
    sw $a2, %lo(D_8004AB54)($at)
    sw $v1, 0x8($v0)
    sw $a0, 0xC($v0)
    slt $v0, $a3, $t0
    bne $v0, $zero, .L8003738C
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
    lui $at, %hi(D_8004AB54)
    sw $v0, %lo(D_8004AB54)($at)
    j .L80037388
     sw $a1, 0x8($v1)
.L800372F0:
    beq $v0, $zero, .L80037318
     lui $a2, 0xFFF
    lui $v0, %hi(D_8004AB50)
    lw $v0, %lo(D_8004AB50)($v0)
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    addiu $v0, $v0, -0x1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80037398
     addiu $v0, $zero, -0x1
.L80037318:
    lui $a0, %hi(D_8004AB58)
    lw $a0, %lo(D_8004AB58)($a0)
    sll $v0, $t2, 3
    addu $v0, $v0, $a0
    lw $v1, 0x0($v0)
    ori $a2, $a2, 0xFFFF
    sw $t0, 0x4($v0)
    and $v1, $v1, $a2
    sw $v1, 0x0($v0)
    slt $v0, $t0, $a3
    beq $v0, $zero, .L8003738C
     and $v0, $t3, $a2
    lui $a1, %hi(D_8004AB54)
    lw $a1, %lo(D_8004AB54)($a1)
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
    lui $at, %hi(D_8004AB54)
    sw $a1, %lo(D_8004AB54)($at)
    sw $a2, 0x8($v1)
.L80037388:
    sw $a0, 0xC($v1)
.L8003738C:
    jal _spu_gcSPU
     nop
    addu $v0, $s0, $zero
.L80037398:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800373AC SpuMalloc
.section .text.SpuMalloc, "ax", @progbits
.globl SpuMalloc
SpuMalloc:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(D_8004A698)
    lw $v0, %lo(D_8004A698)($v0)
    addu $t0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    bne $v0, $zero, .L800373DC
     sw $s0, 0x10($sp)
    j .L800373F8
     addu $s2, $zero, $zero
.L800373DC:
    lui $v0, 0x1
    lui $v1, %hi(D_8004A69C)
    lw $v1, %lo(D_8004A69C)($v1)
    lui $a0, %hi(D_8004AB1C)
    lw $a0, %lo(D_8004AB1C)($a0)
    subu $v0, $v0, $v1
    sllv $s2, $v0, $a0
.L800373F8:
    lui $a0, %hi(D_8004AB24)
    lw $a0, %lo(D_8004AB24)($a0)
    nop
    nor $a3, $zero, $a0
    and $v0, $s1, $a3
    beq $v0, $zero, .L80037418
     addu $a2, $s1, $zero
    addu $a2, $s1, $a0
.L80037418:
    addu $s0, $t0, $zero
    lui $v1, %hi(D_8004AB1C)
    lw $v1, %lo(D_8004AB1C)($v1)
    addu $a1, $s0, $zero
    and $v0, $s0, $a3
    srav $s1, $a2, $v1
    beq $v0, $zero, .L8003743C
     sllv $s1, $s1, $v1
    addu $a1, $s0, $a0
.L8003743C:
    srav $s0, $a1, $v1
    sllv $s0, $s0, $v1
    slti $v0, $s0, 0x1010
    bne $v0, $zero, .L80037648
     addiu $v0, $zero, -0x1
    addu $a3, $s0, $s1
    lui $v0, 0x1
    sllv $v0, $v0, $v1
    subu $v0, $v0, $s2
    slt $v0, $v0, $a3
    bne $v0, $zero, .L80037648
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_8004AB58)
    lw $a0, %lo(D_8004AB58)($a0)
    nop
    lw $v0, 0x0($a0)
    lui $t0, 0x4000
    and $v0, $v0, $t0
    beq $v0, $zero, .L80037540
     addiu $a1, $s0, -0x1010
    lw $v0, 0x4($a0)
    nop
    addiu $v0, $v0, 0x1010
    subu $v0, $v0, $s0
    blez $a1, .L800374F0
     subu $a2, $v0, $s1
    lui $v0, %hi(D_8004AB50)
    lw $v0, %lo(D_8004AB50)($v0)
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    addiu $v0, $v0, -0x2
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80037648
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
    j .L80037528
     sw $a2, 0x14($a0)
.L800374F0:
    lui $v0, %hi(D_8004AB50)
    lw $v0, %lo(D_8004AB50)($v0)
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    addiu $v0, $v0, -0x1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L80037648
     addiu $v0, $zero, -0x1
    or $v0, $a3, $t0
    sw $v0, 0x8($a0)
    ori $v0, $zero, 0x1
    sw $s0, 0x0($a0)
    sw $s1, 0x4($a0)
    sw $a2, 0xC($a0)
.L80037528:
    lui $at, %hi(D_8004AB54)
    sw $v0, %lo(D_8004AB54)($at)
    j .L8003763C
     nop
.L80037538:
    j .L80037648
     addiu $v0, $zero, -0x1
.L80037540:
    jal _spu_gcSPU
     nop
    addu $a0, $zero, $zero
    lui $a3, 0xFFF
    ori $a3, $a3, 0xFFFF
    lui $t0, 0x4000
.L80037558:
    lui $v1, %hi(D_8004AB58)
    lw $v1, %lo(D_8004AB58)($v1)
    sll $v0, $a0, 3
    addu $v1, $v0, $v1
    lw $a1, 0x0($v1)
    nop
    bgez $a1, .L80037608
     and $v0, $a1, $t0
    and $a1, $a1, $a3
    sltu $v0, $s0, $a1
    bne $v0, $zero, .L800375EC
     nop
    lw $v0, 0x4($v1)
    nop
    addu $v0, $a1, $v0
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L800375B4
     nop
    lw $v0, 0x8($v1)
    nop
    and $v0, $v0, $t0
    beq $v0, $zero, .L80037610
     nop
.L800375B4:
    lui $v0, %hi(D_8004AB58)
    lw $v0, %lo(D_8004AB58)($v0)
    sll $v1, $a0, 3
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    lw $v1, 0x4($v1)
    and $v0, $v0, $a3
    subu $v0, $s0, $v0
    subu $a2, $v1, $v0
    slt $v0, $a2, $s1
    bne $v0, $zero, .L80037610
     addu $a1, $s0, $zero
    j .L80037630
     nop
.L800375EC:
    lw $a2, 0x4($v1)
    nop
    slt $v0, $a2, $s1
    beq $v0, $zero, .L80037630
     nop
    j .L80037558
     addiu $a0, $a0, 0x1
.L80037608:
    bne $v0, $zero, .L80037618
     nop
.L80037610:
    j .L80037558
     addiu $a0, $a0, 0x1
.L80037618:
    lw $v0, 0x4($v1)
    nop
    subu $a2, $v0, $s2
    slt $v0, $a2, $s1
    bne $v0, $zero, .L80037538
     and $a1, $a1, $a3
.L80037630:
    jal func_80037050
     addu $a2, $s1, $zero
    addu $s0, $v0, $zero
.L8003763C:
    jal _spu_gcSPU
     nop
    addu $v0, $s0, $zero
.L80037648:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80037664 _spu_gcSPU
.section .text._spu_gcSPU, "ax", @progbits
.globl _spu_gcSPU
_spu_gcSPU:
    lui $v0, %hi(D_8004AB54)
    lw $v0, %lo(D_8004AB54)($v0)
    nop
    bltz $v0, .L80037744
     addu $t1, $zero, $zero
    lui $t4, 0x8000
    lui $t2, 0x2FFF
    ori $t2, $t2, 0xFFFF
    lui $t3, 0xFFF
    lui $t0, %hi(D_8004AB58)
    lw $t0, %lo(D_8004AB58)($t0)
    ori $t3, $t3, 0xFFFF
    addu $a3, $t0, $zero
.L80037698:
    lw $v0, 0x0($a3)
    nop
    and $v0, $v0, $t4
    beq $v0, $zero, .L8003771C
     addiu $a2, $t1, 0x1
    sll $v0, $a2, 3
    addu $v1, $v0, $t0
.L800376B4:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $t2, .L800376CC
     addiu $v1, $v1, 0x8
    j .L800376B4
     addiu $a2, $a2, 0x1
.L800376CC:
    sll $v0, $a2, 3
    addu $a1, $v0, $t0
    lw $v1, 0x0($a1)
    nop
    and $v0, $v1, $t4
    beq $v0, $zero, .L8003771C
     and $v0, $v1, $t3
    lw $v1, 0x0($a3)
    lw $a0, 0x4($a3)
    and $v1, $v1, $t3
    addu $v1, $v1, $a0
    bne $v0, $v1, .L8003771C
     nop
    sw $t2, 0x0($a1)
    lw $v0, 0x4($a3)
    lw $v1, 0x4($a1)
    nop
    addu $v0, $v0, $v1
    j .L80037724
     sw $v0, 0x4($a3)
.L8003771C:
    addiu $a3, $a3, 0x8
    addiu $t1, $t1, 0x1
.L80037724:
    lui $v0, %hi(D_8004AB54)
    lw $v0, %lo(D_8004AB54)($v0)
    nop
    slt $v0, $v0, $t1
    beq $v0, $zero, .L80037698
     nop
    lui $v0, %hi(D_8004AB54)
    lw $v0, %lo(D_8004AB54)($v0)
.L80037744:
    nop
    bltz $v0, .L80037788
     addu $t1, $zero, $zero
    lui $a1, 0x2FFF
    ori $a1, $a1, 0xFFFF
    addu $a0, $v0, $zero
    lui $v1, %hi(D_8004AB58)
    lw $v1, %lo(D_8004AB58)($v1)
.L80037764:
    nop
    lw $v0, 0x4($v1)
    nop
    bne $v0, $zero, .L8003777C
     addiu $t1, $t1, 0x1
    sw $a1, 0x0($v1)
.L8003777C:
    slt $v0, $a0, $t1
    beq $v0, $zero, .L80037764
     addiu $v1, $v1, 0x8
.L80037788:
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    nop
    bltz $v1, .L80037850
     addu $t1, $zero, $zero
    lui $t6, 0x4000
    lui $t4, 0xFFF
    lui $t5, %hi(D_8004AB58)
    lw $t5, %lo(D_8004AB58)($t5)
    ori $t4, $t4, 0xFFFF
    addu $t2, $t5, $zero
.L800377B4:
    lw $v0, 0x0($t2)
    nop
    and $v0, $v0, $t6
    bne $v0, $zero, .L80037850
     nop
    addiu $a2, $t1, 0x1
    slt $v0, $v1, $a2
    bne $v0, $zero, .L80037838
     sll $v0, $a2, 3
    addu $t0, $t2, $zero
    lui $t3, %hi(D_8004AB54)
    lw $t3, %lo(D_8004AB54)($t3)
    addu $a0, $v0, $t5
.L800377E8:
    lw $a1, 0x0($a0)
    nop
    and $v0, $a1, $t6
    bne $v0, $zero, .L80037838
     and $v0, $a1, $t4
    lw $a3, 0x0($t0)
    nop
    and $v1, $a3, $t4
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L8003782C
     addiu $a2, $a2, 0x1
    sw $a1, 0x0($t0)
    lw $v0, 0x4($a0)
    lw $v1, 0x4($t0)
    sw $v0, 0x4($t0)
    sw $a3, 0x0($a0)
    sw $v1, 0x4($a0)
.L8003782C:
    slt $v0, $t3, $a2
    beq $v0, $zero, .L800377E8
     addiu $a0, $a0, 0x8
.L80037838:
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    addiu $t1, $t1, 0x1
    slt $v0, $v1, $t1
    beq $v0, $zero, .L800377B4
     addiu $t2, $t2, 0x8
.L80037850:
    lui $a1, %hi(D_8004AB54)
    lw $a1, %lo(D_8004AB54)($a1)
    nop
    bltz $a1, .L800378D4
     addu $t1, $zero, $zero
    lui $t0, 0x4000
    lui $a3, 0x2FFF
    lui $a2, %hi(D_8004AB58)
    lw $a2, %lo(D_8004AB58)($a2)
    ori $a3, $a3, 0xFFFF
    addu $a0, $a2, $zero
.L8003787C:
    lw $v1, 0x0($a0)
    nop
    and $v0, $v1, $t0
    bne $v0, $zero, .L800378D4
     nop
    bne $v1, $a3, .L800378BC
     sll $v0, $a1, 3
    addu $v0, $v0, $a2
    lw $v1, 0x0($v0)
    nop
    sw $v1, 0x0($a0)
    lw $v0, 0x4($v0)
    lui $at, %hi(D_8004AB54)
    sw $t1, %lo(D_8004AB54)($at)
    j .L800378D4
     sw $v0, 0x4($a0)
.L800378BC:
    lui $a1, %hi(D_8004AB54)
    lw $a1, %lo(D_8004AB54)($a1)
    addiu $t1, $t1, 0x1
    slt $v0, $a1, $t1
    beq $v0, $zero, .L8003787C
     addiu $a0, $a0, 0x8
.L800378D4:
    lui $v0, %hi(D_8004AB54)
    lw $v0, %lo(D_8004AB54)($v0)
    nop
    addiu $t1, $v0, -0x1
    bltz $t1, .L8003795C
     sll $v0, $t1, 3
    lui $t0, 0x8000
    lui $a2, 0xFFF
    ori $a2, $a2, 0xFFFF
    lui $a3, 0x4000
    lui $a1, %hi(D_8004AB58)
    lw $a1, %lo(D_8004AB58)($a1)
    nop
    addu $a0, $v0, $a1
.L8003790C:
    lw $v1, 0x0($a0)
    nop
    and $v0, $v1, $t0
    beq $v0, $zero, .L8003795C
     and $v0, $v1, $a2
    lui $v1, %hi(D_8004AB54)
    lw $v1, %lo(D_8004AB54)($v1)
    or $v0, $v0, $a3
    sw $v0, 0x0($a0)
    lw $v0, 0x4($a0)
    lui $at, %hi(D_8004AB54)
    sw $t1, %lo(D_8004AB54)($at)
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    lw $v1, 0x4($v1)
    addiu $t1, $t1, -0x1
    addu $v0, $v0, $v1
    sw $v0, 0x4($a0)
    bgez $t1, .L8003790C
     addiu $a0, $a0, -0x8
.L8003795C:
    jr $ra
     nop

# @library main 80037964 SpuSetNoiseVoice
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

# @library main 80037988 _SpuSetAnyVoice
.section .text._SpuSetAnyVoice, "ax", @progbits
.globl _SpuSetAnyVoice
_SpuSetAnyVoice:
    addu $t1, $a0, $zero
    lui $v0, %hi(D_8004AAEC)
    lw $v0, %lo(D_8004AAEC)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800379B4
     addu $t0, $a1, $zero
    lui $a0, %hi(D_80077DA0)
    addiu $a0, $a0, %lo(D_80077DA0)
    j .L800379C0
     sll $v0, $a3, 1
.L800379B4:
    lui $a0, %hi(D_8004AAF4)
    lw $a0, %lo(D_8004AAF4)($a0)
    sll $v0, $a3, 1
.L800379C0:
    addu $v0, $v0, $a0
    lhu $v1, 0x0($v0)
    sll $v0, $a2, 1
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    andi $v1, $v1, 0xFF
    sll $v1, $v1, 16
    beq $t1, $zero, .L80037AAC
     or $t2, $v0, $v1
    ori $v0, $zero, 0x1
    bne $t1, $v0, .L80037B84
     lui $v0, 0xFF
    lui $v0, %hi(D_8004AAEC)
    lw $v0, %lo(D_8004AAEC)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80037A64
     sll $v1, $a2, 1
    lui $a1, %hi(D_80077DA0)
    addiu $a1, $a1, %lo(D_80077DA0)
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
    lui $v1, %hi(D_8004A6B8)
    lw $v1, %lo(D_8004A6B8)($v1)
    sllv $v0, $t1, $v0
    or $v0, $v0, $v1
    lui $at, %hi(D_8004A6B8)
    sw $v0, %lo(D_8004A6B8)($at)
    j .L80037A9C
     lui $v0, 0xFF
.L80037A64:
    lui $a1, %hi(D_8004AAF4)
    lw $a1, %lo(D_8004AAF4)($a1)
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
.L80037A9C:
    ori $v0, $v0, 0xFFFF
    and $v0, $t0, $v0
    j .L80037B80
     or $t2, $t2, $v0
.L80037AAC:
    lui $v0, %hi(D_8004AAEC)
    lw $v0, %lo(D_8004AAEC)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80037B2C
     sll $v1, $a2, 1
    lui $a1, %hi(D_80077DA0)
    addiu $a1, $a1, %lo(D_80077DA0)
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
    lui $a0, %hi(D_8004A6B8)
    lw $a0, %lo(D_8004A6B8)($a0)
    sllv $v0, $v0, $v1
    or $v0, $v0, $a0
    lui $at, %hi(D_8004A6B8)
    sw $v0, %lo(D_8004A6B8)($at)
    j .L80037B70
     lui $v0, 0xFF
.L80037B2C:
    lui $a1, %hi(D_8004AAF4)
    lw $a1, %lo(D_8004AAF4)($a1)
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
.L80037B70:
    ori $v0, $v0, 0xFFFF
    and $v0, $t0, $v0
    nor $v0, $zero, $v0
    and $t2, $t2, $v0
.L80037B80:
    lui $v0, 0xFF
.L80037B84:
    ori $v0, $v0, 0xFFFF
    jr $ra
     and $v0, $t2, $v0

# @library main 80037B90 SpuSetNoiseClock
.section .text.SpuSetNoiseClock, "ax", @progbits
.globl SpuSetNoiseClock
SpuSetNoiseClock:
    addu $v0, $a0, $zero
    bgez $v0, .L80037BA4
     addu $a1, $v0, $zero
    j .L80037BB4
     addu $a1, $zero, $zero
.L80037BA4:
    slti $v0, $a1, 0x40
    bne $v0, $zero, .L80037BB4
     nop
    ori $a1, $zero, 0x3F
.L80037BB4:
    lui $a0, %hi(D_8004AAF4)
    lw $a0, %lo(D_8004AAF4)($a0)
    andi $v0, $a1, 0x3F
    lhu $v1, 0x1AA($a0)
    sll $v0, $v0, 8
    andi $v1, $v1, 0xC0FF
    or $v1, $v1, $v0
    addu $v0, $a1, $zero
    sh $v1, 0x1AA($a0)
    jr $ra
     nop

# @library main 80037BE0 SpuRead
.section .text.SpuRead, "ax", @progbits
.globl SpuRead
SpuRead:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $v0, 0x7
    ori $v0, $v0, 0xEFF0
    sltu $v0, $v0, $s0
    beq $v0, $zero, .L80037C08
     sw $ra, 0x14($sp)
    lui $s0, 0x7
    ori $s0, $s0, 0xEFF0
.L80037C08:
    jal _spu_Fr
     addu $a1, $s0, $zero
    lui $v0, %hi(D_8004AB2C)
    lw $v0, %lo(D_8004AB2C)($v0)
    nop
    bne $v0, $zero, .L80037C2C
     addu $v0, $s0, $zero
    lui $at, %hi(D_8004AB28)
    sw $zero, %lo(D_8004AB28)($at)
.L80037C2C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80037C40 SpuSetReverb
.section .text.SpuSetReverb, "ax", @progbits
.globl SpuSetReverb
SpuSetReverb:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $s0, $zero, .L80037C68
     sw $ra, 0x14($sp)
    ori $v0, $zero, 0x1
    beq $s0, $v0, .L80037C88
     nop
    j .L80037CF4
     nop
.L80037C68:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    lui $at, %hi(D_8004A694)
    sw $zero, %lo(D_8004A694)($at)
    j .L80037CF0
     andi $v1, $v1, 0xFF7F
.L80037C88:
    lui $v0, %hi(D_8004A698)
    lw $v0, %lo(D_8004A698)($v0)
    nop
    beq $v0, $s0, .L80037CD4
     nop
    lui $a0, %hi(D_8004A69C)
    lw $a0, %lo(D_8004A69C)($a0)
    jal _SpuIsInAllocateArea_
     nop
    beq $v0, $zero, .L80037CD4
     nop
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    lui $at, %hi(D_8004A694)
    sw $zero, %lo(D_8004A694)($at)
    j .L80037CF0
     andi $v1, $v1, 0xFF7F
.L80037CD4:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    lui $at, %hi(D_8004A694)
    sw $s0, %lo(D_8004A694)($at)
    ori $v1, $v1, 0x80
.L80037CF0:
    sh $v1, 0x1AA($v0)
.L80037CF4:
    lui $v0, %hi(D_8004A694)
    lw $v0, %lo(D_8004A694)($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80037D10 _SpuIsInAllocateArea
.section .text._SpuIsInAllocateArea, "ax", @progbits
.globl _SpuIsInAllocateArea
_SpuIsInAllocateArea:
    lui $v0, %hi(D_8004AB58)
    lw $v0, %lo(D_8004AB58)($v0)
    nop
    bne $v0, $zero, .L80037D2C
     lui $t0, 0x8000
    j .L80037D88
     addu $v0, $zero, $zero
.L80037D2C:
    lui $a3, 0x4000
    lui $a2, 0xFFF
    ori $a2, $a2, 0xFFFF
    addu $a1, $v0, $zero
.L80037D3C:
    lw $v1, 0x0($a1)
    nop
    and $v0, $v1, $t0
    bne $v0, $zero, .L80037D7C
     and $v0, $v1, $a3
    bne $v0, $zero, .L80037D84
     and $v1, $v1, $a2
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L80037D88
     ori $v0, $zero, 0x1
    lw $v0, 0x4($a1)
    nop
    addu $v0, $v1, $v0
    sltu $v0, $a0, $v0
    bne $v0, $zero, .L80037D88
     ori $v0, $zero, 0x1
.L80037D7C:
    j .L80037D3C
     addiu $a1, $a1, 0x8
.L80037D84:
    addu $v0, $zero, $zero
.L80037D88:
    jr $ra
     nop

# @library main 80037D90 _SpuIsInAllocateArea_
.section .text._SpuIsInAllocateArea_, "ax", @progbits
.globl _SpuIsInAllocateArea_
_SpuIsInAllocateArea_:
    lui $v0, %hi(D_8004AB1C)
    lw $v0, %lo(D_8004AB1C)($v0)
    lui $v1, %hi(D_8004AB58)
    lw $v1, %lo(D_8004AB58)($v1)
    nop
    bne $v1, $zero, .L80037DB4
     sllv $a0, $a0, $v0
    j .L80037E14
     addu $v0, $zero, $zero
.L80037DB4:
    lui $t0, 0x8000
    lui $a3, 0x4000
    lui $a2, 0xFFF
    ori $a2, $a2, 0xFFFF
    addu $a1, $v1, $zero
.L80037DC8:
    lw $v1, 0x0($a1)
    nop
    and $v0, $v1, $t0
    bne $v0, $zero, .L80037E08
     and $v0, $v1, $a3
    bne $v0, $zero, .L80037E10
     and $v1, $v1, $a2
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L80037E14
     ori $v0, $zero, 0x1
    lw $v0, 0x4($a1)
    nop
    addu $v0, $v1, $v0
    sltu $v0, $a0, $v0
    bne $v0, $zero, .L80037E14
     ori $v0, $zero, 0x1
.L80037E08:
    j .L80037DC8
     addiu $a1, $a1, 0x8
.L80037E10:
    addu $v0, $zero, $zero
.L80037E14:
    jr $ra
     nop

# @library main 80037E1C SpuSetReverbModeParam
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
    bne $s5, $zero, .L80037E7C
     sw $zero, 0x10($sp)
    andi $v0, $s3, 0x1
    beq $v0, $zero, .L80037F9C
     nop
.L80037E7C:
    lw $s0, 0x4($s2)
    nop
    andi $v0, $s0, 0x100
    beq $v0, $zero, .L80037E9C
     addiu $v0, $zero, -0x101
    and $s0, $s0, $v0
    ori $t0, $zero, 0x1
    sw $t0, 0x58($sp)
.L80037E9C:
    sltiu $v0, $s0, 0xA
    beq $v0, $zero, .L80037ECC
     sll $v0, $s0, 2
    lui $at, %hi(D_8004AB5C)
    addu $at, $at, $v0
    lw $a0, %lo(D_8004AB5C)($at)
    lui $s1, %hi(D_8004AB5C)
    addiu $s1, $s1, %lo(D_8004AB5C)
    jal _SpuIsInAllocateArea_
     nop
    beq $v0, $zero, .L80037ED4
     ori $s4, $zero, 0x1
.L80037ECC:
    j .L800382F8
     addiu $v0, $zero, -0x1
.L80037ED4:
    addiu $a2, $sp, 0x10
    ori $a1, $zero, 0x43
    lui $at, %hi(D_8004A6A4)
    sw $s0, %lo(D_8004A6A4)($at)
    lui $v1, %hi(D_8004A6A4)
    lw $v1, %lo(D_8004A6A4)($v1)
    addiu $a3, $zero, -0x1
    sll $a0, $v1, 2
    addu $a0, $a0, $s1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_8004ABAC)
    addiu $v1, $v1, %lo(D_8004ABAC)
    lw $a0, 0x0($a0)
    addu $v1, $v0, $v1
    lui $at, %hi(D_8004A69C)
    sw $a0, %lo(D_8004A69C)($at)
.L80037F1C:
    lbu $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a1, $a1, -0x1
    sb $v0, 0x0($a2)
    bne $a1, $a3, .L80037F1C
     addiu $a2, $a2, 0x1
    lui $v1, %hi(D_8004A6A4)
    lw $v1, %lo(D_8004A6A4)($v1)
    ori $v0, $zero, 0x7
    beq $v1, $v0, .L80037F58
     ori $v0, $zero, 0x8
    beq $v1, $v0, .L80037F74
     ori $v0, $zero, 0x7F
    j .L80037F8C
     nop
.L80037F58:
    ori $v0, $zero, 0x7F
    lui $at, %hi(D_8004A6B0)
    sw $v0, %lo(D_8004A6B0)($at)
    lui $at, %hi(D_8004A6AC)
    sw $v0, %lo(D_8004A6AC)($at)
    j .L80037F9C
     nop
.L80037F74:
    lui $at, %hi(D_8004A6B0)
    sw $zero, %lo(D_8004A6B0)($at)
    lui $at, %hi(D_8004A6AC)
    sw $v0, %lo(D_8004A6AC)($at)
    j .L80037F9C
     nop
.L80037F8C:
    lui $at, %hi(D_8004A6B0)
    sw $zero, %lo(D_8004A6B0)($at)
    lui $at, %hi(D_8004A6AC)
    sw $zero, %lo(D_8004A6AC)($at)
.L80037F9C:
    bne $s5, $zero, .L80037FAC
     andi $v0, $s3, 0x8
    beq $v0, $zero, .L800380C8
     nop
.L80037FAC:
    lui $v1, %hi(D_8004A6A4)
    lw $v1, %lo(D_8004A6A4)($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800380C0
     slti $v0, $v1, 0x7
    bne $v0, $zero, .L800380C0
     nop
    bne $s4, $zero, .L80038024
     ori $s6, $zero, 0x1
    addiu $a1, $sp, 0x10
    ori $a0, $zero, 0x43
    lui $v0, %hi(D_8004A6A4)
    lw $v0, %lo(D_8004A6A4)($v0)
    addiu $a2, $zero, -0x1
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_8004ABAC)
    addiu $v0, $v0, %lo(D_8004ABAC)
    addu $v1, $v1, $v0
.L80038000:
    lbu $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($a1)
    bne $a0, $a2, .L80038000
     addiu $a1, $a1, 0x1
    lui $v0, 0xC01
    ori $v0, $v0, 0x1C00
    sw $v0, 0x10($sp)
.L80038024:
    lui $a2, 0x8102
    lw $a0, 0xC($s2)
    ori $a2, $a2, 0x409
    sll $v1, $a0, 13
    mult $v1, $a2
    mfhi $v0
    sll $a1, $a0, 12
    nop
    mult $a1, $a2
    lui $at, %hi(D_8004A6AC)
    sw $a0, %lo(D_8004A6AC)($at)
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
    j .L800380C8
     sh $v1, 0x4A($sp)
.L800380C0:
    lui $at, %hi(D_8004A6AC)
    sw $zero, %lo(D_8004A6AC)($at)
.L800380C8:
    bne $s5, $zero, .L800380D8
     andi $v0, $s3, 0x10
    beq $v0, $zero, .L800381A8
     nop
.L800380D8:
    lui $v1, %hi(D_8004A6A4)
    lw $v1, %lo(D_8004A6A4)($v1)
    nop
    slti $v0, $v1, 0x9
    beq $v0, $zero, .L800381A0
     slti $v0, $v1, 0x7
    bne $v0, $zero, .L800381A0
     nop
    bne $s4, $zero, .L80038160
     ori $fp, $zero, 0x1
    bne $s6, $zero, .L80038150
     addiu $a1, $sp, 0x10
    ori $a0, $zero, 0x43
    lui $v0, %hi(D_8004A6A4)
    lw $v0, %lo(D_8004A6A4)($v0)
    addiu $a2, $zero, -0x1
    sll $v1, $v0, 4
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(D_8004ABAC)
    addiu $v0, $v0, %lo(D_8004ABAC)
    addu $v1, $v1, $v0
.L80038130:
    lbu $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($a1)
    bne $a0, $a2, .L80038130
     addiu $a1, $a1, 0x1
    j .L8003815C
     ori $v0, $zero, 0x80
.L80038150:
    lw $v0, 0x10($sp)
    nop
    ori $v0, $v0, 0x80
.L8003815C:
    sw $v0, 0x10($sp)
.L80038160:
    lui $a0, 0x8102
    lw $v0, 0x10($s2)
    ori $a0, $a0, 0x409
    sll $v1, $v0, 7
    addu $v1, $v1, $v0
    sll $v1, $v1, 8
    mult $v1, $a0
    lui $at, %hi(D_8004A6B0)
    sw $v0, %lo(D_8004A6B0)($at)
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 6
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    j .L800381A8
     sh $v0, 0x22($sp)
.L800381A0:
    lui $at, %hi(D_8004A6B0)
    sw $zero, %lo(D_8004A6B0)($at)
.L800381A8:
    beq $s4, $zero, .L800381EC
     nop
    lui $a0, %hi(D_8004AAF4)
    lw $a0, %lo(D_8004AAF4)($a0)
    nop
    lhu $v0, 0x1AA($a0)
    nop
    srl $v0, $v0, 7
    andi $s7, $v0, 0x1
    beq $s7, $zero, .L80038254
     nop
    lhu $v1, 0x1AA($a0)
    nop
    andi $v1, $v1, 0xFF7F
    sh $v1, 0x1AA($a0)
    j .L80038254
     nop
.L800381EC:
    bne $s5, $zero, .L800381FC
     andi $v0, $s3, 0x2
    beq $v0, $zero, .L8003821C
     nop
.L800381FC:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    lhu $v1, 0x8($s2)
    nop
    sh $v1, 0x184($v0)
    lhu $v0, 0x8($s2)
    lui $at, %hi(D_8004A6A8)
    sh $v0, %lo(D_8004A6A8)($at)
.L8003821C:
    bne $s5, $zero, .L8003822C
     andi $v0, $s3, 0x4
    beq $v0, $zero, .L80038278
     nop
.L8003822C:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    lhu $v1, 0xA($s2)
    nop
    sh $v1, 0x186($v0)
    lhu $v0, 0xA($s2)
    lui $at, %hi(D_8004A6AA)
    sh $v0, %lo(D_8004A6AA)($at)
    j .L80038278
     nop
.L80038254:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    sh $zero, 0x184($v0)
    sh $zero, 0x186($v0)
    lui $at, %hi(D_8004A6A8)
    sh $zero, %lo(D_8004A6A8)($at)
    lui $at, %hi(D_8004A6AA)
    sh $zero, %lo(D_8004A6AA)($at)
.L80038278:
    bne $s4, $zero, .L80038290
     nop
    bne $s6, $zero, .L80038290
     nop
    beq $fp, $zero, .L80038298
     nop
.L80038290:
    jal _spu_setReverbAttr
     addiu $a0, $sp, 0x10
.L80038298:
    lw $t0, 0x58($sp)
    nop
    beq $t0, $zero, .L800382B8
     nop
    lui $a0, %hi(D_8004A6A4)
    lw $a0, %lo(D_8004A6A4)($a0)
    jal SpuClearReverbWorkArea
     nop
.L800382B8:
    beq $s4, $zero, .L800382F4
     ori $a0, $zero, 0xD1
    lui $a1, %hi(D_8004A69C)
    lw $a1, %lo(D_8004A69C)($a1)
    jal _spu_FsetRXX
     addu $a2, $zero, $zero
    beq $s7, $zero, .L800382F8
     addu $v0, $zero, $zero
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x80
    sh $v1, 0x1AA($v0)
.L800382F4:
    addu $v0, $zero, $zero
.L800382F8:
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

# @library main 8003832C _spu_setReverbAttr
.section .text._spu_setReverbAttr, "ax", @progbits
.globl _spu_setReverbAttr
_spu_setReverbAttr:
    lw $a1, 0x0($a0)
    nop
    sltiu $a2, $a1, 0x1
    bne $a2, $zero, .L80038348
     andi $v0, $a1, 0x1
    beq $v0, $zero, .L8003835C
     nop
.L80038348:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x4($a0)
    nop
    sh $v0, 0x1C0($v1)
.L8003835C:
    bne $a2, $zero, .L8003836C
     andi $v0, $a1, 0x2
    beq $v0, $zero, .L80038380
     nop
.L8003836C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x6($a0)
    nop
    sh $v0, 0x1C2($v1)
.L80038380:
    bne $a2, $zero, .L80038390
     andi $v0, $a1, 0x4
    beq $v0, $zero, .L800383A4
     nop
.L80038390:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x8($a0)
    nop
    sh $v0, 0x1C4($v1)
.L800383A4:
    bne $a2, $zero, .L800383B4
     andi $v0, $a1, 0x8
    beq $v0, $zero, .L800383C8
     nop
.L800383B4:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0xA($a0)
    nop
    sh $v0, 0x1C6($v1)
.L800383C8:
    bne $a2, $zero, .L800383D8
     andi $v0, $a1, 0x10
    beq $v0, $zero, .L800383EC
     nop
.L800383D8:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0xC($a0)
    nop
    sh $v0, 0x1C8($v1)
.L800383EC:
    bne $a2, $zero, .L800383FC
     andi $v0, $a1, 0x20
    beq $v0, $zero, .L80038410
     nop
.L800383FC:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0xE($a0)
    nop
    sh $v0, 0x1CA($v1)
.L80038410:
    bne $a2, $zero, .L80038420
     andi $v0, $a1, 0x40
    beq $v0, $zero, .L80038434
     nop
.L80038420:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x1CC($v1)
.L80038434:
    bne $a2, $zero, .L80038444
     andi $v0, $a1, 0x80
    beq $v0, $zero, .L80038458
     nop
.L80038444:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x1CE($v1)
.L80038458:
    bne $a2, $zero, .L80038468
     andi $v0, $a1, 0x100
    beq $v0, $zero, .L8003847C
     nop
.L80038468:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x14($a0)
    nop
    sh $v0, 0x1D0($v1)
.L8003847C:
    bne $a2, $zero, .L8003848C
     andi $v0, $a1, 0x200
    beq $v0, $zero, .L800384A0
     nop
.L8003848C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x16($a0)
    nop
    sh $v0, 0x1D2($v1)
.L800384A0:
    bne $a2, $zero, .L800384B0
     andi $v0, $a1, 0x400
    beq $v0, $zero, .L800384C4
     nop
.L800384B0:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x18($a0)
    nop
    sh $v0, 0x1D4($v1)
.L800384C4:
    bne $a2, $zero, .L800384D4
     andi $v0, $a1, 0x800
    beq $v0, $zero, .L800384E8
     nop
.L800384D4:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x1A($a0)
    nop
    sh $v0, 0x1D6($v1)
.L800384E8:
    bne $a2, $zero, .L800384F8
     andi $v0, $a1, 0x1000
    beq $v0, $zero, .L8003850C
     nop
.L800384F8:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x1C($a0)
    nop
    sh $v0, 0x1D8($v1)
.L8003850C:
    bne $a2, $zero, .L8003851C
     andi $v0, $a1, 0x2000
    beq $v0, $zero, .L80038530
     nop
.L8003851C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x1E($a0)
    nop
    sh $v0, 0x1DA($v1)
.L80038530:
    bne $a2, $zero, .L80038540
     andi $v0, $a1, 0x4000
    beq $v0, $zero, .L80038554
     nop
.L80038540:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x20($a0)
    nop
    sh $v0, 0x1DC($v1)
.L80038554:
    bne $a2, $zero, .L80038564
     andi $v0, $a1, 0x8000
    beq $v0, $zero, .L80038578
     nop
.L80038564:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x22($a0)
    nop
    sh $v0, 0x1DE($v1)
.L80038578:
    bne $a2, $zero, .L8003858C
     lui $v0, 0x1
    and $v0, $a1, $v0
    beq $v0, $zero, .L800385A0
     nop
.L8003858C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x24($a0)
    nop
    sh $v0, 0x1E0($v1)
.L800385A0:
    bne $a2, $zero, .L800385B4
     lui $v0, 0x2
    and $v0, $a1, $v0
    beq $v0, $zero, .L800385C8
     nop
.L800385B4:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x26($a0)
    nop
    sh $v0, 0x1E2($v1)
.L800385C8:
    bne $a2, $zero, .L800385DC
     lui $v0, 0x4
    and $v0, $a1, $v0
    beq $v0, $zero, .L800385F0
     nop
.L800385DC:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x28($a0)
    nop
    sh $v0, 0x1E4($v1)
.L800385F0:
    bne $a2, $zero, .L80038604
     lui $v0, 0x8
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038618
     nop
.L80038604:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x2A($a0)
    nop
    sh $v0, 0x1E6($v1)
.L80038618:
    bne $a2, $zero, .L8003862C
     lui $v0, 0x10
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038640
     nop
.L8003862C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x2C($a0)
    nop
    sh $v0, 0x1E8($v1)
.L80038640:
    bne $a2, $zero, .L80038654
     lui $v0, 0x20
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038668
     nop
.L80038654:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x2E($a0)
    nop
    sh $v0, 0x1EA($v1)
.L80038668:
    bne $a2, $zero, .L8003867C
     lui $v0, 0x40
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038690
     nop
.L8003867C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x30($a0)
    nop
    sh $v0, 0x1EC($v1)
.L80038690:
    bne $a2, $zero, .L800386A4
     lui $v0, 0x80
    and $v0, $a1, $v0
    beq $v0, $zero, .L800386B8
     nop
.L800386A4:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x32($a0)
    nop
    sh $v0, 0x1EE($v1)
.L800386B8:
    bne $a2, $zero, .L800386CC
     lui $v0, 0x100
    and $v0, $a1, $v0
    beq $v0, $zero, .L800386E0
     nop
.L800386CC:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x34($a0)
    nop
    sh $v0, 0x1F0($v1)
.L800386E0:
    bne $a2, $zero, .L800386F4
     lui $v0, 0x200
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038708
     nop
.L800386F4:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x36($a0)
    nop
    sh $v0, 0x1F2($v1)
.L80038708:
    bne $a2, $zero, .L8003871C
     lui $v0, 0x400
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038730
     nop
.L8003871C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x38($a0)
    nop
    sh $v0, 0x1F4($v1)
.L80038730:
    bne $a2, $zero, .L80038744
     lui $v0, 0x800
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038758
     nop
.L80038744:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x3A($a0)
    nop
    sh $v0, 0x1F6($v1)
.L80038758:
    bne $a2, $zero, .L8003876C
     lui $v0, 0x1000
    and $v0, $a1, $v0
    beq $v0, $zero, .L80038780
     nop
.L8003876C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x3C($a0)
    nop
    sh $v0, 0x1F8($v1)
.L80038780:
    bne $a2, $zero, .L80038794
     lui $v0, 0x2000
    and $v0, $a1, $v0
    beq $v0, $zero, .L800387A8
     nop
.L80038794:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x3E($a0)
    nop
    sh $v0, 0x1FA($v1)
.L800387A8:
    bne $a2, $zero, .L800387BC
     lui $v0, 0x4000
    and $v0, $a1, $v0
    beq $v0, $zero, .L800387D0
     nop
.L800387BC:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x40($a0)
    nop
    sh $v0, 0x1FC($v1)
.L800387D0:
    bne $a2, $zero, .L800387E0
     nop
    bgez $a1, .L800387F4
     nop
.L800387E0:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x42($a0)
    nop
    sh $v0, 0x1FE($v1)
.L800387F4:
    jr $ra
     nop

# @library main 800387FC SpuGetReverbModeParam
.section .text.SpuGetReverbModeParam, "ax", @progbits
.globl SpuGetReverbModeParam
SpuGetReverbModeParam:
    lui $v0, %hi(D_8004A6A4)
    lw $v0, %lo(D_8004A6A4)($v0)
    nop
    sw $v0, 0x4($a0)
    lui $v0, %hi(D_8004A6AC)
    lw $v0, %lo(D_8004A6AC)($v0)
    nop
    sw $v0, 0xC($a0)
    lui $v0, %hi(D_8004A6B0)
    lw $v0, %lo(D_8004A6B0)($v0)
    nop
    sw $v0, 0x10($a0)
    lui $v0, %hi(D_8004A6A8)
    lhu $v0, %lo(D_8004A6A8)($v0)
    nop
    sh $v0, 0x8($a0)
    lui $v0, %hi(D_8004A6AA)
    lhu $v0, %lo(D_8004A6AA)($v0)
    jr $ra
     sh $v0, 0xA($a0)

# @library main 8003884C SpuSetReverbDepth
.section .text.SpuSetReverbDepth, "ax", @progbits
.globl SpuSetReverbDepth
SpuSetReverbDepth:
    lw $a1, 0x0($a0)
    nop
    sltiu $a2, $a1, 0x1
    bne $a2, $zero, .L80038868
     andi $v0, $a1, 0x2
    beq $v0, $zero, .L80038888
     nop
.L80038868:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    lhu $v1, 0x8($a0)
    nop
    sh $v1, 0x184($v0)
    lhu $v0, 0x8($a0)
    lui $at, %hi(D_8004A6A8)
    sh $v0, %lo(D_8004A6A8)($at)
.L80038888:
    bne $a2, $zero, .L8003889C
     nop
    andi $v0, $a1, 0x4
    beq $v0, $zero, .L800388BC
     nop
.L8003889C:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    lhu $v1, 0xA($a0)
    nop
    sh $v1, 0x186($v0)
    lhu $v0, 0xA($a0)
    lui $at, %hi(D_8004A6AA)
    sh $v0, %lo(D_8004A6AA)($at)
.L800388BC:
    jr $ra
     addu $v0, $zero, $zero

# @library main 800388C4 SpuSetReverbVoice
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

# @library main 800388E8 SpuClearReverbWorkArea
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
    beq $v0, $zero, .L80038940
     addu $s5, $zero, $zero
    lui $v1, %hi(D_8004AB5C)
    addiu $v1, $v1, %lo(D_8004AB5C)
    sll $v0, $s0, 2
    addu $s1, $v0, $v1
    lw $a0, 0x0($s1)
    jal _SpuIsInAllocateArea_
     nop
    beq $v0, $zero, .L80038948
     nop
.L80038940:
    j .L80038A5C
     addiu $v0, $zero, -0x1
.L80038948:
    bne $s0, $zero, .L8003896C
     lui $v0, 0x1
    lui $v0, %hi(D_8004AB1C)
    lw $v0, %lo(D_8004AB1C)($v0)
    ori $v1, $zero, 0x10
    sllv $s1, $v1, $v0
    ori $v1, $zero, 0xFFF0
    j .L80038984
     sllv $s2, $v1, $v0
.L8003896C:
    lw $a0, 0x0($s1)
    lui $v1, %hi(D_8004AB1C)
    lw $v1, %lo(D_8004AB1C)($v1)
    subu $v0, $v0, $a0
    sllv $s1, $v0, $v1
    sllv $s2, $a0, $v1
.L80038984:
    lui $s4, %hi(D_8004AB10)
    lw $s4, %lo(D_8004AB10)($s4)
    ori $v0, $zero, 0x1
    bne $s4, $v0, .L800389A4
     nop
    lui $at, %hi(D_8004AB10)
    sw $zero, %lo(D_8004AB10)($at)
    ori $s5, $zero, 0x1
.L800389A4:
    lui $v0, %hi(D_8004AB2C)
    lw $v0, %lo(D_8004AB2C)($v0)
    nop
    beq $v0, $zero, .L800389D0
     ori $s3, $zero, 0x1
    lui $v0, %hi(D_8004AB2C)
    lw $v0, %lo(D_8004AB2C)($v0)
    nop
    sw $v0, 0x10($sp)
    lui $at, %hi(D_8004AB2C)
    sw $zero, %lo(D_8004AB2C)($at)
.L800389D0:
    sltiu $v0, $s1, 0x401
.L800389D4:
    bne $v0, $zero, .L800389E4
     addu $s0, $s1, $zero
    j .L800389E8
     ori $s0, $zero, 0x400
.L800389E4:
    addu $s3, $zero, $zero
.L800389E8:
    ori $a0, $zero, 0x2
    jal _spu_t
     addu $a1, $s2, $zero
    jal _spu_t
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x3
    lui $a1, %hi(D_8004A6EC)
    addiu $a1, $a1, %lo(D_8004A6EC)
    jal _spu_t
     addu $a2, $s0, $zero
    lui $a0, %hi(D_8004A688)
    lw $a0, %lo(D_8004A688)($a0)
    addiu $s1, $s1, -0x400
    jal WaitEvent
     addiu $s2, $s2, 0x400
    bne $s3, $zero, .L800389D4
     sltiu $v0, $s1, 0x401
    beq $s5, $zero, .L80038A3C
     nop
    lui $at, %hi(D_8004AB10)
    sw $s4, %lo(D_8004AB10)($at)
.L80038A3C:
    lw $v0, 0x10($sp)
    nop
    beq $v0, $zero, .L80038A5C
     addu $v0, $zero, $zero
    lw $v0, 0x10($sp)
    lui $at, %hi(D_8004AB2C)
    sw $v0, %lo(D_8004AB2C)($at)
    addu $v0, $zero, $zero
.L80038A5C:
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

# @library main 80038A84 SpuSetIRQ
.section .text.SpuSetIRQ, "ax", @progbits
.globl SpuSetIRQ
SpuSetIRQ:
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L80038A9C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x3
    bne $a0, $v0, .L80038B1C
     ori $v0, $zero, 0x1
.L80038A9C:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    andi $v1, $v1, 0xFFBF
    sh $v1, 0x1AA($v0)
    lhu $v0, 0x1AA($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L80038B18
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L80038AD0:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L80038AF4
     nop
    lui $a0, %hi(D_800104FC)
    addiu $a0, $a0, %lo(D_800104FC)
    lui $a1, %hi(D_8001050C)
    addiu $a1, $a1, %lo(D_8001050C)
    j .L80038B7C
     nop
.L80038AF4:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v0, 0x1AA($v0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L80038AD0
     addiu $v1, $v1, 0x1
    addiu $v1, $v1, -0x1
.L80038B18:
    ori $v0, $zero, 0x1
.L80038B1C:
    beq $a0, $v0, .L80038B2C
     ori $v0, $zero, 0x3
    bne $a0, $v0, .L80038BB4
     addu $v0, $a0, $zero
.L80038B2C:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x40
    sh $v1, 0x1AA($v0)
    lhu $v0, 0x1AA($v0)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L80038BB0
     addu $v1, $zero, $zero
    addiu $v1, $v1, 0x1
.L80038B60:
    sltiu $v0, $v1, 0xF01
    bne $v0, $zero, .L80038B8C
     nop
    lui $a0, %hi(D_800104FC)
    addiu $a0, $a0, %lo(D_800104FC)
    lui $a1, %hi(D_8001051C)
    addiu $a1, $a1, %lo(D_8001051C)
.L80038B7C:
    jal printf
     nop
    j .L80038BB4
     addiu $v0, $zero, -0x1
.L80038B8C:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v0, 0x1AA($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L80038B60
     addiu $v1, $v1, 0x1
    addiu $v1, $v1, -0x1
.L80038BB0:
    addu $v0, $a0, $zero
.L80038BB4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038BC4 SpuSetIRQAddr
.section .text.SpuSetIRQAddr, "ax", @progbits
.globl SpuSetIRQAddr
SpuSetIRQAddr:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    lui $v0, 0x7
    ori $v0, $v0, 0xFFF8
    sltu $v0, $v0, $a1
    bne $v0, $zero, .L80038BF0
     sw $ra, 0x10($sp)
    jal _spu_FsetRXXa
     ori $a0, $zero, 0xD2
    j .L80038BF4
     nop
.L80038BF0:
    addu $v0, $zero, $zero
.L80038BF4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038C04 SpuSetIRQCallback
.section .text.SpuSetIRQCallback, "ax", @progbits
.globl SpuSetIRQCallback
SpuSetIRQCallback:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_8004AB30)
    lw $s0, %lo(D_8004AB30)($s0)
    nop
    beq $a0, $s0, .L80038C30
     sw $ra, 0x14($sp)
    lui $at, %hi(D_8004AB30)
    sw $a0, %lo(D_8004AB30)($at)
    jal _SpuCallback
     nop
.L80038C30:
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038C48 _SpuCallback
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

# @library main 80038C6C SpuSetKey
.section .text.SpuSetKey, "ax", @progbits
.globl SpuSetKey
SpuSetKey:
    lui $v0, 0xFF
    ori $v0, $v0, 0xFFFF
    and $a1, $a1, $v0
    addu $a2, $a1, $zero
    srl $t0, $a1, 16
    beq $a0, $zero, .L80038D7C
     addu $a3, $t0, $zero
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L80038E68
     nop
    lui $v0, %hi(D_8004AAEC)
    lw $v0, %lo(D_8004AAEC)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80038D58
     nop
    lui $v0, %hi(D_80077F28)
    addiu $v0, $v0, %lo(D_80077F28)
    sh $a2, 0x0($v0)
    lui $at, %hi(D_80077F2A)
    sh $a3, %lo(D_80077F2A)($at)
    lui $v0, %hi(D_8004A6B8)
    lw $v0, %lo(D_8004A6B8)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_8004A6B8)
    sw $v0, %lo(D_8004A6B8)($at)
    lui $v0, %hi(D_8004A6B4)
    lw $v0, %lo(D_8004A6B4)($v0)
    nop
    or $v0, $a1, $v0
    lui $at, %hi(D_8004A6B4)
    sw $v0, %lo(D_8004A6B4)($at)
    lui $v0, %hi(D_80077F2C)
    lhu $v0, %lo(D_80077F2C)($v0)
    nop
    and $v0, $v0, $a1
    beq $v0, $zero, .L80038D20
     nop
    lui $v0, %hi(D_80077F2C)
    lhu $v0, %lo(D_80077F2C)($v0)
    nor $v1, $zero, $a1
    and $v0, $v0, $v1
    lui $at, %hi(D_80077F2C)
    sh $v0, %lo(D_80077F2C)($at)
.L80038D20:
    lui $v0, %hi(D_80077F2E)
    lhu $v0, %lo(D_80077F2E)($v0)
    nop
    and $v0, $v0, $t0
    beq $v0, $zero, .L80038E68
     nop
    lui $v0, %hi(D_80077F2E)
    lhu $v0, %lo(D_80077F2E)($v0)
    nor $v1, $zero, $t0
    and $v0, $v0, $v1
    lui $at, %hi(D_80077F2E)
    sh $v0, %lo(D_80077F2E)($at)
    j .L80038E68
     nop
.L80038D58:
    lui $v0, %hi(D_8004A68C)
    lw $v0, %lo(D_8004A68C)($v0)
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    or $v0, $a1, $v0
    sh $a2, 0x188($v1)
    sh $a3, 0x18A($v1)
    j .L80038E60
     nop
.L80038D7C:
    lui $v0, %hi(D_8004AAEC)
    lw $v0, %lo(D_8004AAEC)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80038E40
     nop
    lui $v0, %hi(D_80077F2C)
    addiu $v0, $v0, %lo(D_80077F2C)
    sh $a2, 0x0($v0)
    lui $at, %hi(D_80077F2E)
    sh $a3, %lo(D_80077F2E)($at)
    lui $v0, %hi(D_8004A6B8)
    lw $v0, %lo(D_8004A6B8)($v0)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_8004A6B8)
    sw $v0, %lo(D_8004A6B8)($at)
    lui $v0, %hi(D_8004A6B4)
    lw $v0, %lo(D_8004A6B4)($v0)
    nor $v1, $zero, $a1
    and $v0, $v1, $v0
    lui $at, %hi(D_8004A6B4)
    sw $v0, %lo(D_8004A6B4)($at)
    lui $v0, %hi(D_80077F28)
    lhu $v0, %lo(D_80077F28)($v0)
    nop
    and $v0, $v0, $a1
    beq $v0, $zero, .L80038E08
     nop
    lui $v0, %hi(D_80077F28)
    lhu $v0, %lo(D_80077F28)($v0)
    nop
    and $v0, $v0, $v1
    lui $at, %hi(D_80077F28)
    sh $v0, %lo(D_80077F28)($at)
.L80038E08:
    lui $v0, %hi(D_80077F2A)
    lhu $v0, %lo(D_80077F2A)($v0)
    nop
    and $v0, $v0, $t0
    beq $v0, $zero, .L80038E68
     nop
    lui $v0, %hi(D_80077F2A)
    lhu $v0, %lo(D_80077F2A)($v0)
    nor $v1, $zero, $t0
    and $v0, $v0, $v1
    lui $at, %hi(D_80077F2A)
    sh $v0, %lo(D_80077F2A)($at)
    j .L80038E68
     nop
.L80038E40:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    lui $v1, %hi(D_8004A68C)
    lw $v1, %lo(D_8004A68C)($v1)
    sh $a2, 0x18C($v0)
    sh $a3, 0x18E($v0)
    nor $v0, $zero, $a1
    and $v0, $v0, $v1
.L80038E60:
    lui $at, %hi(D_8004A68C)
    sw $v0, %lo(D_8004A68C)($at)
.L80038E68:
    jr $ra
     nop

# @library main 80038E70 SpuGetKeyStatus
.section .text.SpuGetKeyStatus, "ax", @progbits
.globl SpuGetKeyStatus
SpuGetKeyStatus:
    addiu $a1, $zero, -0x1
    addu $v1, $zero, $zero
    ori $a2, $zero, 0x1
    sllv $v0, $a2, $v1
.L80038E80:
    and $v0, $a0, $v0
    bne $v0, $zero, .L80038EB0
     nop
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x18
    bne $v0, $zero, .L80038E80
     sllv $v0, $a2, $v1
.L80038E9C:
    addiu $v0, $zero, -0x1
    bne $a1, $v0, .L80038EB8
     sll $v1, $a1, 4
    j .L80038EFC
     nop
.L80038EB0:
    j .L80038E9C
     addu $a1, $v1, $zero
.L80038EB8:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    lui $a0, %hi(D_8004A68C)
    lw $a0, %lo(D_8004A68C)($a0)
    addu $v1, $v1, $v0
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $a1
    and $v0, $v0, $a0
    lhu $v1, 0xC($v1)
    beq $v0, $zero, .L80038EF4
     nop
    beq $v1, $zero, .L80038EFC
     ori $v0, $zero, 0x3
    j .L80038EFC
     ori $v0, $zero, 0x1
.L80038EF4:
    sltu $v0, $zero, $v1
    sll $v0, $v0, 1
.L80038EFC:
    jr $ra
     nop

# @library main 80038F04 SpuWrite
.section .text.SpuWrite, "ax", @progbits
.globl SpuWrite
SpuWrite:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $v0, 0x7
    ori $v0, $v0, 0xEFF0
    sltu $v0, $v0, $s0
    beq $v0, $zero, .L80038F2C
     sw $ra, 0x14($sp)
    lui $s0, 0x7
    ori $s0, $s0, 0xEFF0
.L80038F2C:
    jal _spu_Fw
     addu $a1, $s0, $zero
    lui $v0, %hi(D_8004AB2C)
    lw $v0, %lo(D_8004AB2C)($v0)
    nop
    bne $v0, $zero, .L80038F50
     addu $v0, $s0, $zero
    lui $at, %hi(D_8004AB28)
    sw $zero, %lo(D_8004AB28)($at)
.L80038F50:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038F64 SpuSetTransferStartAddr
.section .text.SpuSetTransferStartAddr, "ax", @progbits
.globl SpuSetTransferStartAddr
SpuSetTransferStartAddr:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    lui $v0, 0x7
    ori $v0, $v0, 0xEFE8
    addiu $v1, $a1, -0x1010
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L80038FA4
     sw $ra, 0x10($sp)
    jal _spu_FsetRXXa
     addiu $a0, $zero, -0x1
    lui $at, %hi(D_8004AB0C)
    sh $v0, %lo(D_8004AB0C)($at)
    lui $v0, %hi(D_8004AB0C)
    lhu $v0, %lo(D_8004AB0C)($v0)
    j .L80038FA8
     nop
.L80038FA4:
    addu $v0, $zero, $zero
.L80038FA8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80038FB8 SpuSetTransferMode
.section .text.SpuSetTransferMode, "ax", @progbits
.globl SpuSetTransferMode
SpuSetTransferMode:
    beq $a0, $zero, .L80038FD0
     ori $v0, $zero, 0x1
    bne $a0, $v0, .L80038FD4
     addu $v0, $zero, $zero
    j .L80038FD4
     ori $v0, $zero, 0x1
.L80038FD0:
    addu $v0, $zero, $zero
.L80038FD4:
    lui $at, %hi(D_8004A690)
    sw $a0, %lo(D_8004A690)($at)
    lui $at, %hi(D_8004AB10)
    sw $v0, %lo(D_8004AB10)($at)
    jr $ra
     nop

# @library main 80038FEC SpuSetTransferCallback
.section .text.SpuSetTransferCallback, "ax", @progbits
.globl SpuSetTransferCallback
SpuSetTransferCallback:
    lui $v0, %hi(D_8004AB2C)
    lw $v0, %lo(D_8004AB2C)($v0)
    nop
    beq $a0, $v0, .L80039008
     nop
    lui $at, %hi(D_8004AB2C)
    sw $a0, %lo(D_8004AB2C)($at)
.L80039008:
    jr $ra
     nop

# @library main 80039010 SpuSetPitchLFOVoice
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

# @library main 80039034 SpuSetCommonAttr
.section .text.SpuSetCommonAttr, "ax", @progbits
.globl SpuSetCommonAttr
SpuSetCommonAttr:
    addiu $sp, $sp, -0x10
    addu $a2, $zero, $zero
    lw $t1, 0x0($a0)
    nop
    sltiu $t2, $t1, 0x1
    bne $t2, $zero, .L80039064
     addu $t0, $zero, $zero
    andi $v0, $t1, 0x1
    beq $v0, $zero, .L80039114
     andi $v0, $t1, 0x4
    beq $v0, $zero, .L800390C8
     nop
.L80039064:
    lh $v1, 0x8($a0)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800390C8
     sll $v0, $v1, 2
    lui $at, %hi(D_8001052C)
    addu $at, $at, $v0
    lw $v0, %lo(D_8001052C)($at)
    nop
    jr $v0
     nop
.L80039090:
    j .L800390D0
     ori $a1, $zero, 0x8000
.L80039098:
    j .L800390D0
     ori $a1, $zero, 0x9000
.L800390A0:
    j .L800390D0
     ori $a1, $zero, 0xA000
.L800390A8:
    j .L800390D0
     ori $a1, $zero, 0xB000
.L800390B0:
    j .L800390D0
     ori $a1, $zero, 0xC000
.L800390B8:
    j .L800390D0
     ori $a1, $zero, 0xD000
.L800390C0:
    j .L800390D0
     ori $a1, $zero, 0xE000
.L800390C8:
    lhu $a2, 0x4($a0)
    addu $a1, $zero, $zero
.L800390D0:
    beq $a1, $zero, .L80039104
     andi $v0, $a2, 0x7FFF
    lh $a3, 0x4($a0)
    nop
    slti $v0, $a3, 0x80
    bne $v0, $zero, .L800390F4
     addu $v1, $a3, $zero
    j .L80039100
     ori $a2, $zero, 0x7F
.L800390F4:
    bgez $a3, .L80039100
     addu $a2, $v1, $zero
    addu $a2, $zero, $zero
.L80039100:
    andi $v0, $a2, 0x7FFF
.L80039104:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    or $v0, $v0, $a1
    sh $v0, 0x180($v1)
.L80039114:
    bne $t2, $zero, .L8003912C
     andi $v0, $t1, 0x2
    beq $v0, $zero, .L800391DC
     andi $v0, $t1, 0x8
    beq $v0, $zero, .L80039190
     nop
.L8003912C:
    lh $v1, 0xA($a0)
    nop
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L80039190
     sll $v0, $v1, 2
    lui $at, %hi(D_8001054C)
    addu $at, $at, $v0
    lw $v0, %lo(D_8001054C)($at)
    nop
    jr $v0
     nop
.L80039158:
    j .L80039198
     ori $a1, $zero, 0x8000
.L80039160:
    j .L80039198
     ori $a1, $zero, 0x9000
.L80039168:
    j .L80039198
     ori $a1, $zero, 0xA000
.L80039170:
    j .L80039198
     ori $a1, $zero, 0xB000
.L80039178:
    j .L80039198
     ori $a1, $zero, 0xC000
.L80039180:
    j .L80039198
     ori $a1, $zero, 0xD000
.L80039188:
    j .L80039198
     ori $a1, $zero, 0xE000
.L80039190:
    lhu $t0, 0x6($a0)
    addu $a1, $zero, $zero
.L80039198:
    beq $a1, $zero, .L800391CC
     andi $v0, $t0, 0x7FFF
    lh $a2, 0x6($a0)
    nop
    slti $v0, $a2, 0x80
    bne $v0, $zero, .L800391BC
     addu $v1, $a2, $zero
    j .L800391C8
     ori $t0, $zero, 0x7F
.L800391BC:
    bgez $a2, .L800391C8
     addu $t0, $v1, $zero
    addu $t0, $zero, $zero
.L800391C8:
    andi $v0, $t0, 0x7FFF
.L800391CC:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    or $v0, $v0, $a1
    sh $v0, 0x182($v1)
.L800391DC:
    bne $t2, $zero, .L800391EC
     andi $v0, $t1, 0x40
    beq $v0, $zero, .L80039200
     nop
.L800391EC:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x10($a0)
    nop
    sh $v0, 0x1B0($v1)
.L80039200:
    bne $t2, $zero, .L80039210
     andi $v0, $t1, 0x80
    beq $v0, $zero, .L80039224
     nop
.L80039210:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x12($a0)
    nop
    sh $v0, 0x1B2($v1)
.L80039224:
    bne $t2, $zero, .L80039234
     andi $v0, $t1, 0x400
    beq $v0, $zero, .L80039248
     nop
.L80039234:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x1C($a0)
    nop
    sh $v0, 0x1B4($v1)
.L80039248:
    bne $t2, $zero, .L80039258
     andi $v0, $t1, 0x800
    beq $v0, $zero, .L8003926C
     nop
.L80039258:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    lhu $v0, 0x1E($a0)
    nop
    sh $v0, 0x1B6($v1)
.L8003926C:
    bne $t2, $zero, .L8003927C
     andi $v0, $t1, 0x100
    beq $v0, $zero, .L800392C0
     nop
.L8003927C:
    lw $v0, 0x14($a0)
    nop
    bne $v0, $zero, .L800392A4
     nop
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    j .L800392BC
     andi $v1, $v1, 0xFFFB
.L800392A4:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x4
.L800392BC:
    sh $v1, 0x1AA($v0)
.L800392C0:
    bne $t2, $zero, .L800392D0
     andi $v0, $t1, 0x200
    beq $v0, $zero, .L80039314
     nop
.L800392D0:
    lw $v0, 0x18($a0)
    nop
    bne $v0, $zero, .L800392F8
     nop
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    j .L80039310
     andi $v1, $v1, 0xFFFE
.L800392F8:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x1
.L80039310:
    sh $v1, 0x1AA($v0)
.L80039314:
    bne $t2, $zero, .L80039324
     andi $v0, $t1, 0x1000
    beq $v0, $zero, .L80039368
     nop
.L80039324:
    lw $v0, 0x20($a0)
    nop
    bne $v0, $zero, .L8003934C
     nop
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    j .L80039364
     andi $v1, $v1, 0xFFF7
.L8003934C:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x8
.L80039364:
    sh $v1, 0x1AA($v0)
.L80039368:
    bne $t2, $zero, .L80039378
     andi $v0, $t1, 0x2000
    beq $v0, $zero, .L800393BC
     nop
.L80039378:
    lw $v0, 0x24($a0)
    nop
    bne $v0, $zero, .L800393A0
     nop
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    j .L800393B8
     andi $v1, $v1, 0xFFFD
.L800393A0:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    nop
    lhu $v1, 0x1AA($v0)
    nop
    ori $v1, $v1, 0x2
.L800393B8:
    sh $v1, 0x1AA($v0)
.L800393BC:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @table main 8001052C D_8001052C
.section .rodata.D_8001052C, "a", @progbits
.globl D_8001052C
D_8001052C:
    .word .L800390C8
    .word .L80039090
    .word .L80039098
    .word .L800390A0
    .word .L800390A8
    .word .L800390B0
    .word .L800390B8
    .word .L800390C0

# @table main 8001054C D_8001054C
.section .rodata.D_8001054C, "a", @progbits
.globl D_8001054C
D_8001054C:
    .word .L80039190
    .word .L80039158
    .word .L80039160
    .word .L80039168
    .word .L80039170
    .word .L80039178
    .word .L80039180
    .word .L80039188

# @library main 800393C8 SpuSetVoiceVolume
.section .text.SpuSetVoiceVolume, "ax", @progbits
.globl SpuSetVoiceVolume
SpuSetVoiceVolume:
    addiu $sp, $sp, -0x8
    andi $a1, $a1, 0x7FFF
    andi $a2, $a2, 0x7FFF
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    ori $v0, $zero, 0x1
    sh $a1, 0x0($a0)
    sh $a2, 0x2($a0)
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L80039430
     nop
.L80039400:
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
.L80039430:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039400
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039450 SpuSetVoiceVolumeAttr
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
    beq $v0, $zero, .L800394C8
     sll $a0, $a0, 3
    sll $v0, $a3, 2
    lui $at, %hi(D_8001056C)
    addu $at, $at, $v0
    lw $v0, %lo(D_8001056C)($at)
    nop
    jr $v0
     nop
.L80039494:
    j .L800394C8
     ori $t0, $zero, 0x8000
.L8003949C:
    j .L800394C8
     ori $t0, $zero, 0x9000
.L800394A4:
    j .L800394C8
     ori $t0, $zero, 0xA000
.L800394AC:
    j .L800394C8
     ori $t0, $zero, 0xB000
.L800394B4:
    j .L800394C8
     ori $t0, $zero, 0xC000
.L800394BC:
    j .L800394C8
     ori $t0, $zero, 0xD000
.L800394C4:
    ori $t0, $zero, 0xE000
.L800394C8:
    andi $a3, $a2, 0x7FFF
    addu $a2, $zero, $zero
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    sll $v0, $a0, 1
    addu $v0, $v0, $v1
    or $v1, $a1, $t0
    sh $v1, 0x0($v0)
    addiu $v0, $t1, -0x1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L8003954C
     sll $v0, $v1, 2
    lui $at, %hi(D_8001058C)
    addu $at, $at, $v0
    lw $v0, %lo(D_8001058C)($at)
    nop
    jr $v0
     nop
.L80039518:
    j .L8003954C
     ori $a2, $zero, 0x8000
.L80039520:
    j .L8003954C
     ori $a2, $zero, 0x9000
.L80039528:
    j .L8003954C
     ori $a2, $zero, 0xA000
.L80039530:
    j .L8003954C
     ori $a2, $zero, 0xB000
.L80039538:
    j .L8003954C
     ori $a2, $zero, 0xC000
.L80039540:
    j .L8003954C
     ori $a2, $zero, 0xD000
.L80039548:
    ori $a2, $zero, 0xE000
.L8003954C:
    lui $v1, %hi(D_8004AAF4)
    lw $v1, %lo(D_8004AAF4)($v1)
    sll $v0, $a0, 1
    addu $v0, $v0, $v1
    or $v1, $a3, $a2
    sh $v1, 0x2($v0)
    ori $v0, $zero, 0x1
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L800395A8
     nop
.L80039578:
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
.L800395A8:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039578
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @table main 8001056C D_8001056C
.section .rodata.D_8001056C, "a", @progbits
.globl D_8001056C
D_8001056C:
    .word .L80039494
    .word .L8003949C
    .word .L800394A4
    .word .L800394AC
    .word .L800394B4
    .word .L800394BC
    .word .L800394C4

# @table main 8001058C D_8001058C
.section .rodata.D_8001058C, "a", @progbits
.globl D_8001058C
D_8001058C:
    .word .L80039518
    .word .L80039520
    .word .L80039528
    .word .L80039530
    .word .L80039538
    .word .L80039540
    .word .L80039548

# @library main 800395C8 SpuSetVoicePitch
.section .text.SpuSetVoicePitch, "ax", @progbits
.globl SpuSetVoicePitch
SpuSetVoicePitch:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
    sll $a0, $a0, 4
    addu $a0, $a0, $v0
    ori $v0, $zero, 0x1
    sh $a1, 0x4($a0)
    sw $v0, 0x4($sp)
    sw $zero, 0x0($sp)
    j .L80039624
     nop
.L800395F4:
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
.L80039624:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800395F4
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039644 SpuSetVoiceStartAddr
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
    j .L8003969C
     nop
.L8003966C:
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
.L8003969C:
    lw $v0, 0x10($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003966C
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800396C0 SpuSetVoiceLoopStartAddr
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
    j .L80039718
     nop
.L800396E8:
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
.L80039718:
    lw $v0, 0x10($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800396E8
     nop
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003973C SpuSetVoiceDR
.section .text.SpuSetVoiceDR, "ax", @progbits
.globl SpuSetVoiceDR
SpuSetVoiceDR:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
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
    j .L800397A8
     nop
.L80039778:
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
.L800397A8:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039778
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 800397C8 SpuSetVoiceSL
.section .text.SpuSetVoiceSL, "ax", @progbits
.globl SpuSetVoiceSL
SpuSetVoiceSL:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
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
    j .L80039830
     nop
.L80039800:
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
.L80039830:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039800
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039850 SpuSetVoiceARAttr
.section .text.SpuSetVoiceARAttr, "ax", @progbits
.globl SpuSetVoiceARAttr
SpuSetVoiceARAttr:
    addiu $sp, $sp, -0x8
    sll $a0, $a0, 4
    xori $a2, $a2, 0x5
    sltiu $a2, $a2, 0x1
    sll $a2, $a2, 7
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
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
    j .L800398CC
     nop
.L8003989C:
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
.L800398CC:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003989C
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 800398EC SpuSetVoiceSRAttr
.section .text.SpuSetVoiceSRAttr, "ax", @progbits
.globl SpuSetVoiceSRAttr
SpuSetVoiceSRAttr:
    addiu $sp, $sp, -0x8
    ori $a3, $zero, 0x100
    ori $v0, $zero, 0x5
    beq $a2, $v0, .L80039938
     sll $v1, $a0, 3
    slti $v0, $a2, 0x6
    beq $v0, $zero, .L8003991C
     ori $v0, $zero, 0x1
    beq $a2, $v0, .L80039930
     nop
    j .L80039944
     nop
.L8003991C:
    ori $v0, $zero, 0x7
    beq $a2, $v0, .L80039940
     nop
    j .L80039944
     nop
.L80039930:
    j .L80039944
     addu $a3, $zero, $zero
.L80039938:
    j .L80039944
     ori $a3, $zero, 0x200
.L80039940:
    ori $a3, $zero, 0x300
.L80039944:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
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
    j .L800399B0
     nop
.L80039980:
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
.L800399B0:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039980
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 800399D0 SpuSetVoiceRRAttr
.section .text.SpuSetVoiceRRAttr, "ax", @progbits
.globl SpuSetVoiceRRAttr
SpuSetVoiceRRAttr:
    addiu $sp, $sp, -0x8
    ori $v0, $zero, 0x3
    beq $a2, $v0, .L800399EC
     addu $a3, $zero, $zero
    xori $v0, $a2, 0x7
    sltiu $v0, $v0, 0x1
    sll $a3, $v0, 5
.L800399EC:
    lui $v0, %hi(D_8004AAF4)
    lw $v0, %lo(D_8004AAF4)($v0)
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
    j .L80039A54
     nop
.L80039A24:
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
.L80039A54:
    lw $v0, 0x0($sp)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80039A24
     nop
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80039A74 rsin
.section .text.rsin, "ax", @progbits
.globl rsin
rsin:
    addiu $sp, $sp, -0x18
    bltz $a0, .L80039A90
     sw $ra, 0x10($sp)
    jal sin_1
     andi $a0, $a0, 0xFFF
    j .L80039AA0
     nop
.L80039A90:
    subu $a0, $zero, $a0
    jal sin_1
     andi $a0, $a0, 0xFFF
    subu $v0, $zero, $v0
.L80039AA0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80039AB0 sin_1
.section .text.sin_1, "ax", @progbits
.globl sin_1
sin_1:
    slti $v0, $a0, 0x801
    beq $v0, $zero, .L80039AF8
     slti $v0, $a0, 0x401
    beq $v0, $zero, .L80039AD8
     sll $v0, $a0, 1
    lui $at, %hi(D_8004AE54)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004AE54)($at)
    j .L80039B38
     nop
.L80039AD8:
    ori $v0, $zero, 0x800
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_8004AE54)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004AE54)($at)
    j .L80039B38
     nop
.L80039AF8:
    slti $v0, $a0, 0xC01
    bne $v0, $zero, .L80039B24
     sll $v0, $a0, 1
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_8004AE54)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004AE54)($at)
    j .L80039B38
     subu $v0, $zero, $v0
.L80039B24:
    lui $at, %hi(D_80049E54)
    addu $at, $at, $v0
    lh $v0, %lo(D_80049E54)($at)
    nop
    subu $v0, $zero, $v0
.L80039B38:
    jr $ra
     nop

# @library main 80039B40 rcos
.section .text.rcos, "ax", @progbits
.globl rcos
rcos:
    bgez $a0, .L80039B4C
     nop
    subu $a0, $zero, $a0
.L80039B4C:
    andi $a0, $a0, 0xFFF
    slti $v0, $a0, 0x801
    beq $v0, $zero, .L80039B98
     slti $v0, $a0, 0x401
    beq $v0, $zero, .L80039B80
     ori $v0, $zero, 0x400
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_8004AE54)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004AE54)($at)
    j .L80039BD8
     nop
.L80039B80:
    sll $v0, $a0, 1
    lui $at, %hi(D_8004A654)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004A654)($at)
    j .L80039BD8
     subu $v0, $zero, $v0
.L80039B98:
    slti $v0, $a0, 0xC01
    bne $v0, $zero, .L80039BBC
     ori $v0, $zero, 0xC00
    sll $v0, $a0, 1
    lui $at, %hi(D_80049654)
    addu $at, $at, $v0
    lh $v0, %lo(D_80049654)($at)
    j .L80039BD8
     nop
.L80039BBC:
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(D_8004AE54)
    addu $at, $at, $v0
    lh $v0, %lo(D_8004AE54)($at)
    nop
    subu $v0, $zero, $v0
.L80039BD8:
    jr $ra
     nop

# @library main 80039BE0 SetFogNearFar
.section .text.SetFogNearFar, "ax", @progbits
.globl SetFogNearFar
SetFogNearFar:
    addiu $sp, $sp, -0x18
    subu $a3, $a1, $a0
    slti $v0, $a3, 0x64
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L80039CD8
     sw $s0, 0x10($sp)
    subu $v0, $zero, $a0
    mult $v0, $a1
    mflo $v0
    nop
    nop
    div $zero, $v0, $a3
    bne $a3, $zero, .L80039C1C
     nop
    break 7
.L80039C1C:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L80039C34
     lui $at, 0x8000
    bne $v0, $at, .L80039C34
     nop
    break 6
.L80039C34:
    mflo $v0
    sll $v1, $a1, 12
    nop
    div $zero, $v1, $a3
    bne $a3, $zero, .L80039C50
     nop
    break 7
.L80039C50:
    addiu $at, $zero, -0x1
    bne $a3, $at, .L80039C68
     lui $at, 0x8000
    bne $v1, $at, .L80039C68
     nop
    break 6
.L80039C68:
    mflo $v1
    sll $v0, $v0, 8
    nop
    div $zero, $v0, $a2
    bne $a2, $zero, .L80039C84
     nop
    break 7
.L80039C84:
    addiu $at, $zero, -0x1
    bne $a2, $at, .L80039C9C
     lui $at, 0x8000
    bne $v0, $at, .L80039C9C
     nop
    break 6
.L80039C9C:
    mflo $a0
    nop
    slti $v0, $a0, -0x8000
    beq $v0, $zero, .L80039CB4
     sll $s0, $v1, 12
    addiu $a0, $zero, -0x8000
.L80039CB4:
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $a0
    beq $v0, $zero, .L80039CC8
     nop
    ori $a0, $zero, 0x7FFF
.L80039CC8:
    jal SetDQA
     nop
    jal SetDQB
     addu $a0, $s0, $zero
.L80039CD8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80039CEC func_80039CEC
.section .text.func_80039CEC, "ax", @progbits
.globl func_80039CEC
func_80039CEC:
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
.L80039D14:
    ori $v0, $zero, 0x4
    beq $a3, $v0, .L80039D88
     nop
    lw $a0, 0x20($a2)
    nop
    bltz $a0, .L80039D5C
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
    j .L80039E20
     sw $v1, 0x0($a0)
.L80039D5C:
    srav $v0, $a0, $a3
    lw $v1, 0x0($a2)
    addu $a0, $t0, $a1
    addu $v0, $v0, $v1
    sw $v0, 0x4($a2)
    lw $v0, 0x0($a2)
    lw $v1, 0x20($a2)
    srav $v0, $v0, $a3
    addu $v0, $v0, $v1
    j .L80039E20
     sw $v0, 0x0($a0)
.L80039D88:
    lw $a0, 0x30($sp)
    nop
    bltz $a0, .L80039DD0
     sra $v0, $a0, 4
    lw $v1, 0x10($sp)
    nop
    subu $a1, $v1, $v0
    sra $v0, $v1, 4
    subu $v1, $a0, $v0
    sw $a1, 0x10($sp)
    bltz $v1, .L80039E08
     sw $v1, 0x30($sp)
    sra $v0, $v1, 4
    subu $v0, $a1, $v0
    sw $v0, 0x14($sp)
    sra $v0, $a1, 4
    j .L80039E1C
     subu $v0, $v1, $v0
.L80039DD0:
    lw $v1, 0x10($sp)
    nop
    addu $a1, $v0, $v1
    sra $v0, $v1, 4
    addu $v1, $v0, $a0
    sw $a1, 0x10($sp)
    bltz $v1, .L80039E08
     sw $v1, 0x30($sp)
    sra $v0, $v1, 4
    subu $v0, $a1, $v0
    sw $v0, 0x14($sp)
    sra $v0, $a1, 4
    j .L80039E1C
     subu $v0, $v1, $v0
.L80039E08:
    sra $v0, $v1, 4
    addu $v0, $v0, $a1
    sw $v0, 0x14($sp)
    sra $v0, $a1, 4
    addu $v0, $v0, $v1
.L80039E1C:
    sw $v0, 0x34($sp)
.L80039E20:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x7
    bne $v0, $zero, .L80039D14
     addiu $a2, $a2, 0x4
    lw $v0, 0x1C($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @library main 80039E40 csqrt
.section .text.csqrt, "ax", @progbits
.globl csqrt
csqrt:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $ra, 0x18($sp)
    bne $s1, $zero, .L80039E60
     sw $s0, 0x10($sp)
    j .L80039EC4
     addu $v0, $zero, $zero
.L80039E60:
    jal Lzc
     addu $a0, $s1, $zero
    ori $v1, $zero, 0x8
    subu $v0, $v1, $v0
    bltz $v0, .L80039E84
     sra $s0, $v0, 1
    sll $v0, $s0, 1
    j .L80039E98
     srav $a0, $s1, $v0
.L80039E84:
    sra $v0, $v0, 1
    addiu $s0, $v0, 0x1
    sll $v0, $s0, 1
    subu $v0, $zero, $v0
    sllv $a0, $s1, $v0
.L80039E98:
    addiu $s0, $s0, -0x6
    bgez $s0, .L80039EB8
     nop
    jal func_80039CEC
     nop
    subu $v1, $zero, $s0
    j .L80039EC4
     srav $v0, $v0, $v1
.L80039EB8:
    jal func_80039CEC
     nop
    sllv $v0, $v0, $s0
.L80039EC4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80039EDC InitGeom
.section .text.InitGeom, "ax", @progbits
.globl InitGeom
InitGeom:
    lui $at, %hi(D_8004B658)
    sw $ra, %lo(D_8004B658)($at)
    jal _patch_gte
     nop
    lui $ra, %hi(D_8004B658)
    lw $ra, %lo(D_8004B658)($ra)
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

# @library main 80039F5C SquareRoot0
.section .text.SquareRoot0, "ax", @progbits
.globl SquareRoot0
SquareRoot0:
    mtc2 $a0, $30
    nop
    nop
    mfc2 $v0, $31
    addiu $at, $zero, 0x20
    beq $v0, $at, .L80039FD8
     nop
    andi $t0, $v0, 0x1
    addiu $t2, $zero, -0x2
    and $t2, $v0, $t2
    addiu $t1, $zero, 0x1F
    sub $t1, $t1, $t2
    sra $t1, $t1, 1
    addi $t3, $t2, -0x18
    bltz $t3, .L80039FA4
     nop
    sllv $t4, $a0, $t3
    b .L80039FB0
.L80039FA4:
     addiu $t3, $zero, 0x18
    sub $t3, $t3, $t2
    srav $t4, $a0, $t3
.L80039FB0:
    addi $t4, $t4, -0x40
    sll $t4, $t4, 1
    lui $t5, %hi(D_8004B668)
    addu $t5, $t5, $t4
    lh $t5, %lo(D_8004B668)($t5)
    nop
    sllv $t5, $t5, $t1
    srl $v0, $t5, 12
    jr $ra
     nop
.L80039FD8:
    jr $ra
     addiu $v0, $zero, 0x0

# @library main 80039FEC InvSquareRoot
.section .text.InvSquareRoot, "ax", @progbits
.globl InvSquareRoot
InvSquareRoot:
    mtc2 $a0, $30
    nop
    nop
    mfc2 $v0, $31
    addiu $at, $zero, 0x20
    beq $v0, $at, .L8003A070
     nop
    beq $v0, $zero, .L8003A070
     nop
    andi $t0, $v0, 0x1
    addiu $t2, $zero, -0x2
    and $t2, $v0, $t2
    addiu $t1, $zero, 0x1F
    sub $t1, $t1, $t2
    sra $t1, $t1, 1
    addi $t3, $t2, -0x18
    bltz $t3, .L8003A03C
     nop
    sllv $t4, $a0, $t3
    b .L8003A048
.L8003A03C:
     addiu $t3, $zero, 0x18
    sub $t3, $t3, $t2
    srav $t4, $a0, $t3
.L8003A048:
    addi $t4, $t4, -0x40
    sll $t4, $t4, 1
    lui $t5, %hi(D_8004B7FC)
    addu $t5, $t5, $t4
    lh $t5, %lo(D_8004B7FC)($t5)
    sw $t1, 0x0($a2)
    sw $t5, 0x0($a1)
    addiu $v0, $zero, 0x1
    jr $ra
     nop
.L8003A070:
    jr $ra
     addiu $v0, $zero, -0x1

# @library main 8003A078 VectorNormalS
.section .text.VectorNormalS, "ax", @progbits
.globl VectorNormalS
VectorNormalS:
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    b .L8003A0CC
     addu $a3, $ra, $zero
    lw $t0, 0x0($a0)
    lw $t1, 0x4($a0)
    lw $t2, 0x8($a0)
    addu $a3, $ra, $zero
    jal func_8003A0E8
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
.L8003A0CC:
    jal func_8003A0E8
     nop
    addu $ra, $a3, $zero
    sh $t0, 0x0($a1)
    sh $t1, 0x2($a1)
    jr $ra
     sh $t2, 0x4($a1)

# @library main 8003A0E8 func_8003A0E8
.section .text.func_8003A0E8, "ax", @progbits
.globl func_8003A0E8
func_8003A0E8:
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
    bltz $t3, .L8003A144
     sra $t6, $t6, 1
    b .L8003A150
     sllv $t4, $v0, $t3
.L8003A144:
    addiu $t3, $zero, 0x18
    sub $t3, $t3, $v1
    srav $t4, $v0, $t3
.L8003A150:
    addi $t4, $t4, -0x40
    sll $t4, $t4, 1
    lui $t5, %hi(D_8004B7FC)
    addu $t5, $t5, $t4
    lh $t5, %lo(D_8004B7FC)($t5)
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

# @library main 8003A1A4 func_8003A1A4
.section .text.func_8003A1A4, "ax", @progbits
.globl func_8003A1A4
func_8003A1A4:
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
    jal func_8003A0E8
     nop
    sh $t0, 0x0($a1)
    sh $t1, 0x2($a1)
    sh $t2, 0x4($a1)
    mfc2 $t0, $0
    mfc2 $t1, $1
    mfc2 $t2, $2
    jal func_8003A0E8
     nop
    sh $t0, 0x6($a1)
    sh $t1, 0x8($a1)
    sh $t2, 0xA($a1)
    addu $t0, $t7, $zero
    addu $t1, $t8, $zero
    jal func_8003A0E8
     addu $t2, $t9, $zero
    addu $ra, $a3, $zero
    sh $t0, 0xC($a1)
    sh $t1, 0xE($a1)
    jr $ra
     sh $t2, 0x10($a1)

# @library main 8003A28C gteMIMefunc
.section .text.gteMIMefunc, "ax", @progbits
.globl gteMIMefunc
gteMIMefunc:
    sll $a2, $a2, 3
    add $a2, $a2, $a1
    mtc2 $a3, $8
.L8003A298:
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
    bne $a1, $a2, .L8003A298
     nop
    jr $ra
     nop

# @library main 8003A30C LoadAverage12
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

# @library main 8003A35C LoadAverage0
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

# @library main 8003A3AC LoadAverageShort12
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

# @library main 8003A434 LoadAverageShort0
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

# @library main 8003A4BC LoadAverageByte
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

# @library main 8003A51C LoadAverageCol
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

# @library main 8003A59C SquareRoot12
.section .text.SquareRoot12, "ax", @progbits
.globl SquareRoot12
SquareRoot12:
    mtc2 $a0, $30
    nop
    nop
    mfc2 $v0, $31
    addiu $at, $zero, 0x20
    beq $v0, $at, .L8003A628
     nop
    andi $t0, $v0, 0x1
    addiu $t2, $zero, -0x2
    and $t2, $v0, $t2
    addiu $t1, $zero, 0x13
    sub $t1, $t1, $t2
    sra $t1, $t1, 1
    addi $t3, $t2, -0x18
    bltz $t3, .L8003A5E4
     nop
    sllv $t4, $a0, $t3
    b .L8003A5F0
.L8003A5E4:
     addiu $t3, $zero, 0x18
    sub $t3, $t3, $t2
    srav $t4, $a0, $t3
.L8003A5F0:
    addi $t4, $t4, -0x40
    sll $t4, $t4, 1
    lui $t5, %hi(D_8004B668)
    addu $t5, $t5, $t4
    lh $t5, %lo(D_8004B668)($t5)
    nop
    bltz $t1, .L8003A61C
     nop
    sllv $v0, $t5, $t1
    jr $ra
     nop
.L8003A61C:
    sub $t1, $zero, $t1
    jr $ra
     srlv $v0, $t5, $t1
.L8003A628:
    jr $ra
     addiu $v0, $zero, 0x0

# @library main 8003A63C CompMatrix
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

# @library main 8003A79C MulMatrix0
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

# @library main 8003A8A8 MulRotMatrix0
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

# @library main 8003A98C MulRotMatrix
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

# @library main 8003AA74 SetMulMatrix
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

# @library main 8003AB84 ApplyMatrixLV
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
    bgez $t0, .L8003ABDC
     sra $t3, $t0, 15
    subu $t0, $zero, $t0
    sra $t3, $t0, 15
    andi $t0, $t0, 0x7FFF
    subu $t3, $zero, $t3
    b .L8003ABE0
     subu $t0, $zero, $t0
    sra $t3, $t0, 15
.L8003ABDC:
    andi $t0, $t0, 0x7FFF
.L8003ABE0:
    bgez $t1, .L8003AC04
     sra $t4, $t1, 15
    subu $t1, $zero, $t1
    sra $t4, $t1, 15
    andi $t1, $t1, 0x7FFF
    subu $t4, $zero, $t4
    b .L8003AC08
     subu $t1, $zero, $t1
    sra $t4, $t1, 15
.L8003AC04:
    andi $t1, $t1, 0x7FFF
.L8003AC08:
    bgez $t2, .L8003AC2C
     sra $t5, $t2, 15
    subu $t2, $zero, $t2
    sra $t5, $t2, 15
    andi $t2, $t2, 0x7FFF
    subu $t5, $zero, $t5
    b .L8003AC30
     subu $t2, $zero, $t2
    sra $t5, $t2, 15
.L8003AC2C:
    andi $t2, $t2, 0x7FFF
.L8003AC30:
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
    bgez $t3, .L8003AC7C
     nop
    subu $t3, $zero, $t3
    sll $t3, $t3, 3
    b .L8003AC80
     subu $t3, $zero, $t3
.L8003AC7C:
    sll $t3, $t3, 3
.L8003AC80:
    bgez $t4, .L8003AC98
     nop
    subu $t4, $zero, $t4
    sll $t4, $t4, 3
    b .L8003AC9C
     subu $t4, $zero, $t4
.L8003AC98:
    sll $t4, $t4, 3
.L8003AC9C:
    bgez $t5, .L8003ACB4
     nop
    subu $t5, $zero, $t5
    sll $t5, $t5, 3
    b .L8003ACB8
     subu $t5, $zero, $t5
.L8003ACB4:
    sll $t5, $t5, 3
.L8003ACB8:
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

# @library main 8003ACE4 ApplyRotMatrix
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

# @library main 8003AD14 ScaleMatrixL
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

# @library main 8003AE38 PushMatrix
.section .text.PushMatrix, "ax", @progbits
.globl PushMatrix
PushMatrix:
    lui $t6, %hi(D_8004B994)
    lw $t6, %lo(D_8004B994)($t6)
    nop
    slti $at, $t6, 0x280
    bne $at, $zero, .L8003AE74
     lui $at, %hi(D_8004B988)
    sw $ra, %lo(D_8004B988)($at)
    lui $a0, %hi(D_8004BC18)
    jal printf
     addiu $a0, $a0, %lo(D_8004BC18)
    lui $ra, %hi(D_8004B988)
    lw $ra, %lo(D_8004B988)($ra)
    nop
    jr $ra
     nop
.L8003AE74:
    lui $t7, %hi(D_8004B998)
    addu $t7, $t7, $t6
    addiu $t7, $t7, %lo(D_8004B998)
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
    lui $at, %hi(D_8004B994)
    sw $t6, %lo(D_8004B994)($at)
    jr $ra
     nop

# @library main 8003AED8 PopMatrix
.section .text.PopMatrix, "ax", @progbits
.globl PopMatrix
PopMatrix:
    lui $t6, %hi(D_8004B994)
    lw $t6, %lo(D_8004B994)($t6)
    nop
    bgtz $t6, .L8003AF10
     lui $at, %hi(D_8004B988)
    sw $ra, %lo(D_8004B988)($at)
    lui $a0, %hi(D_8004BC49)
    jal printf
     addiu $a0, $a0, %lo(D_8004BC49)
    lui $ra, %hi(D_8004B988)
    lw $ra, %lo(D_8004B988)($ra)
    nop
    jr $ra
     nop
.L8003AF10:
    addi $t6, $t6, -0x20
    lui $at, %hi(D_8004B994)
    sw $t6, %lo(D_8004B994)($at)
    lui $t7, %hi(D_8004B998)
    addu $t7, $t7, $t6
    addiu $t7, $t7, %lo(D_8004B998)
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

# @library main 8003AF78 ReadRotMatrix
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

# @library main 8003AFC0 ReadLightMatrix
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

# @library main 8003B008 ReadColorMatrix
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

# @library main 8003B05C MulMatrix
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

# @library main 8003B16C MulMatrix2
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

# @library main 8003B27C ApplyMatrix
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

# @library main 8003B2CC ApplyMatrixSV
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

# @library main 8003B32C TransMatrix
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

# @library main 8003B35C ScaleMatrix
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

# @library main 8003B48C SetRotMatrix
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

# @library main 8003B4BC SetLightMatrix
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

# @library main 8003B4EC SetColorMatrix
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

# @library main 8003B51C SetTransMatrix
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

# @library main 8003B53C SetVertex0
.section .text.SetVertex0, "ax", @progbits
.globl SetVertex0
SetVertex0:
    lwc2 $0, 0x0($a0)
    lwc2 $1, 0x4($a0)
    jr $ra
     nop

# @library main 8003B54C SetVertex1
.section .text.SetVertex1, "ax", @progbits
.globl SetVertex1
SetVertex1:
    lwc2 $2, 0x0($a0)
    lwc2 $3, 0x4($a0)
    jr $ra
     nop

# @library main 8003B55C SetVertex2
.section .text.SetVertex2, "ax", @progbits
.globl SetVertex2
SetVertex2:
    lwc2 $4, 0x0($a0)
    lwc2 $5, 0x4($a0)
    jr $ra
     nop

# @library main 8003B56C SetVertexTri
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

# @library main 8003B58C SetRGBfifo
.section .text.SetRGBfifo, "ax", @progbits
.globl SetRGBfifo
SetRGBfifo:
    lwc2 $20, 0x0($a0)
    lwc2 $21, 0x0($a1)
    lwc2 $22, 0x0($a2)
    jr $ra
     nop

# @library main 8003B5A0 SetIR123
.section .text.SetIR123, "ax", @progbits
.globl SetIR123
SetIR123:
    mtc2 $a0, $9
    mtc2 $a1, $10
    mtc2 $a2, $11
    jr $ra
     nop

# @library main 8003B5B4 SetIR0
.section .text.SetIR0, "ax", @progbits
.globl SetIR0
SetIR0:
    mtc2 $a0, $8
    jr $ra
     nop

# @library main 8003B5C0 SetSZfifo3
.section .text.SetSZfifo3, "ax", @progbits
.globl SetSZfifo3
SetSZfifo3:
    mtc2 $a0, $17
    mtc2 $a1, $18
    mtc2 $a2, $19
    jr $ra
     nop

# @library main 8003B5D4 SetSZfifo4
.section .text.SetSZfifo4, "ax", @progbits
.globl SetSZfifo4
SetSZfifo4:
    mtc2 $a0, $16
    mtc2 $a1, $17
    mtc2 $a2, $18
    mtc2 $a3, $19
    jr $ra
     nop

# @library main 8003B5EC SetSXSYfifo
.section .text.SetSXSYfifo, "ax", @progbits
.globl SetSXSYfifo
SetSXSYfifo:
    mtc2 $a0, $12
    mtc2 $a1, $13
    mtc2 $a2, $14
    jr $ra
     nop

# @library main 8003B600 SetRii
.section .text.SetRii, "ax", @progbits
.globl SetRii
SetRii:
    .word 0x48C40000         # ctc2 $a0, $0
    .word 0x48C51000         # ctc2 $a1, $2
    .word 0x48C62000         # ctc2 $a2, $4
    jr $ra
     nop

# @library main 8003B614 SetMAC123
.section .text.SetMAC123, "ax", @progbits
.globl SetMAC123
SetMAC123:
    mtc2 $a0, $25
    mtc2 $a1, $26
    mtc2 $a2, $27
    jr $ra
     nop

# @library main 8003B628 SetData32
.section .text.SetData32, "ax", @progbits
.globl SetData32
SetData32:
    mtc2 $a0, $30
    jr $ra
     nop

# @library main 8003B634 SetDQA
.section .text.SetDQA, "ax", @progbits
.globl SetDQA
SetDQA:
    .word 0x48C4D800         # ctc2 $a0, $27
    jr $ra
     nop

# @library main 8003B640 SetDQB
.section .text.SetDQB, "ax", @progbits
.globl SetDQB
SetDQB:
    .word 0x48C4E000         # ctc2 $a0, $28
    jr $ra
     nop

# @library main 8003B64C ReadGeomOffset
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

# @library main 8003B66C ReadGeomScreen
.section .text.ReadGeomScreen, "ax", @progbits
.globl ReadGeomScreen
ReadGeomScreen:
    .word 0x4842D000         # cfc2 $v0, $26
    jr $ra
     nop

# @library main 8003B67C SetBackColor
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

# @library main 8003B69C SetFarColor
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

# @library main 8003B6BC SetGeomOffset
.section .text.SetGeomOffset, "ax", @progbits
.globl SetGeomOffset
SetGeomOffset:
    sll $a0, $a0, 16
    sll $a1, $a1, 16
    .word 0x48C4C000         # ctc2 $a0, $24
    .word 0x48C5C800         # ctc2 $a1, $25
    jr $ra
     nop

# @library main 8003B6DC SetGeomScreen
.section .text.SetGeomScreen, "ax", @progbits
.globl SetGeomScreen
SetGeomScreen:
    .word 0x48C4D000         # ctc2 $a0, $26
    jr $ra
     nop

# @library main 8003B6EC LocalLight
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

# @library main 8003B710 DpqColor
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

# @library main 8003B72C NormalColor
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

# @library main 8003B748 NormalColor3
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

# @library main 8003B784 NormalColorDpq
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

# @library main 8003B7A8 NormalColorDpq3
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

# @library main 8003B7F0 NormalColorCol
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

# @library main 8003B810 NormalColorCol3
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

# @library main 8003B854 ColorDpq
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

# @library main 8003B87C ColorCol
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

# @library main 8003B8A0 func_8003B8A0
.section .text.func_8003B8A0, "ax", @progbits
.globl func_8003B8A0
func_8003B8A0:
    .word 0x4B58002D         # cop2 0x158002D
    mfc2 $v0, $7
    jr $ra
     nop

# @library main 8003B8B0 func_8003B8B0
.section .text.func_8003B8B0, "ax", @progbits
.globl func_8003B8B0
func_8003B8B0:
    .word 0x4B68002E         # cop2 0x168002E
    mfc2 $v0, $7
    jr $ra
     nop

# @library main 8003B8CC LightColor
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

# @library main 8003B8F4 DpqColorLight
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

# @library main 8003B91C DpqColor3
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

# @library main 8003B958 Intpl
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

# @library main 8003B97C Square12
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

# @library main 8003B9A4 Square0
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

# @library main 8003B9CC AverageZ3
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

# @library main 8003B9EC AverageZ4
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

# @library main 8003BA10 OuterProduct12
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

# @library main 8003BA68 OuterProduct0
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

# @library main 8003BAC0 Lzc
.section .text.Lzc, "ax", @progbits
.globl Lzc
Lzc:
    mtc2 $a0, $30
    nop
    nop
    mfc2 $v0, $31
    jr $ra
     nop

# @library main 8003BADC RotTransSV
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

# @library main 8003BB0C SquareSS12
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

# @library main 8003BB44 SquareSS0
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

# @library main 8003BB7C SquareSL12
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

# @library main 8003BBAC SquareSL0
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

# @library main 8003BBDC RotTransPers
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

# @library main 8003BC0C RotTransPers3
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

# @library main 8003BC6C RotTrans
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

# @library main 8003BC9C RotTransPers4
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

# @library main 8003BD1C RotAverage3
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

# @library main 8003BD7C RotAverage4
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

# @library main 8003BDFC RotAverageNclip3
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
    bgtz $v0, .L8003BE54
     nop
    b .L8003BE7C
     nop
.L8003BE54:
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
.L8003BE7C:
    jr $ra
     nop

# @library main 8003BE8C RotAverageNclip4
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
    bgtz $v0, .L8003BEE4
     nop
    b .L8003BF34
     nop
.L8003BEE4:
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
.L8003BF34:
    jr $ra
     nop

# @library main 8003BF3C TransposeMatrix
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

# @library main 8003BF8C RotMatrix
.section .text.RotMatrix, "ax", @progbits
.globl RotMatrix
RotMatrix:
    lh $t7, 0x0($a0)
    addu $v0, $a1, $zero
    bgez $t7, .L8003BFD0
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003BFA8
     andi $t7, $t7, 0xFFF
.L8003BFA8:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t3, $zero, $t8
    j .L8003BFF0
     sra $t0, $t9, 16
.L8003BFD0:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t3, $t8, 16
    sra $t0, $t9, 16
.L8003BFF0:
    lh $t7, 0x2($a0)
    nop
    bgez $t7, .L8003C034
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C00C
     andi $t7, $t7, 0xFFF
.L8003C00C:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t4, $t9, 16
    sra $t4, $t4, 16
    subu $t6, $zero, $t4
    j .L8003C058
     sra $t1, $t9, 16
.L8003C034:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t4, $zero, $t6
    sra $t1, $t9, 16
.L8003C058:
    multu $t1, $t3
    lh $t7, 0x4($a0)
    sh $t6, 0x4($a1)
    mflo $t8
    subu $t9, $zero, $t8
    sra $t6, $t9, 12
    multu $t1, $t0
    sh $t6, 0xA($a1)
    bgez $t7, .L8003C0C0
     andi $t9, $t7, 0xFFF
    mflo $t8
    sra $t6, $t8, 12
    sh $t6, 0x10($a1)
    subu $t7, $zero, $t7
    bgez $t7, .L8003C098
     andi $t7, $t7, 0xFFF
.L8003C098:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t5, $zero, $t8
    j .L8003C0EC
     sra $t2, $t9, 16
.L8003C0C0:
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
.L8003C0EC:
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

# @library main 8003C21C RotMatrixYXZ
.section .text.RotMatrixYXZ, "ax", @progbits
.globl RotMatrixYXZ
RotMatrixYXZ:
    lh $t7, 0x0($a0)
    addu $v0, $a1, $zero
    bgez $t7, .L8003C260
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C238
     andi $t7, $t7, 0xFFF
.L8003C238:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t3, $zero, $t6
    j .L8003C284
     sra $t0, $t9, 16
.L8003C260:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t3, $t8, 16
    subu $t6, $zero, $t3
    sra $t0, $t9, 16
.L8003C284:
    lh $t7, 0x2($a0)
    nop
    bgez $t7, .L8003C2C8
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C2A0
     andi $t7, $t7, 0xFFF
.L8003C2A0:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t4, $zero, $t8
    j .L8003C2E8
     sra $t1, $t9, 16
.L8003C2C8:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t4, $t8, 16
    sra $t1, $t9, 16
.L8003C2E8:
    multu $t4, $t0
    lh $t7, 0x4($a0)
    sh $t6, 0xA($a1)
    mflo $t8
    sra $t6, $t8, 12
    nop
    multu $t1, $t0
    sh $t6, 0x4($a1)
    bgez $t7, .L8003C350
     andi $t9, $t7, 0xFFF
    mflo $t8
    sra $t6, $t8, 12
    sh $t6, 0x10($a1)
    subu $t7, $zero, $t7
    bgez $t7, .L8003C328
     andi $t7, $t7, 0xFFF
.L8003C328:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t5, $zero, $t8
    j .L8003C37C
     sra $t2, $t9, 16
.L8003C350:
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
.L8003C37C:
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

# @library main 8003C4AC RotMatrixZYX
.section .text.RotMatrixZYX, "ax", @progbits
.globl RotMatrixZYX
RotMatrixZYX:
    lh $t7, 0x0($a0)
    addu $v0, $a1, $zero
    bgez $t7, .L8003C4F0
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C4C8
     andi $t7, $t7, 0xFFF
.L8003C4C8:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t3, $zero, $t6
    j .L8003C510
     sra $t0, $t9, 16
.L8003C4F0:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t3, $t8, 16
    sra $t0, $t9, 16
.L8003C510:
    lh $t7, 0x2($a0)
    nop
    bgez $t7, .L8003C554
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C52C
     andi $t7, $t7, 0xFFF
.L8003C52C:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t4, $zero, $t6
    j .L8003C578
     sra $t1, $t9, 16
.L8003C554:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t4, $t6, 16
    subu $t6, $zero, $t4
    sra $t1, $t9, 16
.L8003C578:
    multu $t3, $t1
    lh $t7, 0x4($a0)
    sh $t6, 0xC($a1)
    mflo $t8
    sra $t6, $t8, 12
    nop
    multu $t0, $t1
    sh $t6, 0xE($a1)
    bgez $t7, .L8003C5E0
     andi $t9, $t7, 0xFFF
    mflo $t8
    sra $t6, $t8, 12
    sh $t6, 0x10($a1)
    subu $t7, $zero, $t7
    bgez $t7, .L8003C5B8
     andi $t7, $t7, 0xFFF
.L8003C5B8:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t8, $t8, 16
    subu $t5, $zero, $t8
    j .L8003C60C
     sra $t2, $t9, 16
.L8003C5E0:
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
.L8003C60C:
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

# @library main 8003C73C RotMatrixX
.section .text.RotMatrixX, "ax", @progbits
.globl RotMatrixX
RotMatrixX:
    addu $t7, $a0, $zero
    addu $v0, $a1, $zero
    bgez $t7, .L8003C780
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C758
     andi $t7, $t7, 0xFFF
.L8003C758:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t1, $zero, $t6
    j .L8003C7A0
     sra $t0, $t9, 16
.L8003C780:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t1, $t8, 16
    sra $t0, $t9, 16
.L8003C7A0:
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

# @library main 8003C8DC RotMatrixY
.section .text.RotMatrixY, "ax", @progbits
.globl RotMatrixY
RotMatrixY:
    addu $t7, $a0, $zero
    addu $v0, $a1, $zero
    bgez $t7, .L8003C91C
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003C8F8
     andi $t7, $t7, 0xFFF
.L8003C8F8:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t1, $t6, 16
    j .L8003C940
     sra $t0, $t9, 16
.L8003C91C:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t7, $t8, 16
    subu $t1, $zero, $t7
    sra $t0, $t9, 16
.L8003C940:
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

# @library main 8003CA7C RotMatrixZ
.section .text.RotMatrixZ, "ax", @progbits
.globl RotMatrixZ
RotMatrixZ:
    addu $t7, $a0, $zero
    addu $v0, $a1, $zero
    bgez $t7, .L8003CAC0
     andi $t9, $t7, 0xFFF
    subu $t7, $zero, $t7
    bgez $t7, .L8003CA98
     andi $t7, $t7, 0xFFF
.L8003CA98:
    sll $t8, $t7, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t6, $t9, 16
    sra $t6, $t6, 16
    subu $t1, $zero, $t6
    j .L8003CAE0
     sra $t0, $t9, 16
.L8003CAC0:
    sll $t8, $t9, 2
    lui $t9, %hi(sin_cos_rows)
    addu $t9, $t9, $t8
    lw $t9, %lo(sin_cos_rows)($t9)
    nop
    sll $t8, $t9, 16
    sra $t1, $t8, 16
    sra $t0, $t9, 16
.L8003CAE0:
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

# @library main 8003CC1C ratan2
.section .text.ratan2, "ax", @progbits
.globl ratan2
ratan2:
    addu $a2, $zero, $zero
    bgez $a1, .L8003CC30
     addu $a3, $zero, $zero
    ori $a2, $zero, 0x1
    subu $a1, $zero, $a1
.L8003CC30:
    bgez $a0, .L8003CC40
     nop
    ori $a3, $zero, 0x1
    subu $a0, $zero, $a0
.L8003CC40:
    bne $a1, $zero, .L8003CC58
     slt $v0, $a0, $a1
    bne $a0, $zero, .L8003CC58
     nop
    j .L8003CD94
     addu $v0, $zero, $zero
.L8003CC58:
    beq $v0, $zero, .L8003CCEC
     lui $v0, 0x7FE0
    and $v0, $a0, $v0
    beq $v0, $zero, .L8003CCA0
     sra $v0, $a1, 10
    div $zero, $a0, $v0
    bne $v0, $zero, .L8003CC7C
     nop
    break 7
.L8003CC7C:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L8003CC94
     lui $at, 0x8000
    bne $a0, $at, .L8003CC94
     nop
    break 6
.L8003CC94:
    mflo $a0
    j .L8003CCD8
     sll $v0, $a0, 1
.L8003CCA0:
    sll $v0, $a0, 10
    div $zero, $v0, $a1
    bne $a1, $zero, .L8003CCB4
     nop
    break 7
.L8003CCB4:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L8003CCCC
     lui $at, 0x8000
    bne $v0, $at, .L8003CCCC
     nop
    break 6
.L8003CCCC:
    mflo $a0
    nop
    sll $v0, $a0, 1
.L8003CCD8:
    lui $at, %hi(arctangents)
    addu $at, $at, $v0
    lh $v1, %lo(arctangents)($at)
    j .L8003CD78
     nop
.L8003CCEC:
    and $v0, $a1, $v0
    beq $v0, $zero, .L8003CD2C
     sra $v0, $a0, 10
    div $zero, $a1, $v0
    bne $v0, $zero, .L8003CD08
     nop
    break 7
.L8003CD08:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L8003CD20
     lui $at, 0x8000
    bne $a1, $at, .L8003CD20
     nop
    break 6
.L8003CD20:
    mflo $a0
    j .L8003CD64
     sll $v0, $a0, 1
.L8003CD2C:
    sll $v0, $a1, 10
    div $zero, $v0, $a0
    bne $a0, $zero, .L8003CD40
     nop
    break 7
.L8003CD40:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L8003CD58
     lui $at, 0x8000
    bne $v0, $at, .L8003CD58
     nop
    break 6
.L8003CD58:
    mflo $a0
    nop
    sll $v0, $a0, 1
.L8003CD64:
    lui $at, %hi(arctangents)
    addu $at, $at, $v0
    lh $v1, %lo(arctangents)($at)
    ori $v0, $zero, 0x400
    subu $v1, $v0, $v1
.L8003CD78:
    beq $a2, $zero, .L8003CD84
     ori $v0, $zero, 0x800
    subu $v1, $v0, $v1
.L8003CD84:
    beq $a3, $zero, .L8003CD94
     addu $v0, $v1, $zero
    subu $v1, $zero, $v1
    addu $v0, $v1, $zero
.L8003CD94:
    jr $ra
     nop

# @library main 8003CD9C _patch_gte
.section .text._patch_gte, "ax", @progbits
.globl _patch_gte
_patch_gte:
    lui $at, %hi(D_80062ED0)
    sw $ra, %lo(D_80062ED0)($at)
    jal EnterCriticalSection
     nop
    addiu $t2, $zero, 0xB0
    jalr $t2
     addiu $t1, $zero, 0x56
    lui $t2, %hi(D_8003CE04)
    lui $t1, %hi(PadInit)
    lw $v0, 0x18($v0)
    addiu $t2, $t2, %lo(D_8003CE04)
    addiu $t1, $t1, %lo(PadInit)
.L8003CDCC:
    lw $v1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addiu $v0, $v0, 0x4
    bne $t2, $t1, .L8003CDCC
     sw $v1, -0x4($v0)
    jal FlushCache
     nop
    jal ExitCriticalSection
     nop
    lui $ra, %hi(D_80062ED0)
    lw $ra, %lo(D_80062ED0)($ra)
    nop
    jr $ra
     nop

# @library main 8003CE0C func_8003CE0C
.section .text.func_8003CE0C, "ax", @progbits
.globl func_8003CE0C
func_8003CE0C:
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
    lui $at, %hi(D_800833F4)
    sw $a0, %lo(D_800833F4)($at)
    lui $at, %hi(D_8006E11C)
    sw $v0, %lo(D_8006E11C)($at)
    jal ResetCallback
     nop
    lui $a0, 0x2000
    lui $a1, %hi(D_8006E11C)
    addiu $a1, $a1, %lo(D_8006E11C)
    jal PAD_init
     ori $a0, $a0, 0x1
    jal ChangeClearPAD
     addu $a0, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CE8C PadRead
.section .text.PadRead, "ax", @progbits
.globl PadRead
PadRead:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PAD_dr
     nop
    lui $v0, %hi(D_8006E11C)
    lw $v0, %lo(D_8006E11C)($v0)
    nop
    nor $v0, $zero, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003CEBC PadStop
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

# @library main 8003CEDC VSync
.section .text.VSync, "ax", @progbits
.globl VSync
VSync:
    lui $v0, %hi(D_8005049C)
    lw $v0, %lo(D_8005049C)($v0)
    lui $v1, %hi(D_800504A0)
    lw $v1, %lo(D_800504A0)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $s0, 0x0($v0)
    lw $v0, 0x0($v1)
    lui $v1, %hi(D_800504A4)
    lw $v1, %lo(D_800504A4)($v1)
    nop
    subu $v0, $v0, $v1
    bgez $a0, .L8003CF2C
     andi $s1, $v0, 0xFFFF
    lui $v0, %hi(D_80051568)
    lw $v0, %lo(D_80051568)($v0)
    j .L8003D00C
     nop
.L8003CF2C:
    ori $v0, $zero, 0x1
    beq $a0, $v0, .L8003D00C
     addu $v0, $s1, $zero
    blez $a0, .L8003CF58
     nop
    lui $v0, %hi(D_800504A8)
    lw $v0, %lo(D_800504A8)($v0)
    nop
    addiu $v0, $v0, -0x1
    j .L8003CF60
     addu $v0, $v0, $a0
.L8003CF58:
    lui $v0, %hi(D_800504A8)
    lw $v0, %lo(D_800504A8)($v0)
.L8003CF60:
    blez $a0, .L8003CF6C
     addu $a1, $zero, $zero
    addiu $a1, $a0, -0x1
.L8003CF6C:
    jal v_wait
     addu $a0, $v0, $zero
    lui $v0, %hi(D_8005049C)
    lw $v0, %lo(D_8005049C)($v0)
    nop
    lw $s0, 0x0($v0)
    lui $a0, %hi(D_80051568)
    lw $a0, %lo(D_80051568)($a0)
    ori $a1, $zero, 0x1
    jal v_wait
     addiu $a0, $a0, 0x1
    lui $v0, 0x8
    and $v0, $s0, $v0
    beq $v0, $zero, .L8003CFE4
     nop
    lui $v1, %hi(D_8005049C)
    lw $v1, %lo(D_8005049C)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    xor $v0, $s0, $v0
    bltz $v0, .L8003CFE4
     nop
    lui $a0, 0x8000
.L8003CFCC:
    lw $v0, 0x0($v1)
    nop
    xor $v0, $s0, $v0
    and $v0, $v0, $a0
    beq $v0, $zero, .L8003CFCC
     nop
.L8003CFE4:
    lui $v0, %hi(D_80051568)
    lw $v0, %lo(D_80051568)($v0)
    lui $v1, %hi(D_800504A0)
    lw $v1, %lo(D_800504A0)($v1)
    lui $at, %hi(D_800504A8)
    sw $v0, %lo(D_800504A8)($at)
    lw $v1, 0x0($v1)
    addu $v0, $s1, $zero
    lui $at, %hi(D_800504A4)
    sw $v1, %lo(D_800504A4)($at)
.L8003D00C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003D024 v_wait
.section .text.v_wait, "ax", @progbits
.globl v_wait
v_wait:
    addiu $sp, $sp, -0x20
    sll $a1, $a1, 15
    sw $a1, 0x10($sp)
    lui $v0, %hi(D_80051568)
    lw $v0, %lo(D_80051568)($v0)
    nop
    slt $v0, $v0, $a0
    beq $v0, $zero, .L8003D0B0
     sw $ra, 0x18($sp)
    addiu $v1, $zero, -0x1
.L8003D04C:
    lw $v0, 0x10($sp)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
    nop
    bne $v0, $v1, .L8003D098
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
    j .L8003D0B0
     nop
.L8003D098:
    lui $v0, %hi(D_80051568)
    lw $v0, %lo(D_80051568)($v0)
    nop
    slt $v0, $v0, $a0
    bne $v0, $zero, .L8003D04C
     nop
.L8003D0B0:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003D0C0 ResetCallback
.section .text.ResetCallback, "ax", @progbits
.globl ResetCallback
ResetCallback:
    lui $v0, %hi(D_80051534)
    lw $v0, %lo(D_80051534)($v0)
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

# @library main 8003D0F0 InterruptCallback
.section .text.InterruptCallback, "ax", @progbits
.globl InterruptCallback
InterruptCallback:
    lui $v0, %hi(D_80051534)
    lw $v0, %lo(D_80051534)($v0)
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

# @library main 8003D120 DMACallback
.section .text.DMACallback, "ax", @progbits
.globl DMACallback
DMACallback:
    lui $v0, %hi(D_80051534)
    lw $v0, %lo(D_80051534)($v0)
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

# @library main 8003D150 VSyncCallback
.section .text.VSyncCallback, "ax", @progbits
.globl VSyncCallback
VSyncCallback:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_80051534)
    lw $v0, %lo(D_80051534)($v0)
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

# @library main 8003D184 VSyncCallbacks
.section .text.VSyncCallbacks, "ax", @progbits
.globl VSyncCallbacks
VSyncCallbacks:
    lui $v0, %hi(D_80051534)
    lw $v0, %lo(D_80051534)($v0)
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

# @library main 8003D1B4 StopCallback
.section .text.StopCallback, "ax", @progbits
.globl StopCallback
StopCallback:
    lui $v0, %hi(D_80051534)
    lw $v0, %lo(D_80051534)($v0)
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

# @library main 8003D1E4 RestartCallback
.section .text.RestartCallback, "ax", @progbits
.globl RestartCallback
RestartCallback:
    lui $v0, %hi(D_80051534)
    lw $v0, %lo(D_80051534)($v0)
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

# @library main 8003D214 CheckCallback
.section .text.CheckCallback, "ax", @progbits
.globl CheckCallback
CheckCallback:
    lui $v0, %hi(D_800504AE)
    lhu $v0, %lo(D_800504AE)($v0)
    jr $ra
     nop

# @library main 8003D224 GetIntrMask
.section .text.GetIntrMask, "ax", @progbits
.globl GetIntrMask
GetIntrMask:
    lui $v0, %hi(D_8005153C)
    lw $v0, %lo(D_8005153C)($v0)
    nop
    lhu $v0, 0x0($v0)
    jr $ra
     nop

# @library main 8003D23C SetIntrMask
.section .text.SetIntrMask, "ax", @progbits
.globl SetIntrMask
SetIntrMask:
    lui $v1, %hi(D_8005153C)
    lw $v1, %lo(D_8005153C)($v1)
    nop
    lhu $v0, 0x0($v1)
    sh $a0, 0x0($v1)
    jr $ra
     nop

# @library main 8003D258 startIntr
.section .text.startIntr, "ax", @progbits
.globl startIntr
startIntr:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800504AC)
    addiu $s0, $s0, %lo(D_800504AC)
    sw $ra, 0x14($sp)
    lhu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L8003D320
     addu $v0, $zero, $zero
    lui $v1, %hi(D_80051538)
    lw $v1, %lo(D_80051538)($v1)
    lui $v0, %hi(D_8005153C)
    lw $v0, %lo(D_8005153C)($v0)
    lui $a1, 0x3333
    sh $zero, 0x0($v0)
    lhu $v0, 0x0($v0)
    ori $a1, $a1, 0x3333
    sh $v0, 0x0($v1)
    lui $v0, %hi(D_80051540)
    lw $v0, %lo(D_80051540)($v0)
    addu $a0, $s0, $zero
    sw $a1, 0x0($v0)
    jal func_8003D7A4
     ori $a1, $zero, 0x41A
    jal setjmp
     addiu $a0, $s0, 0x38
    beq $v0, $zero, .L8003D2D0
     nop
    jal trapIntr
     nop
.L8003D2D0:
    lui $s0, %hi(D_800504E8)
    addiu $s0, $s0, %lo(D_800504E8)
    addiu $a0, $s0, -0x4
    addiu $v0, $s0, 0xFDC
    jal HookEntryInt
     sw $v0, 0x0($s0)
    ori $v0, $zero, 0x1
    jal startIntrVSync
     sh $v0, -0x3C($s0)
    lui $v1, %hi(D_80051534)
    lw $v1, %lo(D_80051534)($v1)
    jal startIntrDMA
     sw $v0, 0x14($v1)
    lui $a0, %hi(D_80051534)
    lw $a0, %lo(D_80051534)($a0)
    jal _96_remove
     sw $v0, 0x4($a0)
    jal ExitCriticalSection
     addiu $s0, $s0, -0x3C
    addu $v0, $s0, $zero
.L8003D320:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D334 trapIntr
.section .text.trapIntr, "ax", @progbits
.globl trapIntr
trapIntr:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_800504AC)
    addiu $s1, $s1, %lo(D_800504AC)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    lhu $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L8003D390
     nop
    lui $v0, %hi(D_80051538)
    lw $v0, %lo(D_80051538)($v0)
    nop
    lhu $a1, 0x0($v0)
    lui $a0, %hi(D_800105EC)
    addiu $a0, $a0, %lo(D_800105EC)
    jal printf
     nop
    jal ReturnFromException
     nop
.L8003D390:
    lui $a0, %hi(D_80051538)
    lw $a0, %lo(D_80051538)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800504AE)
    sh $v0, %lo(D_800504AE)($at)
    lui $v0, %hi(D_800504DC)
    lhu $v0, %lo(D_800504DC)($v0)
    lui $v1, %hi(D_8005153C)
    lw $v1, %lo(D_8005153C)($v1)
    lhu $a0, 0x0($a0)
    lhu $v1, 0x0($v1)
    and $v0, $v0, $a0
    and $s0, $v1, $v0
    beq $s0, $zero, .L8003D460
     nop
    ori $s3, $zero, 0x1
    addiu $s4, $s1, 0x4
.L8003D3D4:
    beq $s0, $zero, .L8003D430
     addu $s1, $zero, $zero
    addu $s2, $s4, $zero
.L8003D3E0:
    slti $v0, $s1, 0xB
    beq $v0, $zero, .L8003D430
     andi $v0, $s0, 0x1
    beq $v0, $zero, .L8003D41C
     sllv $v0, $s3, $s1
    lui $v1, %hi(D_80051538)
    lw $v1, %lo(D_80051538)($v1)
    nor $v0, $zero, $v0
    sh $v0, 0x0($v1)
    lw $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L8003D41C
     nop
    jalr $v0
     nop
.L8003D41C:
    addiu $s2, $s2, 0x4
    srl $s0, $s0, 1
    andi $v0, $s0, 0xFFFF
    bne $v0, $zero, .L8003D3E0
     addiu $s1, $s1, 0x1
.L8003D430:
    lui $a0, %hi(D_80051538)
    lw $a0, %lo(D_80051538)($a0)
    lui $v0, %hi(D_800504DC)
    lhu $v0, %lo(D_800504DC)($v0)
    lui $v1, %hi(D_8005153C)
    lw $v1, %lo(D_8005153C)($v1)
    lhu $a0, 0x0($a0)
    lhu $v1, 0x0($v1)
    and $v0, $v0, $a0
    and $s0, $v1, $v0
    bne $s0, $zero, .L8003D3D4
     nop
.L8003D460:
    lui $a1, %hi(D_80051538)
    lw $a1, %lo(D_80051538)($a1)
    lui $a2, %hi(D_8005153C)
    lw $a2, %lo(D_8005153C)($a2)
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($a2)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L8003D4E0
     nop
    lui $v0, %hi(D_80051544)
    lw $v0, %lo(D_80051544)($v0)
    nop
    addiu $v1, $v0, 0x1
    slti $v0, $v0, 0x801
    lui $at, %hi(D_80051544)
    sw $v1, %lo(D_80051544)($at)
    bne $v0, $zero, .L8003D4E8
     nop
    lui $a0, %hi(D_80010608)
    addiu $a0, $a0, %lo(D_80010608)
    lhu $a1, 0x0($a1)
    lhu $a2, 0x0($a2)
    jal printf
     nop
    lui $v0, %hi(D_80051538)
    lw $v0, %lo(D_80051538)($v0)
    lui $at, %hi(D_80051544)
    sw $zero, %lo(D_80051544)($at)
    sh $zero, 0x0($v0)
    j .L8003D4E8
     nop
.L8003D4E0:
    lui $at, %hi(D_80051544)
    sw $zero, %lo(D_80051544)($at)
.L8003D4E8:
    lui $at, %hi(D_800504AE)
    sh $zero, %lo(D_800504AE)($at)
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

# @library main 8003D51C setIntr
.section .text.setIntr, "ax", @progbits
.globl setIntr
setIntr:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    lui $a1, %hi(D_800504B0)
    addiu $a1, $a1, %lo(D_800504B0)
    sll $v0, $s1, 2
    addu $a0, $v0, $a1
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s0, 0x10($sp)
    lw $s4, 0x0($a0)
    nop
    beq $s2, $s4, .L8003D64C
     addu $v0, $s4, $zero
    lhu $v0, -0x4($a1)
    nop
    beq $v0, $zero, .L8003D64C
     addu $v0, $s4, $zero
    lui $v0, %hi(D_8005153C)
    lw $v0, %lo(D_8005153C)($v0)
    nop
    lhu $v1, 0x0($v0)
    sh $zero, 0x0($v0)
    beq $s2, $zero, .L8003D5AC
     andi $s3, $v1, 0xFFFF
    ori $v1, $zero, 0x1
    sllv $v1, $v1, $s1
    sw $s2, 0x0($a0)
    lhu $v0, 0x2C($a1)
    or $s3, $s3, $v1
    or $v0, $v0, $v1
    j .L8003D5D4
     sh $v0, 0x2C($a1)
.L8003D5AC:
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $s1
    nor $v0, $zero, $v0
    sw $zero, 0x0($a0)
    lui $v1, %hi(D_800504DC)
    lhu $v1, %lo(D_800504DC)($v1)
    and $s3, $s3, $v0
    and $v1, $v1, $v0
    lui $at, %hi(D_800504DC)
    sh $v1, %lo(D_800504DC)($at)
.L8003D5D4:
    bne $s1, $zero, .L8003D5F8
     ori $v0, $zero, 0x4
    sltiu $s0, $s2, 0x1
    jal ChangeClearPAD
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x3
    jal ChangeClearRCnt
     addu $a1, $s0, $zero
    ori $v0, $zero, 0x4
.L8003D5F8:
    bne $s1, $v0, .L8003D610
     ori $v0, $zero, 0x5
    addu $a0, $zero, $zero
    jal ChangeClearRCnt
     sltiu $a1, $s2, 0x1
    ori $v0, $zero, 0x5
.L8003D610:
    bne $s1, $v0, .L8003D628
     ori $v0, $zero, 0x6
    ori $a0, $zero, 0x1
    jal ChangeClearRCnt
     sltiu $a1, $s2, 0x1
    ori $v0, $zero, 0x6
.L8003D628:
    bne $s1, $v0, .L8003D638
     ori $a0, $zero, 0x2
    jal ChangeClearRCnt
     sltiu $a1, $s2, 0x1
.L8003D638:
    lui $v0, %hi(D_8005153C)
    lw $v0, %lo(D_8005153C)($v0)
    nop
    sh $s3, 0x0($v0)
    addu $v0, $s4, $zero
.L8003D64C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 8003D670 stopIntr
.section .text.stopIntr, "ax", @progbits
.globl stopIntr
stopIntr:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800504AC)
    addiu $s0, $s0, %lo(D_800504AC)
    sw $ra, 0x14($sp)
    lhu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L8003D708
     addu $v0, $zero, $zero
    jal EnterCriticalSection
     nop
    lui $v0, %hi(D_8005153C)
    lw $v0, %lo(D_8005153C)($v0)
    lui $a0, %hi(D_80051540)
    lw $a0, %lo(D_80051540)($a0)
    lhu $v1, 0x0($v0)
    lui $at, %hi(D_800504DE)
    sh $v1, %lo(D_800504DE)($at)
    lw $v1, 0x0($a0)
    lui $a0, %hi(D_80051538)
    lw $a0, %lo(D_80051538)($a0)
    lui $at, %hi(D_800504E0)
    sw $v1, %lo(D_800504E0)($at)
    sh $zero, 0x0($v0)
    lhu $v0, 0x0($v0)
    nop
    sh $v0, 0x0($a0)
    lui $a0, %hi(D_80051540)
    lw $a0, %lo(D_80051540)($a0)
    lui $v1, 0x7777
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0x7777
    and $v0, $v0, $v1
    sw $v0, 0x0($a0)
    jal ResetEntryInt
     nop
    addu $v0, $s0, $zero
    sh $zero, 0x0($v0)
.L8003D708:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D71C restartIntr
.section .text.restartIntr, "ax", @progbits
.globl restartIntr
restartIntr:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800504AC)
    addiu $s0, $s0, %lo(D_800504AC)
    sw $ra, 0x14($sp)
    lhu $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L8003D78C
     nop
    jal HookEntryInt
     addiu $a0, $s0, 0x38
    lui $a0, %hi(D_8005153C)
    lw $a0, %lo(D_8005153C)($a0)
    lui $v1, %hi(D_800504DE)
    lhu $v1, %lo(D_800504DE)($v1)
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s0)
    sh $v1, 0x0($a0)
    lui $v1, %hi(D_80051540)
    lw $v1, %lo(D_80051540)($v1)
    lui $v0, %hi(D_800504E0)
    lw $v0, %lo(D_800504E0)($v0)
    nop
    sw $v0, 0x0($v1)
    jal ExitCriticalSection
     nop
    j .L8003D790
     addu $v0, $s0, $zero
.L8003D78C:
    addu $v0, $zero, $zero
.L8003D790:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003D7A4 func_8003D7A4
.section .text.func_8003D7A4, "ax", @progbits
.globl func_8003D7A4
func_8003D7A4:
    addiu $sp, $sp, -0x8
    beq $a1, $zero, .L8003D7C4
     addiu $v0, $a1, -0x1
    addiu $v1, $zero, -0x1
.L8003D7B4:
    sw $zero, 0x0($a0)
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L8003D7B4
     addiu $a0, $a0, 0x4
.L8003D7C4:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003D7D0 startIntrVSync
.section .text.startIntrVSync, "ax", @progbits
.globl startIntrVSync
startIntrVSync:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(D_80051548)
    addiu $a0, $a0, %lo(D_80051548)
    lui $v1, %hi(D_8005156C)
    lw $v1, %lo(D_8005156C)($v1)
    ori $v0, $zero, 0x107
    sw $ra, 0x10($sp)
    sw $v0, 0x0($v1)
    lui $at, %hi(D_80051568)
    sw $zero, %lo(D_80051568)($at)
    jal func_8003D8CC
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

# @library main 8003D828 trapIntrVSync
.section .text.trapIntrVSync, "ax", @progbits
.globl trapIntrVSync
trapIntrVSync:
    lui $v0, %hi(D_80051568)
    lw $v0, %lo(D_80051568)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_80051548)
    addiu $s0, $s0, %lo(D_80051548)
    sw $ra, 0x18($sp)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80051568)
    sw $v0, %lo(D_80051568)($at)
    lui $v0, %hi(D_80051568)
    lw $v0, %lo(D_80051568)($v0)
.L8003D860:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L8003D878
     addiu $s0, $s0, 0x4
    jalr $v0
     nop
.L8003D878:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x8
    bne $v0, $zero, .L8003D860
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003D8A0 setIntrVSync
.section .text.setIntrVSync, "ax", @progbits
.globl setIntrVSync
setIntrVSync:
    lui $v0, %hi(D_80051548)
    addiu $v0, $v0, %lo(D_80051548)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x0($a0)
    nop
    beq $a1, $v0, .L8003D8C4
     nop
    sw $a1, 0x0($a0)
.L8003D8C4:
    jr $ra
     nop

# @library main 8003D8CC func_8003D8CC
.section .text.func_8003D8CC, "ax", @progbits
.globl func_8003D8CC
func_8003D8CC:
    addiu $sp, $sp, -0x8
    beq $a1, $zero, .L8003D8EC
     addiu $v0, $a1, -0x1
    addiu $v1, $zero, -0x1
.L8003D8DC:
    sw $zero, 0x0($a0)
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L8003D8DC
     addiu $a0, $a0, 0x4
.L8003D8EC:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003D8F8 startIntrDMA
.section .text.startIntrDMA, "ax", @progbits
.globl startIntrDMA
startIntrDMA:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(D_80051574)
    addiu $a0, $a0, %lo(D_80051574)
    sw $ra, 0x10($sp)
    jal func_8003DB74
     ori $a1, $zero, 0x8
    ori $a0, $zero, 0x3
    lui $v0, %hi(D_80051570)
    lw $v0, %lo(D_80051570)($v0)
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

# @library main 8003D948 trapIntrDMA
.section .text.trapIntrDMA, "ax", @progbits
.globl trapIntrDMA
trapIntrDMA:
    lui $v0, %hi(D_80051570)
    lw $v0, %lo(D_80051570)($v0)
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
    beq $s1, $zero, .L8003DA24
     nop
    ori $s4, $zero, 0x1
    lui $s3, 0xFF
    ori $s3, $s3, 0xFFFF
    lui $s5, %hi(D_80051574)
    addiu $s5, $s5, %lo(D_80051574)
.L8003D99C:
    beq $s1, $zero, .L8003DA00
     addu $s0, $zero, $zero
    addu $s2, $s5, $zero
.L8003D9A8:
    slti $v0, $s0, 0x7
    beq $v0, $zero, .L8003DA00
     andi $v0, $s1, 0x1
    beq $v0, $zero, .L8003D9F0
     addiu $v0, $s0, 0x18
    lui $a0, %hi(D_80051570)
    lw $a0, %lo(D_80051570)($a0)
    sllv $v0, $s4, $v0
    lw $v1, 0x0($a0)
    or $v0, $v0, $s3
    and $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lw $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L8003D9F0
     nop
    jalr $v0
     nop
.L8003D9F0:
    addiu $s2, $s2, 0x4
    srl $s1, $s1, 1
    bne $s1, $zero, .L8003D9A8
     addiu $s0, $s0, 0x1
.L8003DA00:
    lui $v0, %hi(D_80051570)
    lw $v0, %lo(D_80051570)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    srl $v0, $v0, 24
    andi $s1, $v0, 0x7F
    bne $s1, $zero, .L8003D99C
     nop
.L8003DA24:
    lui $a1, %hi(D_80051570)
    lw $a1, %lo(D_80051570)($a1)
    nop
    lw $v0, 0x0($a1)
    lui $v1, 0xFF00
    and $v0, $v0, $v1
    lui $v1, 0x8000
    beq $v0, $v1, .L8003DA5C
     nop
    lw $v0, 0x0($a1)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L8003DAA4
     nop
.L8003DA5C:
    lui $a0, %hi(D_80010624)
    addiu $a0, $a0, %lo(D_80010624)
    lw $a1, 0x0($a1)
    jal printf
     addu $s0, $zero, $zero
.L8003DA70:
    lui $a0, %hi(D_80010640)
    addiu $a0, $a0, %lo(D_80010640)
    addu $a1, $s0, $zero
    lui $v0, %hi(D_80051594)
    lw $v0, %lo(D_80051594)($v0)
    sll $v1, $s0, 4
    addu $v1, $v1, $v0
    lw $a2, 0x0($v1)
    jal printf
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x7
    bne $v0, $zero, .L8003DA70
     nop
.L8003DAA4:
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

# @library main 8003DACC setIntrDMA
.section .text.setIntrDMA, "ax", @progbits
.globl setIntrDMA
setIntrDMA:
    addu $a2, $a0, $zero
    lui $v1, %hi(D_80051574)
    addiu $v1, $v1, %lo(D_80051574)
    sll $v0, $a2, 2
    addu $v1, $v0, $v1
    lw $a3, 0x0($v1)
    addu $a0, $a1, $zero
    beq $a0, $a3, .L8003DB6C
     nop
    beq $a0, $zero, .L8003DB34
     lui $v0, 0xFF
    lui $a1, %hi(D_80051570)
    lw $a1, %lo(D_80051570)($a1)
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
    j .L8003DB6C
     nop
.L8003DB34:
    lui $a1, %hi(D_80051570)
    lw $a1, %lo(D_80051570)($a1)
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
.L8003DB6C:
    jr $ra
     addu $v0, $a3, $zero

# @library main 8003DB74 func_8003DB74
.section .text.func_8003DB74, "ax", @progbits
.globl func_8003DB74
func_8003DB74:
    addiu $sp, $sp, -0x8
    beq $a1, $zero, .L8003DB94
     addiu $v0, $a1, -0x1
    addiu $v1, $zero, -0x1
.L8003DB84:
    sw $zero, 0x0($a0)
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L8003DB84
     addiu $a0, $a0, 0x4
.L8003DB94:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003DBA0 StSetRing
.section .text.StSetRing, "ax", @progbits
.globl StSetRing
StSetRing:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8009C6D4)
    sw $a0, %lo(D_8009C6D4)($at)
    lui $at, %hi(D_8009FE90)
    sw $a1, %lo(D_8009FE90)($at)
    jal StClearRing
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DBD0 CdInit
.section .text.CdInit, "ax", @progbits
.globl CdInit
CdInit:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    ori $s0, $zero, 0x4
    sw $ra, 0x14($sp)
.L8003DBE0:
    jal CdReset
     ori $a0, $zero, 0x1
    ori $v1, $zero, 0x1
    bne $v0, $v1, .L8003DC2C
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
    j .L8003DC4C
     ori $v0, $zero, 0x1
.L8003DC2C:
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L8003DBE0
     nop
    lui $a0, %hi(D_80010650)
    addiu $a0, $a0, %lo(D_80010650)
    jal printf
     nop
    addu $v0, $zero, $zero
.L8003DC4C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DC60 def_cbsync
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

# @library main 8003DC88 def_cbready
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

# @library main 8003DCB0 def_cbread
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

# @library main 8003DCD8 CdStatus
.section .text.CdStatus, "ax", @progbits
.globl CdStatus
CdStatus:
    lui $v0, %hi(D_80051638)
    lbu $v0, %lo(D_80051638)($v0)
    jr $ra
     nop

# @library main 8003DCE8 CdMode
.section .text.CdMode, "ax", @progbits
.globl CdMode
CdMode:
    lui $v0, %hi(D_80051648)
    lbu $v0, %lo(D_80051648)($v0)
    jr $ra
     nop

# @library main 8003DCF8 CdLastCom
.section .text.CdLastCom, "ax", @progbits
.globl CdLastCom
CdLastCom:
    lui $v0, %hi(D_80051649)
    lbu $v0, %lo(D_80051649)($v0)
    jr $ra
     nop

# @library main 8003DD08 CdLastPos
.section .text.CdLastPos, "ax", @progbits
.globl CdLastPos
CdLastPos:
    lui $v0, %hi(D_80051644)
    addiu $v0, $v0, %lo(D_80051644)
    jr $ra
     nop

# @library main 8003DD18 CdReset
.section .text.CdReset, "ax", @progbits
.globl CdReset
CdReset:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    ori $v0, $zero, 0x2
    bne $s0, $v0, .L8003DD40
     sw $ra, 0x14($sp)
    jal CD_initintr
     nop
    j .L8003DD70
     ori $v0, $zero, 0x1
.L8003DD40:
    jal CD_init
     nop
    bne $v0, $zero, .L8003DD70
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L8003DD70
     nop
    jal CD_initvol
     nop
    bne $v0, $zero, .L8003DD70
     addu $v0, $zero, $zero
    ori $v0, $zero, 0x1
.L8003DD70:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003DD84 CdFlush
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

# @library main 8003DDA4 CdSetDebug
.section .text.CdSetDebug, "ax", @progbits
.globl CdSetDebug
CdSetDebug:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    lui $at, %hi(D_80051634)
    sw $a0, %lo(D_80051634)($at)
    jr $ra
     nop

# @library main 8003DDBC CdComstr
.section .text.CdComstr, "ax", @progbits
.globl CdComstr
CdComstr:
    andi $a0, $a0, 0xFF
    sltiu $v0, $a0, 0x1C
    beq $v0, $zero, .L8003DDE4
     sll $v0, $a0, 2
    lui $at, %hi(D_8005164C)
    addiu $at, $at, %lo(D_8005164C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    j .L8003DDEC
     nop
.L8003DDE4:
    lui $v0, %hi(D_80010668)
    addiu $v0, $v0, %lo(D_80010668)
.L8003DDEC:
    jr $ra
     nop

# @library main 8003DDF4 CdIntstr
.section .text.CdIntstr, "ax", @progbits
.globl CdIntstr
CdIntstr:
    andi $a0, $a0, 0xFF
    sltiu $v0, $a0, 0x7
    beq $v0, $zero, .L8003DE1C
     sll $v0, $a0, 2
    lui $at, %hi(D_800516CC)
    addiu $at, $at, %lo(D_800516CC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    j .L8003DE24
     nop
.L8003DE1C:
    lui $v0, %hi(D_80010668)
    addiu $v0, $v0, %lo(D_80010668)
.L8003DE24:
    jr $ra
     nop

# @library main 8003DE2C CdSync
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

# @library main 8003DE4C CdReady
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

# @library main 8003DE6C CdSyncCallback
.section .text.CdSyncCallback, "ax", @progbits
.globl CdSyncCallback
CdSyncCallback:
    lui $v0, %hi(D_80051628)
    lw $v0, %lo(D_80051628)($v0)
    lui $at, %hi(D_80051628)
    sw $a0, %lo(D_80051628)($at)
    jr $ra
     nop

# @library main 8003DE84 CdReadyCallback
.section .text.CdReadyCallback, "ax", @progbits
.globl CdReadyCallback
CdReadyCallback:
    lui $v0, %hi(D_8005162C)
    lw $v0, %lo(D_8005162C)($v0)
    lui $at, %hi(D_8005162C)
    sw $a0, %lo(D_8005162C)($at)
    jr $ra
     nop

# @library main 8003DE9C CdControl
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
    lui $v1, %hi(D_800515A8)
    addiu $v1, $v1, %lo(D_800515A8)
    sw $s5, 0x24($sp)
    lui $s5, %hi(D_80051628)
    lw $s5, %lo(D_80051628)($s5)
    sll $v0, $s3, 2
    sw $s6, 0x28($sp)
    addu $s6, $v0, $v1
    sw $s7, 0x2C($sp)
    addu $s7, $zero, $zero
    sw $ra, 0x30($sp)
.L8003DEF4:
    lui $at, %hi(D_80051628)
    sw $zero, %lo(D_80051628)($at)
    ori $v0, $zero, 0x1
    beq $s3, $v0, .L8003DF30
     nop
    lui $v0, %hi(D_80051638)
    lbu $v0, %lo(D_80051638)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003DF30
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
.L8003DF30:
    beq $s1, $zero, .L8003DF60
     nop
    lw $v0, 0x0($s6)
    nop
    beq $v0, $zero, .L8003DF60
     ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003DF84
     nop
.L8003DF60:
    lui $at, %hi(D_80051628)
    sw $s5, %lo(D_80051628)($at)
    andi $a0, $s4, 0xFF
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    beq $v0, $zero, .L8003DFA4
     addiu $v0, $s7, 0x1
.L8003DF84:
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L8003DEF4
     nop
    lui $at, %hi(D_80051628)
    sw $s5, %lo(D_80051628)($at)
    addiu $s7, $zero, -0x1
    addiu $v0, $s7, 0x1
.L8003DFA4:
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

# @library main 8003DFD4 CdControlF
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
    lui $v1, %hi(D_800515A8)
    addiu $v1, $v1, %lo(D_800515A8)
    sw $s4, 0x20($sp)
    lui $s4, %hi(D_80051628)
    lw $s4, %lo(D_80051628)($s4)
    sll $v0, $s2, 2
    sw $s5, 0x24($sp)
    addu $s5, $v0, $v1
    sw $s6, 0x28($sp)
    addu $s6, $zero, $zero
    sw $ra, 0x2C($sp)
.L8003E024:
    lui $at, %hi(D_80051628)
    sw $zero, %lo(D_80051628)($at)
    ori $v0, $zero, 0x1
    beq $s2, $v0, .L8003E060
     nop
    lui $v0, %hi(D_80051638)
    lbu $v0, %lo(D_80051638)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003E060
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
.L8003E060:
    beq $s1, $zero, .L8003E090
     nop
    lw $v0, 0x0($s5)
    nop
    beq $v0, $zero, .L8003E090
     ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003E0B4
     nop
.L8003E090:
    lui $at, %hi(D_80051628)
    sw $s4, %lo(D_80051628)($at)
    andi $a0, $s3, 0xFF
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     ori $a3, $zero, 0x1
    beq $v0, $zero, .L8003E0D4
     addiu $v0, $s6, 0x1
.L8003E0B4:
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L8003E024
     nop
    lui $at, %hi(D_80051628)
    sw $s4, %lo(D_80051628)($at)
    addiu $s6, $zero, -0x1
    addiu $v0, $s6, 0x1
.L8003E0D4:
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

# @library main 8003E100 CdControlB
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
    lui $v1, %hi(D_800515A8)
    addiu $v1, $v1, %lo(D_800515A8)
    sw $s5, 0x24($sp)
    lui $s5, %hi(D_80051628)
    lw $s5, %lo(D_80051628)($s5)
    sll $v0, $s3, 2
    sw $s6, 0x28($sp)
    addu $s6, $v0, $v1
    sw $ra, 0x2C($sp)
.L8003E150:
    lui $at, %hi(D_80051628)
    sw $zero, %lo(D_80051628)($at)
    ori $v0, $zero, 0x1
    beq $s3, $v0, .L8003E18C
     nop
    lui $v0, %hi(D_80051638)
    lbu $v0, %lo(D_80051638)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003E18C
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
.L8003E18C:
    beq $s1, $zero, .L8003E1BC
     nop
    lw $v0, 0x0($s6)
    nop
    beq $v0, $zero, .L8003E1BC
     ori $a0, $zero, 0x2
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003E1E0
     nop
.L8003E1BC:
    lui $at, %hi(D_80051628)
    sw $s5, %lo(D_80051628)($at)
    andi $a0, $s4, 0xFF
    addu $a1, $s1, $zero
    addu $a2, $s2, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    beq $v0, $zero, .L8003E1F8
     addu $v0, $zero, $zero
.L8003E1E0:
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    bne $s0, $v0, .L8003E150
     nop
    lui $at, %hi(D_80051628)
    sw $s5, %lo(D_80051628)($at)
.L8003E1F8:
    bne $v0, $zero, .L8003E214
     addu $a0, $zero, $zero
    jal CD_sync
     addu $a1, $s2, $zero
    xori $v0, $v0, 0x2
    j .L8003E218
     sltiu $v0, $v0, 0x1
.L8003E214:
    addu $v0, $zero, $zero
.L8003E218:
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

# @library main 8003E244 CdMix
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

# @library main 8003E268 CdGetSector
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

# @library main 8003E28C CdDataCallback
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

# @library main 8003E2B0 CdDataSync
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

# @library main 8003E2D0 CdIntToPos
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

# @library main 8003E3D4 CdPosToInt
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

# @library main 8003E454 getintr
.section .text.getintr, "ax", @progbits
.globl getintr
getintr:
    addiu $sp, $sp, -0x30
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x1
    sw $ra, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sb $v0, 0x0($v1)
    lui $a0, %hi(D_800518F8)
    lw $a0, %lo(D_800518F8)($a0)
    nop
    lbu $v0, 0x0($a0)
    nop
    andi $v0, $v0, 0x7
    sb $v0, 0x10($sp)
    lbu $v0, 0x10($sp)
    nop
    bne $v0, $zero, .L8003E4B8
     addu $s1, $zero, $zero
    j .L8003E9C4
     addu $v0, $zero, $zero
.L8003E4A8:
    lbu $v0, 0x0($a0)
    nop
    andi $v0, $v0, 0x7
    sb $v0, 0x10($sp)
.L8003E4B8:
    lbu $v0, 0x0($a0)
    lbu $v1, 0x10($sp)
    andi $v0, $v0, 0x7
    bne $v1, $v0, .L8003E4A8
     addu $s0, $zero, $zero
    addiu $v1, $sp, 0x18
.L8003E4D0:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L8003E518
     slti $v0, $s0, 0x8
    lui $v0, %hi(D_800518F0)
    lw $v0, %lo(D_800518F0)($v0)
    nop
    lbu $v0, 0x0($v0)
    addiu $s0, $s0, 0x1
    sb $v0, 0x0($v1)
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L8003E4D0
     addiu $v1, $v1, 0x1
    slti $v0, $s0, 0x8
.L8003E518:
    beq $v0, $zero, .L8003E53C
     addiu $v0, $sp, 0x18
    addu $v1, $s0, $v0
    addiu $a0, $sp, 0x20
.L8003E528:
    sb $zero, 0x0($v1)
    addiu $v1, $v1, 0x1
    slt $v0, $v1, $a0
    bne $v0, $zero, .L8003E528
     nop
.L8003E53C:
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    ori $v1, $zero, 0x7
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_800518F4)
    lw $v0, %lo(D_800518F4)($v0)
    nop
    sb $v1, 0x0($v0)
    lbu $v0, 0x10($sp)
    ori $v1, $zero, 0x3
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L8003E5AC
     nop
    lui $v0, %hi(D_80051649)
    lbu $v0, %lo(D_80051649)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_800517EC)
    addiu $at, $at, %lo(D_800517EC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8003E610
     nop
.L8003E5AC:
    lui $v0, %hi(D_80051638)
    lw $v0, %lo(D_80051638)($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L8003E5F0
     nop
    lbu $v0, 0x18($sp)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003E5F0
     nop
    lui $v0, %hi(D_80051640)
    lw $v0, %lo(D_80051640)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80051640)
    sw $v0, %lo(D_80051640)($at)
.L8003E5F0:
    lbu $v0, 0x18($sp)
    lbu $v1, 0x19($sp)
    andi $v0, $v0, 0xFF
    andi $s1, $v0, 0x1D
    lui $at, %hi(D_80051638)
    sw $v0, %lo(D_80051638)($at)
    lui $at, %hi(D_8005163C)
    sw $v1, %lo(D_8005163C)($at)
.L8003E610:
    lbu $v0, 0x10($sp)
    ori $v1, $zero, 0x5
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L8003E684
     nop
    lui $a0, %hi(D_800107D8)
    addiu $a0, $a0, %lo(D_800107D8)
    jal puts
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L8003E684
     nop
    lui $v0, %hi(D_80051649)
    lbu $v0, %lo(D_80051649)($v0)
    lui $a2, %hi(D_80051638)
    lw $a2, %lo(D_80051638)($a2)
    lui $a3, %hi(D_8005163C)
    lw $a3, %lo(D_8005163C)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(D_8005164C)
    addiu $at, $at, %lo(D_8005164C)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $a0, %hi(D_800107E4)
    addiu $a0, $a0, %lo(D_800107E4)
    jal printf
     nop
.L8003E684:
    lbu $v0, 0x10($sp)
    nop
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L8003E99C
     sll $v0, $v1, 2
    lui $at, %hi(D_80010820)
    addiu $at, $at, %lo(D_80010820)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8003E6B8:
    beq $s1, $zero, .L8003E704
     ori $v0, $zero, 0x5
    lui $v1, %hi(D_80051904)
    addiu $v1, $v1, %lo(D_80051904)
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_8006E120)
    addiu $v1, $v1, %lo(D_8006E120)
    beq $v1, $zero, .L8003E800
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E6E4:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E6E4
     addiu $v1, $v1, 0x1
    j .L8003E9C4
     ori $v0, $zero, 0x2
.L8003E704:
    lui $v0, %hi(D_80051649)
    lbu $v0, %lo(D_80051649)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_800516EC)
    addiu $at, $at, %lo(D_800516EC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8003E774
     ori $v0, $zero, 0x3
    lui $v1, %hi(D_80051904)
    addiu $v1, $v1, %lo(D_80051904)
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_8006E120)
    addiu $v1, $v1, %lo(D_8006E120)
    beq $v1, $zero, .L8003E76C
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E754:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E754
     addiu $v1, $v1, 0x1
.L8003E76C:
    j .L8003E9C4
     ori $v0, $zero, 0x1
.L8003E774:
    lui $v1, %hi(D_80051904)
    addiu $v1, $v1, %lo(D_80051904)
    ori $v0, $zero, 0x2
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_8006E120)
    addiu $v1, $v1, %lo(D_8006E120)
    beq $v1, $zero, .L8003E800
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E79C:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E79C
     addiu $v1, $v1, 0x1
    j .L8003E9C4
     ori $v0, $zero, 0x2
.L8003E7BC:
    beq $s1, $zero, .L8003E7C8
     ori $v0, $zero, 0x2
    ori $v0, $zero, 0x5
.L8003E7C8:
    lui $at, %hi(D_80051904)
    sb $v0, %lo(D_80051904)($at)
    lui $v1, %hi(D_8006E120)
    addiu $v1, $v1, %lo(D_8006E120)
    beq $v1, $zero, .L8003E800
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E7E8:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E7E8
     addiu $v1, $v1, 0x1
.L8003E800:
    j .L8003E9C4
     ori $v0, $zero, 0x2
.L8003E808:
    beq $s1, $zero, .L8003E82C
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L8003E820
     nop
    addu $s1, $zero, $zero
.L8003E820:
    beq $s1, $zero, .L8003E82C
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x5
.L8003E82C:
    lui $at, %hi(D_80051905)
    sb $v0, %lo(D_80051905)($at)
    lui $v1, %hi(D_8006E128)
    addiu $v1, $v1, %lo(D_8006E128)
    beq $v1, $zero, .L8003E864
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E84C:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E84C
     addiu $v1, $v1, 0x1
.L8003E864:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_800518F8)
    lw $v1, %lo(D_800518F8)($v1)
    ori $v0, $zero, 0x4
    sb $zero, 0x0($v1)
    j .L8003E9C4
     nop
.L8003E88C:
    lui $a0, %hi(D_8006E130)
    addiu $a0, $a0, %lo(D_8006E130)
    addiu $a1, $sp, 0x18
    ori $v0, $zero, 0x4
    lui $at, %hi(D_80051906)
    sb $v0, %lo(D_80051906)($at)
    lui $v1, %hi(D_80051906)
    lbu $v1, %lo(D_80051906)($v1)
    lui $v0, %hi(D_80051905)
    addiu $v0, $v0, %lo(D_80051905)
    sb $v1, 0x0($v0)
    beq $a0, $zero, .L8003E8DC
     ori $v1, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E8C4:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a0)
    bne $v1, $a2, .L8003E8C4
     addiu $a0, $a0, 0x1
.L8003E8DC:
    lui $v1, %hi(D_8006E128)
    addiu $v1, $v1, %lo(D_8006E128)
    beq $v1, $zero, .L8003E90C
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E8F4:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E8F4
     addiu $v1, $v1, 0x1
.L8003E90C:
    j .L8003E9C4
     ori $v0, $zero, 0x4
.L8003E914:
    lui $a0, %hi(D_8006E120)
    addiu $a0, $a0, %lo(D_8006E120)
    addiu $a1, $sp, 0x18
    ori $v0, $zero, 0x5
    lui $at, %hi(D_80051905)
    sb $v0, %lo(D_80051905)($at)
    lui $v1, %hi(D_80051905)
    lbu $v1, %lo(D_80051905)($v1)
    lui $v0, %hi(D_80051904)
    addiu $v0, $v0, %lo(D_80051904)
    sb $v1, 0x0($v0)
    beq $a0, $zero, .L8003E964
     ori $v1, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E94C:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a0)
    bne $v1, $a2, .L8003E94C
     addiu $a0, $a0, 0x1
.L8003E964:
    lui $v1, %hi(D_8006E128)
    addiu $v1, $v1, %lo(D_8006E128)
    beq $v1, $zero, .L8003E994
     addiu $a1, $sp, 0x18
    ori $a0, $zero, 0x7
    addiu $a2, $zero, -0x1
.L8003E97C:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, -0x1
    sb $v0, 0x0($v1)
    bne $a0, $a2, .L8003E97C
     addiu $v1, $v1, 0x1
.L8003E994:
    j .L8003E9C4
     ori $v0, $zero, 0x6
.L8003E99C:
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
.L8003E9C4:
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
    .word .L8003E808
    .word .L8003E7BC
    .word .L8003E6B8
    .word .L8003E88C
    .word .L8003E914

# @library main 8003E9DC CD_sync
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
    lui $s3, %hi(D_800516CC)
    addiu $s3, $s3, %lo(D_800516CC)
    lui $s2, %hi(D_80051904)
    addiu $s2, $s2, %lo(D_80051904)
    addiu $s4, $s2, 0x1
    addiu $v0, $v0, 0x3C0
    lui $at, %hi(D_8006E138)
    sw $v0, %lo(D_8006E138)($at)
    lui $v0, %hi(D_80010834)
    addiu $v0, $v0, %lo(D_80010834)
    lui $at, %hi(D_8006E13C)
    sw $zero, %lo(D_8006E13C)($at)
    lui $at, %hi(D_8006E140)
    sw $v0, %lo(D_8006E140)($at)
.L8003EA48:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8006E138)
    lw $v1, %lo(D_8006E138)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8003EA90
     nop
    lui $v1, %hi(D_8006E13C)
    lw $v1, %lo(D_8006E13C)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_8006E13C)
    sw $v0, %lo(D_8006E13C)($at)
    lui $v0, 0x3C
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003EB08
     nop
.L8003EA90:
    lui $a0, %hi(D_800107AC)
    addiu $a0, $a0, %lo(D_800107AC)
    jal puts
     nop
    lbu $a0, 0x0($s2)
    lbu $v0, 0x1($s2)
    lui $a1, %hi(D_8006E140)
    lw $a1, %lo(D_8006E140)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    sll $a0, $a0, 2
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_80051649)
    lbu $v0, %lo(D_80051649)($v0)
    addu $a0, $a0, $s3
    sll $v0, $v0, 2
    sw $v1, 0x10($sp)
    lui $at, %hi(D_8005164C)
    addiu $at, $at, %lo(D_8005164C)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lw $a3, 0x0($a0)
    lui $a0, %hi(D_800107BC)
    addiu $a0, $a0, %lo(D_800107BC)
    jal printf
     nop
    jal CD_flush
     nop
    j .L8003EB0C
     addiu $v0, $zero, -0x1
.L8003EB08:
    addu $v0, $zero, $zero
.L8003EB0C:
    bne $v0, $zero, .L8003EC34
     addiu $v0, $zero, -0x1
    jal CheckCallback
     nop
    beq $v0, $zero, .L8003EBCC
     nop
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $s1, $v0, 0x3
.L8003EB3C:
    jal getintr
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L8003EBBC
     andi $v0, $s0, 0x4
    beq $v0, $zero, .L8003EB84
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_8005162C)
    lw $v0, %lo(D_8005162C)($v0)
    nop
    beq $v0, $zero, .L8003EB80
     nop
    lbu $a0, 0x0($s4)
    lui $a1, %hi(D_8006E128)
    addiu $a1, $a1, %lo(D_8006E128)
    jalr $v0
     nop
.L8003EB80:
    andi $v0, $s0, 0x2
.L8003EB84:
    beq $v0, $zero, .L8003EB3C
     nop
    lui $v0, %hi(D_80051628)
    lw $v0, %lo(D_80051628)($v0)
    nop
    beq $v0, $zero, .L8003EB3C
     nop
    lbu $a0, 0x0($s2)
    lui $a1, %hi(D_8006E120)
    addiu $a1, $a1, %lo(D_8006E120)
    jalr $v0
     nop
    j .L8003EB3C
     nop
.L8003EBBC:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    sb $s1, 0x0($v0)
.L8003EBCC:
    lbu $v0, 0x0($s2)
    nop
    andi $a2, $v0, 0xFF
    ori $v0, $zero, 0x2
    beq $a2, $v0, .L8003EBEC
     ori $v0, $zero, 0x5
    bne $a2, $v0, .L8003EC2C
     nop
.L8003EBEC:
    ori $v0, $zero, 0x2
    sb $v0, 0x0($s2)
    addu $a1, $s6, $zero
    lui $a0, %hi(D_8006E120)
    addiu $a0, $a0, %lo(D_8006E120)
    beq $a1, $zero, .L8003EC24
     ori $v1, $zero, 0x7
    addiu $a3, $zero, -0x1
.L8003EC0C:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a1)
    bne $v1, $a3, .L8003EC0C
     addiu $a1, $a1, 0x1
.L8003EC24:
    j .L8003EC34
     addu $v0, $a2, $zero
.L8003EC2C:
    beq $s5, $zero, .L8003EA48
     addu $v0, $zero, $zero
.L8003EC34:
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

# @library main 8003EC60 CD_ready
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
    lui $s5, %hi(D_800516CC)
    addiu $s5, $s5, %lo(D_800516CC)
    lui $s2, %hi(D_80051904)
    addiu $s2, $s2, %lo(D_80051904)
    addiu $s6, $s2, 0x1
    addiu $s3, $s2, 0x2
    addiu $v0, $v0, 0x3C0
    lui $at, %hi(D_8006E138)
    sw $v0, %lo(D_8006E138)($at)
    lui $v0, %hi(D_8001083C)
    addiu $v0, $v0, %lo(D_8001083C)
    lui $at, %hi(D_8006E13C)
    sw $zero, %lo(D_8006E13C)($at)
    lui $at, %hi(D_8006E140)
    sw $v0, %lo(D_8006E140)($at)
.L8003ECD4:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8006E138)
    lw $v1, %lo(D_8006E138)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8003ED1C
     nop
    lui $v1, %hi(D_8006E13C)
    lw $v1, %lo(D_8006E13C)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_8006E13C)
    sw $v0, %lo(D_8006E13C)($at)
    lui $v0, 0x3C
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003ED94
     nop
.L8003ED1C:
    lui $a0, %hi(D_800107AC)
    addiu $a0, $a0, %lo(D_800107AC)
    jal puts
     nop
    lbu $a0, 0x0($s2)
    lbu $v0, 0x1($s2)
    lui $a1, %hi(D_8006E140)
    lw $a1, %lo(D_8006E140)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    sll $a0, $a0, 2
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_80051649)
    lbu $v0, %lo(D_80051649)($v0)
    addu $a0, $a0, $s5
    sll $v0, $v0, 2
    sw $v1, 0x10($sp)
    lui $at, %hi(D_8005164C)
    addiu $at, $at, %lo(D_8005164C)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lw $a3, 0x0($a0)
    lui $a0, %hi(D_800107BC)
    addiu $a0, $a0, %lo(D_800107BC)
    jal printf
     nop
    jal CD_flush
     nop
    j .L8003ED98
     addiu $v0, $zero, -0x1
.L8003ED94:
    addu $v0, $zero, $zero
.L8003ED98:
    bne $v0, $zero, .L8003EF00
     addiu $v0, $zero, -0x1
    jal CheckCallback
     nop
    beq $v0, $zero, .L8003EE58
     nop
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $s1, $v0, 0x3
.L8003EDC8:
    jal getintr
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L8003EE48
     andi $v0, $s0, 0x4
    beq $v0, $zero, .L8003EE10
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_8005162C)
    lw $v0, %lo(D_8005162C)($v0)
    nop
    beq $v0, $zero, .L8003EE0C
     nop
    lbu $a0, 0x0($s6)
    lui $a1, %hi(D_8006E128)
    addiu $a1, $a1, %lo(D_8006E128)
    jalr $v0
     nop
.L8003EE0C:
    andi $v0, $s0, 0x2
.L8003EE10:
    beq $v0, $zero, .L8003EDC8
     nop
    lui $v0, %hi(D_80051628)
    lw $v0, %lo(D_80051628)($v0)
    nop
    beq $v0, $zero, .L8003EDC8
     nop
    lbu $a0, 0x0($s2)
    lui $a1, %hi(D_8006E120)
    addiu $a1, $a1, %lo(D_8006E120)
    jalr $v0
     nop
    j .L8003EDC8
     nop
.L8003EE48:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    sb $s1, 0x0($v0)
.L8003EE58:
    lbu $v0, 0x0($s3)
    nop
    andi $a2, $v0, 0xFF
    beq $a2, $zero, .L8003EEA8
     nop
    sb $zero, 0x0($s3)
    lui $a0, %hi(D_8006E130)
    addiu $a0, $a0, %lo(D_8006E130)
    beq $s4, $zero, .L8003EEF0
     addu $a1, $s4, $zero
    ori $v1, $zero, 0x7
    addiu $a3, $zero, -0x1
.L8003EE88:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a1)
    bne $v1, $a3, .L8003EE88
     addiu $a1, $a1, 0x1
    j .L8003EF00
     addu $v0, $a2, $zero
.L8003EEA8:
    lbu $v0, -0x1($s3)
    nop
    andi $a2, $v0, 0xFF
    beq $a2, $zero, .L8003EEF8
     nop
    sb $zero, -0x1($s3)
    addu $a1, $s4, $zero
    lui $a0, %hi(D_8006E128)
    addiu $a0, $a0, %lo(D_8006E128)
    beq $a1, $zero, .L8003EEF0
     ori $v1, $zero, 0x7
    addiu $a3, $zero, -0x1
.L8003EED8:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a1)
    bne $v1, $a3, .L8003EED8
     addiu $a1, $a1, 0x1
.L8003EEF0:
    j .L8003EF00
     addu $v0, $a2, $zero
.L8003EEF8:
    beq $s7, $zero, .L8003ECD4
     addu $v0, $zero, $zero
.L8003EF00:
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

# @library main 8003EF30 CD_cw
.section .text.CD_cw, "ax", @progbits
.globl CD_cw
CD_cw:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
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
    bne $v0, $zero, .L8003EFA0
     sw $s1, 0x2C($sp)
    andi $v0, $s3, 0xFF
    sll $v0, $v0, 2
    lui $at, %hi(D_8005164C)
    addiu $at, $at, %lo(D_8005164C)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $a0, %hi(D_80010848)
    addiu $a0, $a0, %lo(D_80010848)
    jal printf
     nop
.L8003EFA0:
    andi $v0, $s3, 0xFF
    sll $v1, $v0, 2
    lui $at, %hi(D_8005186C)
    addiu $at, $at, %lo(D_8005186C)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8003F008
     addu $a0, $zero, $zero
    bne $s5, $zero, .L8003F008
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L8003F368
     addiu $v0, $zero, -0x2
    lui $at, %hi(D_8005164C)
    addiu $at, $at, %lo(D_8005164C)
    addu $at, $at, $v1
    lw $a1, 0x0($at)
    lui $a0, %hi(D_80010850)
    addiu $a0, $a0, %lo(D_80010850)
    jal printf
     nop
    j .L8003F368
     addiu $v0, $zero, -0x2
.L8003F008:
    jal CD_sync
     addu $a1, $zero, $zero
    andi $v1, $s3, 0xFF
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L8003F04C
     addu $a0, $zero, $zero
    addu $v1, $s5, $zero
.L8003F024:
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_80051644)
    addiu $at, $at, %lo(D_80051644)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L8003F024
     addiu $v1, $v1, 0x1
.L8003F04C:
    lui $v0, %hi(D_80051904)
    addiu $v0, $v0, %lo(D_80051904)
    sb $zero, 0x0($v0)
    andi $v0, $s3, 0xFF
    sll $a0, $v0, 2
    lui $at, %hi(D_8005176C)
    addiu $at, $at, %lo(D_8005176C)
    addu $at, $at, $a0
    lw $v0, 0x0($at)
    lui $v1, %hi(D_8005176C)
    addiu $v1, $v1, %lo(D_8005176C)
    beq $v0, $zero, .L8003F088
     nop
    lui $at, %hi(D_80051905)
    sb $zero, %lo(D_80051905)($at)
.L8003F088:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    sb $zero, 0x0($v0)
    addiu $v0, $v1, 0x100
    addu $v1, $a0, $v0
    lw $v0, 0x0($v1)
    nop
    blez $v0, .L8003F0E0
     addu $a0, $zero, $zero
    addu $a2, $v1, $zero
    addu $a1, $s5, $zero
.L8003F0B8:
    lui $v1, %hi(D_800518F4)
    lw $v1, %lo(D_800518F4)($v1)
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    sb $v0, 0x0($v1)
    lw $v0, 0x0($a2)
    addiu $a0, $a0, 0x1
    slt $v0, $a0, $v0
    bne $v0, $zero, .L8003F0B8
     nop
.L8003F0E0:
    lui $v0, %hi(D_800518F0)
    lw $v0, %lo(D_800518F0)($v0)
    lui $at, %hi(D_80051649)
    sb $s3, %lo(D_80051649)($at)
    sb $s3, 0x0($v0)
    bne $s0, $zero, .L8003F368
     addu $v0, $zero, $zero
    jal VSync
     addiu $a0, $zero, -0x1
    addiu $v0, $v0, 0x3C0
    lui $a0, %hi(D_80051904)
    addiu $a0, $a0, %lo(D_80051904)
    lui $at, %hi(D_8006E138)
    sw $v0, %lo(D_8006E138)($at)
    lui $at, %hi(D_8006E13C)
    sw $zero, %lo(D_8006E13C)($at)
    lbu $v1, 0x0($a0)
    lui $v0, %hi(D_80010860)
    addiu $v0, $v0, %lo(D_80010860)
    lui $at, %hi(D_8006E140)
    sw $v0, %lo(D_8006E140)($at)
    bne $v1, $zero, .L8003F2E0
     nop
    lui $s4, %hi(D_800516CC)
    addiu $s4, $s4, %lo(D_800516CC)
    addu $s2, $a0, $zero
    addiu $s6, $a0, 0x1
.L8003F14C:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8006E138)
    lw $v1, %lo(D_8006E138)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8003F194
     nop
    lui $v1, %hi(D_8006E13C)
    lw $v1, %lo(D_8006E13C)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_8006E13C)
    sw $v0, %lo(D_8006E13C)($at)
    lui $v0, 0x3C
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003F20C
     nop
.L8003F194:
    lui $a0, %hi(D_800107AC)
    addiu $a0, $a0, %lo(D_800107AC)
    jal puts
     nop
    lbu $a0, 0x0($s2)
    lbu $v0, 0x1($s2)
    lui $a1, %hi(D_8006E140)
    lw $a1, %lo(D_8006E140)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    sll $a0, $a0, 2
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_80051649)
    lbu $v0, %lo(D_80051649)($v0)
    addu $a0, $a0, $s4
    sll $v0, $v0, 2
    sw $v1, 0x10($sp)
    lui $at, %hi(D_8005164C)
    addiu $at, $at, %lo(D_8005164C)
    addu $at, $at, $v0
    lw $a2, 0x0($at)
    lw $a3, 0x0($a0)
    lui $a0, %hi(D_800107BC)
    addiu $a0, $a0, %lo(D_800107BC)
    jal printf
     nop
    jal CD_flush
     nop
    j .L8003F210
     addiu $v0, $zero, -0x1
.L8003F20C:
    addu $v0, $zero, $zero
.L8003F210:
    bne $v0, $zero, .L8003F368
     addiu $v0, $zero, -0x1
    jal CheckCallback
     nop
    beq $v0, $zero, .L8003F2D0
     nop
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $s1, $v0, 0x3
.L8003F240:
    jal getintr
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L8003F2C0
     andi $v0, $s0, 0x4
    beq $v0, $zero, .L8003F288
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_8005162C)
    lw $v0, %lo(D_8005162C)($v0)
    nop
    beq $v0, $zero, .L8003F284
     nop
    lbu $a0, 0x0($s6)
    lui $a1, %hi(D_8006E128)
    addiu $a1, $a1, %lo(D_8006E128)
    jalr $v0
     nop
.L8003F284:
    andi $v0, $s0, 0x2
.L8003F288:
    beq $v0, $zero, .L8003F240
     nop
    lui $v0, %hi(D_80051628)
    lw $v0, %lo(D_80051628)($v0)
    nop
    beq $v0, $zero, .L8003F240
     nop
    lbu $a0, 0x0($s2)
    lui $a1, %hi(D_8006E120)
    addiu $a1, $a1, %lo(D_8006E120)
    jalr $v0
     nop
    j .L8003F240
     nop
.L8003F2C0:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    sb $s1, 0x0($v0)
.L8003F2D0:
    lbu $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L8003F14C
     nop
.L8003F2E0:
    lui $v0, %hi(D_80051904)
    addiu $v0, $v0, %lo(D_80051904)
    lbu $v0, 0x0($v0)
    ori $v1, $zero, 0x2
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L8003F31C
     addu $a2, $s7, $zero
    andi $v1, $s3, 0xFF
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L8003F31C
     nop
    lbu $v0, 0x0($s5)
    nop
    lui $at, %hi(D_80051648)
    sb $v0, %lo(D_80051648)($at)
.L8003F31C:
    lui $a0, %hi(D_8006E120)
    addiu $a0, $a0, %lo(D_8006E120)
    beq $a2, $zero, .L8003F34C
     nop
    ori $v1, $zero, 0x7
    addiu $a1, $zero, -0x1
.L8003F334:
    lbu $v0, 0x0($a0)
    addiu $a0, $a0, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a2)
    bne $v1, $a1, .L8003F334
     addiu $a2, $a2, 0x1
.L8003F34C:
    lui $v0, %hi(D_80051904)
    addiu $v0, $v0, %lo(D_80051904)
    lbu $v0, 0x0($v0)
    nop
    xori $v0, $v0, 0x5
    sltiu $v0, $v0, 0x1
    subu $v0, $zero, $v0
.L8003F368:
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

# @library main 8003F398 CD_vol
.section .text.CD_vol, "ax", @progbits
.globl CD_vol
CD_vol:
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x2
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F4)
    lw $v1, %lo(D_800518F4)($v1)
    lbu $v0, 0x0($a0)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F8)
    lw $v1, %lo(D_800518F8)($v1)
    lbu $v0, 0x1($a0)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x3
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F0)
    lw $v1, %lo(D_800518F0)($v1)
    lbu $v0, 0x2($a0)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F4)
    lw $v1, %lo(D_800518F4)($v1)
    lbu $v0, 0x3($a0)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F8)
    lw $v1, %lo(D_800518F8)($v1)
    ori $v0, $zero, 0x20
    sb $v0, 0x0($v1)
    jr $ra
     addu $v0, $zero, $zero

# @library main 8003F420 CD_flush
.section .text.CD_flush, "ax", @progbits
.globl CD_flush
CD_flush:
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x7
    beq $v0, $zero, .L8003F4A4
     ori $v1, $zero, 0x7
    ori $a0, $zero, 0x1
.L8003F454:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    sb $a0, 0x0($v0)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    nop
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_800518F4)
    lw $v0, %lo(D_800518F4)($v0)
    nop
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x7
    bne $v0, $zero, .L8003F454
     nop
.L8003F4A4:
    lui $at, %hi(D_80051906)
    sb $zero, %lo(D_80051906)($at)
    lui $v1, %hi(D_80051906)
    lbu $v1, %lo(D_80051906)($v1)
    lui $v0, %hi(D_80051905)
    addiu $v0, $v0, %lo(D_80051905)
    sb $v1, 0x0($v0)
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_80051904)
    sb $v0, %lo(D_80051904)($at)
    sb $zero, 0x0($v1)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_800518FC)
    lw $v1, %lo(D_800518FC)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    jr $ra
     nop

# @library main 8003F500 CD_initvol
.section .text.CD_initvol, "ax", @progbits
.globl CD_initvol
CD_initvol:
    lui $v1, %hi(D_80051900)
    lw $v1, %lo(D_80051900)($v1)
    nop
    lhu $v0, 0x1B8($v1)
    nop
    bne $v0, $zero, .L8003F53C
     addiu $sp, $sp, -0x8
    lhu $v0, 0x1BA($v1)
    nop
    bne $v0, $zero, .L8003F540
     ori $v0, $zero, 0x3FFF
    sh $v0, 0x180($v1)
    sh $v0, 0x182($v1)
    lui $v1, %hi(D_80051900)
    lw $v1, %lo(D_80051900)($v1)
.L8003F53C:
    ori $v0, $zero, 0x3FFF
.L8003F540:
    sh $v0, 0x1B0($v1)
    sh $v0, 0x1B2($v1)
    ori $v0, $zero, 0xC001
    sh $v0, 0x1AA($v1)
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x80
    sb $v0, 0x2($sp)
    sb $v0, 0x0($sp)
    ori $v0, $zero, 0x2
    sb $zero, 0x3($sp)
    sb $zero, 0x1($sp)
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F4)
    lw $v1, %lo(D_800518F4)($v1)
    lbu $v0, 0x0($sp)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F8)
    lw $v1, %lo(D_800518F8)($v1)
    lbu $v0, 0x1($sp)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x3
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F0)
    lw $v1, %lo(D_800518F0)($v1)
    lbu $v0, 0x2($sp)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F4)
    lw $v1, %lo(D_800518F4)($v1)
    lbu $v0, 0x3($sp)
    nop
    sb $v0, 0x0($v1)
    lui $v1, %hi(D_800518F8)
    lw $v1, %lo(D_800518F8)($v1)
    ori $v0, $zero, 0x20
    sb $v0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8003F5F4 CD_initintr
.section .text.CD_initintr, "ax", @progbits
.globl CD_initintr
CD_initintr:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8005162C)
    sw $zero, %lo(D_8005162C)($at)
    lui $at, %hi(D_80051628)
    sw $zero, %lo(D_80051628)($at)
    lui $at, %hi(D_8005163C)
    sw $zero, %lo(D_8005163C)($at)
    lui $at, %hi(D_80051638)
    sw $zero, %lo(D_80051638)($at)
    jal ResetCallback
     nop
    lui $a1, %hi(func_8003FAAC)
    addiu $a1, $a1, %lo(func_8003FAAC)
    jal InterruptCallback
     ori $a0, $zero, 0x2
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003F644 CD_init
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
    lui $a1, %hi(D_80051908)
    addiu $a1, $a1, %lo(D_80051908)
    jal printf
     nop
    lui $at, %hi(D_80051649)
    sb $zero, %lo(D_80051649)($at)
    lui $at, %hi(D_80051648)
    sb $zero, %lo(D_80051648)($at)
    lui $at, %hi(D_8005162C)
    sw $zero, %lo(D_8005162C)($at)
    lui $at, %hi(D_80051628)
    sw $zero, %lo(D_80051628)($at)
    lui $at, %hi(D_8005163C)
    sw $zero, %lo(D_8005163C)($at)
    lui $at, %hi(D_80051638)
    sw $zero, %lo(D_80051638)($at)
    jal ResetCallback
     nop
    lui $a1, %hi(func_8003FAAC)
    addiu $a1, $a1, %lo(func_8003FAAC)
    jal InterruptCallback
     ori $a0, $zero, 0x2
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x7
    beq $v0, $zero, .L8003F740
     ori $a0, $zero, 0x1
    ori $v1, $zero, 0x7
.L8003F6F0:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    sb $a0, 0x0($v0)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    nop
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_800518F4)
    lw $v0, %lo(D_800518F4)($v0)
    nop
    sb $v1, 0x0($v0)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    andi $v0, $v0, 0x7
    bne $v0, $zero, .L8003F6F0
     nop
.L8003F740:
    ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(D_80051906)
    sb $zero, %lo(D_80051906)($at)
    lui $v1, %hi(D_80051906)
    lbu $v1, %lo(D_80051906)($v1)
    lui $v0, %hi(D_80051905)
    addiu $v0, $v0, %lo(D_80051905)
    sb $v1, 0x0($v0)
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
    ori $v0, $zero, 0x2
    lui $at, %hi(D_80051904)
    sb $v0, %lo(D_80051904)($at)
    sb $zero, 0x0($v1)
    lui $v0, %hi(D_800518F8)
    lw $v0, %lo(D_800518F8)($v0)
    addu $a3, $zero, $zero
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_800518FC)
    lw $v1, %lo(D_800518FC)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    jal CD_cw
     nop
    lui $v0, %hi(D_80051638)
    lw $v0, %lo(D_80051638)($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L8003F7D0
     ori $a0, $zero, 0x1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
.L8003F7D0:
    ori $a0, $zero, 0xA
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003F820
     addiu $v0, $zero, -0x1
    ori $a0, $zero, 0xC
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal CD_cw
     addu $a3, $zero, $zero
    bne $v0, $zero, .L8003F820
     addiu $v0, $zero, -0x1
    addu $a0, $zero, $zero
    jal CD_sync
     addu $a1, $zero, $zero
    xori $v0, $v0, 0x2
    sltu $v0, $zero, $v0
    subu $v0, $zero, $v0
.L8003F820:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003F830 CD_datasync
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
    lui $s3, %hi(D_8005164C)
    addiu $s3, $s3, %lo(D_8005164C)
    lui $s1, %hi(D_80051904)
    addiu $s1, $s1, %lo(D_80051904)
    lui $s0, %hi(D_800516CC)
    addiu $s0, $s0, %lo(D_800516CC)
    addiu $v0, $v0, 0x3C0
    lui $at, %hi(D_8006E138)
    sw $v0, %lo(D_8006E138)($at)
    lui $v0, %hi(D_800108B4)
    addiu $v0, $v0, %lo(D_800108B4)
    lui $at, %hi(D_8006E13C)
    sw $zero, %lo(D_8006E13C)($at)
    lui $at, %hi(D_8006E140)
    sw $v0, %lo(D_8006E140)($at)
.L8003F890:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_8006E138)
    lw $v1, %lo(D_8006E138)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L8003F8D8
     nop
    lui $v1, %hi(D_8006E13C)
    lw $v1, %lo(D_8006E13C)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_8006E13C)
    sw $v0, %lo(D_8006E13C)($at)
    lui $v0, 0x3C
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8003F948
     nop
.L8003F8D8:
    lui $a0, %hi(D_800107AC)
    addiu $a0, $a0, %lo(D_800107AC)
    jal puts
     nop
    lbu $a0, 0x0($s1)
    lbu $v0, 0x1($s1)
    lui $a1, %hi(D_8006E140)
    lw $a1, %lo(D_8006E140)($a1)
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $a0, $a0, 2
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_80051649)
    lbu $v0, %lo(D_80051649)($v0)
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
    j .L8003F94C
     addiu $v0, $zero, -0x1
.L8003F948:
    addu $v0, $zero, $zero
.L8003F94C:
    bne $v0, $zero, .L8003F97C
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80051930)
    lw $v0, %lo(D_80051930)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L8003F97C
     addu $v0, $zero, $zero
    beq $s2, $zero, .L8003F890
     ori $v0, $zero, 0x1
.L8003F97C:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 8003F99C CD_getsector
.section .text.CD_getsector, "ax", @progbits
.globl CD_getsector
CD_getsector:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    lui $a2, 0x2
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_800518F8)
    lw $v1, %lo(D_800518F8)($v1)
    ori $v0, $zero, 0x80
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_80051920)
    lw $v0, %lo(D_80051920)($v0)
    ori $a2, $a2, 0x943
    sw $a2, 0x0($v0)
    lui $v1, %hi(D_800518FC)
    lw $v1, %lo(D_800518FC)($v1)
    ori $v0, $zero, 0x1323
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80051924)
    lw $v1, %lo(D_80051924)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8000
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051928)
    lw $v0, %lo(D_80051928)($v0)
    nop
    sw $a0, 0x0($v0)
    lui $v0, 0x1
    lui $v1, %hi(D_8005192C)
    lw $v1, %lo(D_8005192C)($v1)
    or $a1, $a1, $v0
    sw $a1, 0x0($v1)
    lui $v1, %hi(D_800518EC)
    lw $v1, %lo(D_800518EC)($v1)
.L8003FA24:
    nop
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L8003FA24
     lui $v0, 0x1100
    lui $v1, %hi(D_80051930)
    lw $v1, %lo(D_80051930)($v1)
    nop
    sw $v0, 0x0($v1)
    lui $a0, %hi(D_80051930)
    lw $a0, %lo(D_80051930)($a0)
    nop
    lw $v0, 0x0($a0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L8003FA84
     addu $v1, $a0, $zero
    lui $a0, 0x100
.L8003FA70:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a0
    bne $v0, $zero, .L8003FA70
     nop
.L8003FA84:
    lui $v1, %hi(D_800518FC)
    lw $v1, %lo(D_800518FC)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    jr $ra
     addu $v0, $zero, $zero

# @library main 8003FA9C func_8003FA9C
.section .text.func_8003FA9C, "ax", @progbits
.globl func_8003FA9C
func_8003FA9C:
    lui $at, %hi(D_800518D0)
    sw $a0, %lo(D_800518D0)($at)
    jr $ra
     nop

# @library main 8003FAAC func_8003FAAC
.section .text.func_8003FAAC, "ax", @progbits
.globl func_8003FAAC
func_8003FAAC:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x0($v0)
    lui $s2, %hi(D_80051905)
    addiu $s2, $s2, %lo(D_80051905)
    andi $s1, $v0, 0x3
.L8003FAD8:
    jal getintr
     nop
    addu $s0, $v0, $zero
    beq $s0, $zero, .L8003FB60
     andi $v0, $s0, 0x4
    beq $v0, $zero, .L8003FB20
     andi $v0, $s0, 0x2
    lui $v0, %hi(D_8005162C)
    lw $v0, %lo(D_8005162C)($v0)
    nop
    beq $v0, $zero, .L8003FB1C
     nop
    lbu $a0, 0x0($s2)
    lui $a1, %hi(D_8006E128)
    addiu $a1, $a1, %lo(D_8006E128)
    jalr $v0
     nop
.L8003FB1C:
    andi $v0, $s0, 0x2
.L8003FB20:
    beq $v0, $zero, .L8003FAD8
     nop
    lui $v1, %hi(D_80051628)
    lw $v1, %lo(D_80051628)($v1)
    nop
    beq $v1, $zero, .L8003FAD8
     nop
    lui $v0, %hi(D_80051904)
    addiu $v0, $v0, %lo(D_80051904)
    lbu $a0, 0x0($v0)
    lui $a1, %hi(D_8006E120)
    addiu $a1, $a1, %lo(D_8006E120)
    jalr $v1
     nop
    j .L8003FAD8
     nop
.L8003FB60:
    lui $v0, %hi(D_800518EC)
    lw $v0, %lo(D_800518EC)($v0)
    nop
    sb $s1, 0x0($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8003FB8C CdSearchFile
.section .text.CdSearchFile, "ax", @progbits
.globl CdSearchFile
CdSearchFile:
    lui $v1, %hi(D_80051938)
    lw $v1, %lo(D_80051938)($v1)
    lui $v0, %hi(D_80051640)
    lw $v0, %lo(D_80051640)($v0)
    addiu $sp, $sp, -0x50
    sw $s5, 0x44($sp)
    addu $s5, $a0, $zero
    sw $s3, 0x3C($sp)
    addu $s3, $a1, $zero
    sw $ra, 0x48($sp)
    sw $s4, 0x40($sp)
    sw $s2, 0x38($sp)
    sw $s1, 0x34($sp)
    beq $v1, $v0, .L8003FBEC
     sw $s0, 0x30($sp)
    jal CD_newmedia
     nop
    beq $v0, $zero, .L8003FE4C
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80051640)
    lw $v0, %lo(D_80051640)($v0)
    nop
    lui $at, %hi(D_80051938)
    sw $v0, %lo(D_80051938)($at)
.L8003FBEC:
    lbu $v1, 0x0($s3)
    ori $v0, $zero, 0x5C
    beq $v1, $v0, .L8003FC0C
     ori $a0, $zero, 0x1
    j .L8003FE4C
     addu $v0, $zero, $zero
.L8003FC04:
    j .L8003FC9C
     sb $zero, 0x10($sp)
.L8003FC0C:
    sb $zero, 0x10($sp)
    addu $s0, $s3, $zero
    addu $s2, $zero, $zero
    ori $s4, $zero, 0x5C
.L8003FC1C:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $s4, .L8003FC60
     addiu $s1, $sp, 0x10
    ori $v1, $zero, 0x5C
    lbu $v0, 0x0($s0)
.L8003FC34:
    nop
    beq $v0, $zero, .L8003FCA0
     slti $v0, $s2, 0x8
    lbu $v0, 0x0($s0)
    addiu $s0, $s0, 0x1
    sb $v0, 0x0($s1)
    lbu $v0, 0x0($s0)
    nop
    bne $v0, $v1, .L8003FC34
     addiu $s1, $s1, 0x1
    lbu $v0, 0x0($s0)
.L8003FC60:
    nop
    beq $v0, $zero, .L8003FCA0
     slti $v0, $s2, 0x8
    addiu $s0, $s0, 0x1
    sb $zero, 0x0($s1)
    jal CD_searchdir
     addiu $a1, $sp, 0x10
    addu $a0, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $a0, $v0, .L8003FC04
     nop
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L8003FC1C
     nop
.L8003FC9C:
    slti $v0, $s2, 0x8
.L8003FCA0:
    bne $v0, $zero, .L8003FCD4
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L8003FE48
     addu $a1, $s3, $zero
    lui $a0, %hi(D_800108C0)
    addiu $a0, $a0, %lo(D_800108C0)
    jal printf
     addu $a2, $s2, $zero
    j .L8003FE4C
     addu $v0, $zero, $zero
.L8003FCD4:
    lbu $v0, 0x10($sp)
    nop
    bne $v0, $zero, .L8003FD08
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L8003FE48
     addu $a1, $s3, $zero
    lui $a0, %hi(D_800108DC)
    addiu $a0, $a0, %lo(D_800108DC)
    j .L8003FE40
     nop
.L8003FD08:
    jal CD_cachefile
     sb $zero, 0x0($s1)
    bne $v0, $zero, .L8003FD44
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L8003FE4C
     addu $v0, $zero, $zero
    lui $a0, %hi(D_800108F4)
    addiu $a0, $a0, %lo(D_800108F4)
    jal printf
     nop
    j .L8003FE4C
     addu $v0, $zero, $zero
.L8003FD44:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003FD6C
     addu $s2, $zero, $zero
    lui $a0, %hi(D_80010910)
    addiu $a0, $a0, %lo(D_80010910)
    jal printf
     addiu $a1, $sp, 0x10
.L8003FD6C:
    lui $v0, %hi(D_8006E14C)
    addiu $v0, $v0, %lo(D_8006E14C)
    addiu $s0, $v0, -0x8
    addu $s3, $v0, $zero
    addu $s1, $zero, $zero
.L8003FD80:
    lui $at, %hi(D_8006E14C)
    addiu $at, $at, %lo(D_8006E14C)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L8003FE24
     addu $a0, $s3, $zero
    jal func_8003FE74
     addiu $a1, $sp, 0x10
    beq $v0, $zero, .L8003FE0C
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003FDD4
     nop
    lui $a0, %hi(D_80010930)
    addiu $a0, $a0, %lo(D_80010930)
    jal printf
     addiu $a1, $sp, 0x10
.L8003FDD4:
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
    j .L8003FE4C
     addu $v0, $s0, $zero
.L8003FE0C:
    addiu $s0, $s0, 0x18
    addiu $s3, $s3, 0x18
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x40
    bne $v0, $zero, .L8003FD80
     addiu $s1, $s1, 0x18
.L8003FE24:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L8003FE48
     addiu $a1, $sp, 0x10
    lui $a0, %hi(D_8001093C)
    addiu $a0, $a0, %lo(D_8001093C)
.L8003FE40:
    jal printf
     nop
.L8003FE48:
    addu $v0, $zero, $zero
.L8003FE4C:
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

# @library main 8003FE74 func_8003FE74
.section .text.func_8003FE74, "ax", @progbits
.globl func_8003FE74
func_8003FE74:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal strncmp
     ori $a2, $zero, 0xC
    sltiu $v0, $v0, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8003FE98 CD_newmedia
.section .text.CD_newmedia, "ax", @progbits
.globl CD_newmedia
CD_newmedia:
    addiu $sp, $sp, -0x40
    ori $a0, $zero, 0x1
    ori $a1, $zero, 0x10
    sw $s0, 0x20($sp)
    lui $s0, %hi(D_8006FD44)
    addiu $s0, $s0, %lo(D_8006FD44)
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
    beq $s1, $v0, .L8003FF0C
     addiu $a0, $s0, 0x1
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L80040164
     addu $v0, $zero, $zero
    lui $a0, %hi(D_8001094C)
    addiu $a0, $a0, %lo(D_8001094C)
    jal printf
     nop
    j .L80040164
     addu $v0, $zero, $zero
.L8003FF0C:
    lui $a1, %hi(D_80010978)
    addiu $a1, $a1, %lo(D_80010978)
    jal strncmp
     ori $a2, $zero, 0x5
    beq $v0, $zero, .L8003FF50
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L80040164
     addu $v0, $zero, $zero
    lui $a0, %hi(D_80010980)
    addiu $a0, $a0, %lo(D_80010980)
    jal printf
     nop
    j .L80040164
     addu $v0, $zero, $zero
.L8003FF50:
    lui $a1, %hi(D_8006FDD0)
    addiu $a1, $a1, %lo(D_8006FDD0)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    nop
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    ori $a0, $zero, 0x1
    lw $a1, 0x18($sp)
    jal cd_read
     addu $a2, $s0, $zero
    beq $v0, $s1, .L8003FFB4
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L80040164
     addu $v0, $zero, $zero
    lw $a1, 0x18($sp)
    lui $a0, %hi(D_800109B0)
    addiu $a0, $a0, %lo(D_800109B0)
    jal printf
     nop
    j .L80040164
     addu $v0, $zero, $zero
.L8003FFB4:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L8003FFDC
     addu $s1, $s0, $zero
    lui $a0, %hi(D_800109D4)
    addiu $a0, $a0, %lo(D_800109D4)
    jal printf
     nop
.L8003FFDC:
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L80040108
     addu $a3, $zero, $zero
    lui $s4, %hi(D_8006E74C)
    addiu $s4, $s4, %lo(D_8006E74C)
    addiu $s5, $s4, 0x4
.L8003FFF4:
    lbu $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L80040108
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
    lui $at, %hi(D_8006E744)
    addiu $at, $at, %lo(D_8006E744)
    addu $at, $at, $s0
    sw $s3, 0x0($at)
    lui $at, %hi(D_8006E748)
    addiu $at, $at, %lo(D_8006E748)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    lbu $a2, 0x0($s1)
    jal func_80040560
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
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800400E4
     addu $s1, $s1, $v1
    lui $at, %hi(D_8006E74C)
    addiu $at, $at, %lo(D_8006E74C)
    addu $at, $at, $s0
    lw $a1, 0x0($at)
    lui $at, %hi(D_8006E744)
    addiu $at, $at, %lo(D_8006E744)
    addu $at, $at, $s0
    lw $a2, 0x0($at)
    lui $at, %hi(D_8006E748)
    addiu $at, $at, %lo(D_8006E748)
    addu $at, $at, $s0
    lw $a3, 0x0($at)
    lui $a0, %hi(D_800109F4)
    addiu $a0, $a0, %lo(D_800109F4)
    jal printf
     sw $s2, 0x10($sp)
.L800400E4:
    addu $a3, $s3, $zero
    slti $v0, $a3, 0x80
    beq $v0, $zero, .L80040134
     nop
    lui $v0, %hi(D_80070544)
    addiu $v0, $v0, %lo(D_80070544)
    sltu $v0, $s1, $v0
    bne $v0, $zero, .L8003FFF4
     nop
.L80040108:
    slti $v0, $a3, 0x80
    beq $v0, $zero, .L80040134
     sll $v0, $a3, 1
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_8006E748)
    addiu $at, $at, %lo(D_8006E748)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
.L80040134:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    lui $at, %hi(D_80051934)
    sw $zero, %lo(D_80051934)($at)
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80040164
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_80010A08)
    addiu $a0, $a0, %lo(D_80010A08)
    jal printf
     addu $a1, $a3, $zero
    ori $v0, $zero, 0x1
.L80040164:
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

# @library main 8004018C CD_searchdir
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
    lui $s2, %hi(D_8006E750)
    addiu $s2, $s2, %lo(D_8006E750)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x24($sp)
.L800401C0:
    lui $at, %hi(D_8006E748)
    addiu $at, $at, %lo(D_8006E748)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L80040210
     nop
    bne $v0, $s3, .L800401FC
     addu $a0, $s4, $zero
    jal strcmp
     addu $a1, $s2, $zero
    bne $v0, $zero, .L80040200
     addiu $s2, $s2, 0x2C
    j .L80040214
     addiu $v0, $s0, 0x1
.L800401FC:
    addiu $s2, $s2, 0x2C
.L80040200:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x80
    bne $v0, $zero, .L800401C0
     addiu $s1, $s1, 0x2C
.L80040210:
    addiu $v0, $zero, -0x1
.L80040214:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80040238 CD_cachefile
.section .text.CD_cachefile, "ax", @progbits
.globl CD_cachefile
CD_cachefile:
    lui $v0, %hi(D_80051934)
    lw $v0, %lo(D_80051934)($v0)
    addiu $sp, $sp, -0x40
    sw $s6, 0x38($sp)
    addu $s6, $a0, $zero
    sw $ra, 0x3C($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    beq $s6, $v0, .L800404C4
     sw $s0, 0x20($sp)
    ori $a0, $zero, 0x1
    sll $v0, $s6, 1
    addu $v0, $v0, $s6
    sll $v0, $v0, 2
    subu $v0, $v0, $s6
    sll $v0, $v0, 2
    lui $at, %hi(D_8006E720)
    addiu $at, $at, %lo(D_8006E720)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $s0, %hi(D_8006FD44)
    addiu $s0, $s0, %lo(D_8006FD44)
    jal cd_read
     addu $a2, $s0, $zero
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L800402DC
     nop
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    blez $v0, .L800404C8
     addiu $v0, $zero, -0x1
    lui $a0, %hi(D_80010A2C)
    addiu $a0, $a0, %lo(D_80010A2C)
    jal printf
     nop
    j .L800404C8
     addiu $v0, $zero, -0x1
.L800402DC:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80040304
     addu $s2, $zero, $zero
    lui $a0, %hi(D_80010A4C)
    addiu $a0, $a0, %lo(D_80010A4C)
    jal printf
     nop
.L80040304:
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L80040470
     nop
    lui $s5, %hi(D_8006E144)
    addiu $s5, $s5, %lo(D_8006E144)
    addiu $s3, $s5, 0x8
    addu $s1, $zero, $zero
    addu $s4, $s5, $zero
.L80040324:
    lbu $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L80040470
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
    beq $s2, $zero, .L80040388
     ori $v0, $zero, 0x1
    beq $s2, $v0, .L80040398
     addu $a0, $s3, $zero
    j .L800403B8
     nop
.L80040388:
    lui $v0, %hi(D_80010A68)
    lhu $v0, %lo(D_80010A68)($v0)
    j .L800403D4
     sh $v0, 0x8($s5)
.L80040398:
    lui $v0, %hi(D_80010A6C)
    lh $v0, %lo(D_80010A6C)($v0)
    lui $v1, %hi(D_80010A6E)
    lb $v1, %lo(D_80010A6E)($v1)
    sh $v0, 0x20($s5)
    sb $v1, 0x22($s5)
    j .L800403D4
     nop
.L800403B8:
    lbu $a2, 0x20($s0)
    jal func_80040560
     addiu $a1, $s0, 0x21
    lbu $v0, 0x20($s0)
    nop
    addu $v0, $s3, $v0
    sb $zero, 0x0($v0)
.L800403D4:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L80040440
     addiu $s4, $s4, 0x18
    lui $at, %hi(D_8006E144)
    addiu $at, $at, %lo(D_8006E144)
    addu $at, $at, $s1
    lbu $a1, 0x0($at)
    lui $at, %hi(D_8006E145)
    addiu $at, $at, %lo(D_8006E145)
    addu $at, $at, $s1
    lbu $a2, 0x0($at)
    lui $at, %hi(D_8006E146)
    addiu $at, $at, %lo(D_8006E146)
    addu $at, $at, $s1
    lbu $a3, 0x0($at)
    lui $at, %hi(D_8006E148)
    addiu $at, $at, %lo(D_8006E148)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    lui $a0, %hi(D_80010A70)
    addiu $a0, $a0, %lo(D_80010A70)
    sw $s3, 0x14($sp)
    jal printf
     sw $v0, 0x10($sp)
.L80040440:
    addiu $s3, $s3, 0x18
    lbu $v0, 0x0($s0)
    addiu $s2, $s2, 0x1
    addu $s0, $s0, $v0
    slti $v0, $s2, 0x40
    beq $v0, $zero, .L80040470
     addiu $s1, $s1, 0x18
    lui $v0, %hi(D_80070544)
    addiu $v0, $v0, %lo(D_80070544)
    sltu $v0, $s0, $v0
    bne $v0, $zero, .L80040324
     nop
.L80040470:
    lui $at, %hi(D_80051934)
    sw $s6, %lo(D_80051934)($at)
    slti $v0, $s2, 0x40
    beq $v0, $zero, .L8004049C
     sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 3
    lui $at, %hi(D_8006E14C)
    addiu $at, $at, %lo(D_8006E14C)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
.L8004049C:
    lui $v0, %hi(D_80051634)
    lw $v0, %lo(D_80051634)($v0)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800404C8
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_80010A8C)
    addiu $a0, $a0, %lo(D_80010A8C)
    jal printf
     addu $a1, $s2, $zero
.L800404C4:
    ori $v0, $zero, 0x1
.L800404C8:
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

# @library main 800404F4 cd_read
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

# @library main 80040560 func_80040560
.section .text.func_80040560, "ax", @progbits
.globl func_80040560
func_80040560:
    addiu $sp, $sp, -0x8
    beq $a2, $zero, .L80040588
     addiu $v1, $a2, -0x1
    addiu $a2, $zero, -0x1
.L80040570:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addiu $v1, $v1, -0x1
    sb $v0, 0x0($a0)
    bne $v1, $a2, .L80040570
     addiu $a0, $a0, 0x1
.L80040588:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80040594 CdRead2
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
    beq $v0, $zero, .L80040604
     andi $v0, $s0, 0x20
    beq $v0, $zero, .L800405DC
     ori $v0, $zero, 0x1
    lui $at, %hi(D_80071C18)
    sw $zero, %lo(D_80071C18)($at)
    j .L800405E4
     nop
.L800405DC:
    lui $at, %hi(D_80071C18)
    sw $v0, %lo(D_80071C18)($at)
.L800405E4:
    lui $a0, %hi(func_80040950)
    addiu $a0, $a0, %lo(func_80040950)
    jal CdDataCallback
     nop
    lui $a0, %hi(func_80040628)
    addiu $a0, $a0, %lo(func_80040628)
    jal CdReadyCallback
     nop
.L80040604:
    ori $a0, $zero, 0x1B
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80040628 func_80040628
.section .text.func_80040628, "ax", @progbits
.globl func_80040628
func_80040628:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StCdInterrupt
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80040648 CdDiskReady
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
    bne $v0, $zero, .L80040754
     ori $v0, $zero, 0x10
    ori $a0, $zero, 0x13
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    addu $a1, $v0, $zero
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L800406C0
     ori $s1, $zero, 0x2
    lbu $a0, 0x10($sp)
    ori $v1, $zero, 0x2
    bne $a0, $v1, .L80040754
     ori $v0, $zero, 0x5
    beq $a1, $zero, .L80040754
     nop
    j .L80040754
     ori $v0, $zero, 0x2
.L800406C0:
    addu $s0, $zero, $zero
.L800406C4:
    lbu $v0, 0x10($sp)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L80040728
     nop
    lbu $v0, 0x10($sp)
    nop
    bne $v0, $s1, .L800406F0
     nop
    bne $a1, $zero, .L80040754
     ori $v0, $zero, 0x2
.L800406F0:
    jal VSync
     ori $a0, $zero, 0x1E
    ori $a0, $zero, 0x13
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    lbu $v1, 0x10($sp)
    nop
    bne $v1, $s1, .L800406F0
     addu $a1, $v0, $zero
    beq $a1, $zero, .L800406F0
     ori $v0, $zero, 0x2
    j .L80040754
     nop
.L80040728:
    jal VSync
     ori $a0, $zero, 0x1E
    ori $a0, $zero, 0x13
    addu $a1, $zero, $zero
    jal CdControlB
     addiu $a2, $sp, 0x10
    addu $a1, $v0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800406C4
     ori $v0, $zero, 0x5
.L80040754:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 8004076C CdGetDiskType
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
    bne $v0, $zero, .L80040880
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
.L800407E0:
    jal CdReady
     addiu $a1, $sp, 0x818
    addu $v1, $v0, $zero
    beq $v1, $s1, .L80040814
     addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    beq $v0, $zero, .L80040814
     ori $a0, $zero, 0x1B
    addiu $a1, $sp, 0x10
    jal CdControl
     addu $a2, $zero, $zero
    j .L800407E0
     addu $a0, $zero, $zero
.L80040814:
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L80040844
     ori $a0, $zero, 0x9
    lbu $v1, 0x818($sp)
    nop
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L8004083C
     andi $v0, $v1, 0x2
    j .L80040880
     ori $v0, $zero, 0x10
.L8004083C:
    j .L80040880
     sltu $v0, $zero, $v0
.L80040844:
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
    bne $v1, $zero, .L80040880
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x2
.L80040880:
    lw $ra, 0x830($sp)
    lw $s1, 0x82C($sp)
    lw $s0, 0x828($sp)
    addiu $sp, $sp, 0x838
    jr $ra
     nop

# @library main 80040898 StClearRing
.section .text.StClearRing, "ax", @progbits
.globl StClearRing
StClearRing:
    addiu $sp, $sp, -0x18
    lui $a1, %hi(D_8009FE90)
    lw $a1, %lo(D_8009FE90)($a1)
    sw $ra, 0x10($sp)
    lui $at, %hi(D_8009C550)
    sw $zero, %lo(D_8009C550)($at)
    lui $at, %hi(D_8009C54C)
    sw $zero, %lo(D_8009C54C)($at)
    lui $at, %hi(D_8009C548)
    sw $zero, %lo(D_8009C548)($at)
    lui $at, %hi(D_80095D80)
    sw $zero, %lo(D_80095D80)($at)
    jal func_80040B84
     addu $a0, $zero, $zero
    lui $at, %hi(movie_sector_waits)
    sw $zero, %lo(movie_sector_waits)($at)
    lui $at, %hi(D_80071C10)
    sh $zero, %lo(D_80071C10)($at)
    lui $at, %hi(D_80071740)
    sw $zero, %lo(D_80071740)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800408F8 StUnSetRing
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
    lui $v0, %hi(D_8005194C)
    lw $v0, %lo(D_8005194C)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v0, %hi(D_80051958)
    lw $v0, %lo(D_80051958)($v0)
    nop
    sb $zero, 0x0($v0)
    jal ExitCriticalSection
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80040950 func_80040950
.section .text.func_80040950, "ax", @progbits
.globl func_80040950
func_80040950:
    lui $v0, %hi(D_8009C54C)
    lw $v0, %lo(D_8009C54C)($v0)
    lui $v1, %hi(D_8009C6D4)
    lw $v1, %lo(D_8009C6D4)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x2
    sh $v1, 0x0($v0)
    lui $a2, %hi(D_80070544)
    addiu $a2, $a2, %lo(D_80070544)
    lwl $v1, 0x1F($v0)
    lwr $v1, 0x1C($v0)
    nop
    swl $v1, 0x3($a2)
    swr $v1, 0x0($a2)
    lw $v0, 0x8($v0)
    lui $v1, %hi(D_8009C548)
    lw $v1, %lo(D_8009C548)($v1)
    lui $a0, %hi(D_80074EA0)
    lw $a0, %lo(D_80074EA0)($a0)
    lui $at, %hi(D_80070548)
    sw $v0, %lo(D_80070548)($at)
    lui $at, %hi(D_8009C54C)
    sw $v1, %lo(D_8009C54C)($at)
    beq $a0, $zero, .L800409C8
     nop
    jalr $a0
     nop
.L800409C8:
    lui $at, %hi(D_80095D80)
    sw $zero, %lo(D_80095D80)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800409E0 StGetBackloc
.section .text.StGetBackloc, "ax", @progbits
.globl StGetBackloc
StGetBackloc:
    lui $v0, %hi(D_80071C18)
    lw $v0, %lo(D_80071C18)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $v0, $zero, .L80040A28
     sw $ra, 0x14($sp)
    lui $a0, %hi(D_80070544)
    addiu $a0, $a0, %lo(D_80070544)
    jal CdPosToInt
     nop
    addiu $a0, $v0, 0x1
    jal CdIntToPos
     addu $a1, $s0, $zero
    lui $v0, %hi(D_80070548)
    lw $v0, %lo(D_80070548)($v0)
    j .L80040A2C
     nop
.L80040A28:
    addiu $v0, $zero, -0x1
.L80040A2C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80040A40 StSetStream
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
    lui $at, %hi(D_8009C6C0)
    sw $zero, %lo(D_8009C6C0)($at)
    lui $at, %hi(D_80074EA0)
    sw $s1, %lo(D_80074EA0)($at)
    lui $at, %hi(D_80071C14)
    sw $s0, %lo(D_80071C14)($at)
    lui $at, %hi(D_80081DC0)
    sw $zero, %lo(D_80081DC0)($at)
    lui $at, %hi(D_8007E764)
    sw $zero, %lo(D_8007E764)($at)
    lui $at, %hi(D_80071C10)
    sh $zero, %lo(D_80071C10)($at)
    lui $at, %hi(D_80071740)
    sw $zero, %lo(D_80071740)($at)
    lui $at, %hi(D_800756E4)
    sw $s2, %lo(D_800756E4)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80040AC8 StFreeRing
.section .text.StFreeRing, "ax", @progbits
.globl StFreeRing
StFreeRing:
    lui $a1, 0x8208
    ori $a1, $a1, 0x2083
    lui $v0, %hi(D_8009FE90)
    lw $v0, %lo(D_8009FE90)($v0)
    lui $a2, %hi(D_8009C6D4)
    lw $a2, %lo(D_8009C6D4)($a2)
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
    beq $v1, $a0, .L80040B2C
     addiu $sp, $sp, -0x8
    j .L80040B78
     ori $v0, $zero, 0x1
.L80040B2C:
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    blez $v0, .L80040B68
     addu $a0, $zero, $zero
    addu $a2, $v0, $zero
    addu $v0, $a0, $a1
.L80040B44:
    addiu $a0, $a0, 0x1
    lui $v1, %hi(D_8009C6D4)
    lw $v1, %lo(D_8009C6D4)($v1)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sh $zero, 0x0($v0)
    slt $v0, $a0, $a2
    bne $v0, $zero, .L80040B44
     addu $v0, $a0, $a1
.L80040B68:
    addu $v0, $a0, $a1
    lui $at, %hi(D_8009C550)
    sw $v0, %lo(D_8009C550)($at)
    addu $v0, $zero, $zero
.L80040B78:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80040B84 func_80040B84
.section .text.func_80040B84, "ax", @progbits
.globl func_80040B84
func_80040B84:
    addiu $sp, $sp, -0x8
    beq $a1, $zero, .L80040BB8
     addu $a2, $zero, $zero
.L80040B90:
    addu $v0, $a2, $a0
    addiu $a2, $a2, 0x1
    lui $v1, %hi(D_8009C6D4)
    lw $v1, %lo(D_8009C6D4)($v1)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $zero, 0x0($v0)
    sltu $v0, $a2, $a1
    bne $v0, $zero, .L80040B90
     nop
.L80040BB8:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80040BC4 StGetNext
.section .text.StGetNext, "ax", @progbits
.globl StGetNext
StGetNext:
    addu $a3, $a0, $zero
    lui $v0, %hi(D_8009C550)
    lw $v0, %lo(D_8009C550)($v0)
    lui $v1, %hi(D_8009C6D4)
    lw $v1, %lo(D_8009C6D4)($v1)
    sll $v0, $v0, 5
    addu $a2, $v0, $v1
    lhu $v0, 0x0($a2)
    ori $v1, $zero, 0x1
    andi $v0, $v0, 0xFFFF
    bne $v0, $v1, .L80040C28
     addu $t0, $a1, $zero
    lui $v0, %hi(D_8009C6C8)
    lw $v0, %lo(D_8009C6C8)($v0)
    lui $at, %hi(D_8009C550)
    sw $zero, %lo(D_8009C550)($at)
    beq $v0, $zero, .L80040C10
     nop
    sh $zero, 0x0($a2)
.L80040C10:
    lui $v0, %hi(D_8009C550)
    lw $v0, %lo(D_8009C550)($v0)
    lui $v1, %hi(D_8009C6D4)
    lw $v1, %lo(D_8009C6D4)($v1)
    sll $v0, $v0, 5
    addu $a2, $v0, $v1
.L80040C28:
    lhu $v0, 0x0($a2)
    ori $v1, $zero, 0x2
    andi $v0, $v0, 0xFFFF
    bne $v0, $v1, .L80040C80
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x4
    sh $v0, 0x0($a2)
    addu $v0, $zero, $zero
    lui $a0, %hi(D_8009FE90)
    lw $a0, %lo(D_8009FE90)($a0)
    lui $v1, %hi(D_8009C6D4)
    lw $v1, %lo(D_8009C6D4)($v1)
    lui $a1, %hi(D_8009C550)
    lw $a1, %lo(D_8009C550)($a1)
    sll $a0, $a0, 5
    addu $a0, $a0, $v1
    sll $v1, $a1, 6
    subu $v1, $v1, $a1
    sll $v1, $v1, 5
    addu $a0, $a0, $v1
    sw $a0, 0x0($a3)
    sw $a2, 0x0($t0)
.L80040C80:
    jr $ra
     nop

# @library main 80040C88 StSetMask
.section .text.StSetMask, "ax", @progbits
.globl StSetMask
StSetMask:
    lui $at, %hi(D_8009C6CC)
    sw $a0, %lo(D_8009C6CC)($at)
    lui $at, %hi(D_8007E76C)
    sw $a1, %lo(D_8007E76C)($at)
    lui $at, %hi(D_8009C6C8)
    sw $a2, %lo(D_8009C6C8)($at)
    jr $ra
     nop

# @library main 80040CA8 StCdInterrupt
.section .text.StCdInterrupt, "ax", @progbits
.globl StCdInterrupt
StCdInterrupt:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(D_80095D80)
    lw $v0, %lo(D_80095D80)($v0)
    ori $a0, $zero, 0x1
    beq $v0, $a0, .L80041610
     sw $ra, 0x38($sp)
    lui $v0, %hi(D_80071C14)
    lw $v0, %lo(D_80071C14)($v0)
    nop
    beq $v0, $zero, .L80040D34
     nop
    lui $v0, %hi(D_800519DC)
    lw $v0, %lo(D_800519DC)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L80040D34
     nop
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    lui $at, %hi(movie_sector_waits)
    sw $a0, %lo(movie_sector_waits)($at)
    beq $v0, $zero, .L80040D24
     nop
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
.L80040D24:
    lui $at, %hi(D_80051A04)
    sw $a0, %lo(D_80051A04)($at)
    j .L80041610
     nop
.L80040D34:
    jal CdReady
     addiu $a1, $sp, 0x30
    ori $v1, $zero, 0x5
    beq $v0, $v1, .L80041610
     nop
    lbu $v0, 0x30($sp)
    lbu $v1, 0x31($sp)
    sh $v0, 0x22($sp)
    sh $v1, 0x24($sp)
    lhu $v0, 0x22($sp)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80040D7C
     ori $v0, $zero, 0x3
    lui $at, %hi(D_80051A04)
    sw $v0, %lo(D_80051A04)($at)
    j .L80041610
     nop
.L80040D7C:
    lui $v0, %hi(D_8009C548)
    lw $v0, %lo(D_8009C548)($v0)
    lui $v1, %hi(D_8009C6D4)
    lw $v1, %lo(D_8009C6D4)($v1)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    lui $at, %hi(D_8007054C)
    sw $v0, %lo(D_8007054C)($at)
    lhu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L80040DEC
     nop
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L80040DDC
     ori $v0, $zero, 0x4
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
    ori $v0, $zero, 0x4
.L80040DDC:
    lui $at, %hi(D_80051A04)
    sw $v0, %lo(D_80051A04)($at)
    j .L80041610
     nop
.L80040DEC:
    lui $v0, %hi(D_800519BC)
    lw $v0, %lo(D_800519BC)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v0, %hi(D_800519C8)
    lw $v0, %lo(D_800519C8)($v0)
    nop
    sb $zero, 0x0($v0)
    lui $v0, %hi(D_800519BC)
    lw $v0, %lo(D_800519BC)($v0)
    lui $a0, 0x2
    sb $zero, 0x0($v0)
    lui $v1, %hi(D_800519C8)
    lw $v1, %lo(D_800519C8)($v1)
    ori $v0, $zero, 0x80
    sb $v0, 0x0($v1)
    lui $v0, %hi(D_800519CC)
    lw $v0, %lo(D_800519CC)($v0)
    ori $a0, $a0, 0x943
    sw $a0, 0x0($v0)
    lui $v1, %hi(D_800519D0)
    lw $v1, %lo(D_800519D0)($v1)
    ori $v0, $zero, 0x1323
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80071C18)
    lw $v0, %lo(D_80071C18)($v0)
    nop
    bne $v0, $zero, .L80040EB4
     nop
    addiu $v1, $sp, 0x28
    addiu $a0, $sp, 0x2C
.L80040E68:
    lui $v0, %hi(D_800519C4)
    lw $v0, %lo(D_800519C4)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    sb $v0, 0x0($v1)
    addiu $v1, $v1, 0x1
    sltu $v0, $v1, $a0
    bne $v0, $zero, .L80040E68
     nop
    addu $v1, $zero, $zero
    lui $a0, %hi(D_800519C4)
    lw $a0, %lo(D_800519C4)($a0)
.L80040E9C:
    nop
    lbu $v0, 0x0($a0)
    addiu $v1, $v1, 0x1
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L80040E9C
     nop
.L80040EB4:
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L80040EF4
     lui $t0, 0x1100
    ori $a2, $zero, 0x8
    addu $a3, $zero, $zero
    lui $a1, %hi(D_80099FC8)
    lw $a1, %lo(D_80099FC8)($a1)
    lui $a0, %hi(D_8007054C)
    lw $a0, %lo(D_8007054C)($a0)
    sll $a1, $a1, 11
    jal func_80041620
     addu $a1, $a1, $v0
    j .L80040F18
     nop
.L80040EF4:
    ori $a0, $zero, 0x3
    addu $a2, $zero, $zero
    lui $a1, %hi(D_8007054C)
    lw $a1, %lo(D_8007054C)($a1)
    ori $a3, $zero, 0x8
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    jal func_80041654
     sw $zero, 0x18($sp)
.L80040F18:
    lui $a0, %hi(D_800519EC)
    lw $a0, %lo(D_800519EC)($a0)
    nop
    lw $v0, 0x0($a0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L80040F50
     addu $v1, $a0, $zero
    lui $a0, 0x100
.L80040F3C:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a0
    bne $v0, $zero, .L80040F3C
     nop
.L80040F50:
    lui $v0, %hi(D_8007054C)
    lw $v0, %lo(D_8007054C)($v0)
    lui $v1, 0x2
    lwl $a0, 0x2B($sp)
    lwr $a0, 0x28($sp)
    nop
    swl $a0, 0x1F($v0)
    swr $a0, 0x1C($v0)
    lui $v0, %hi(D_800519CC)
    lw $v0, %lo(D_800519CC)($v0)
    ori $v1, $v1, 0x843
    sw $v1, 0x0($v0)
    lui $v1, %hi(D_800519D0)
    lw $v1, %lo(D_800519D0)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_8009C6CC)
    lw $v1, %lo(D_8009C6CC)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L80041014
     nop
    lui $a0, %hi(D_8007E76C)
    lw $a0, %lo(D_8007E76C)($a0)
    nop
    beq $a0, $zero, .L80041014
     nop
    lui $v1, %hi(D_8007054C)
    lw $v1, %lo(D_8007054C)($v1)
    nop
    lhu $v0, 0x8($v1)
    nop
    beq $a0, $v0, .L8004100C
     nop
    sh $zero, 0x0($v1)
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L80041610
     nop
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
    j .L80041610
     nop
.L8004100C:
    lui $at, %hi(D_8009C6CC)
    sw $zero, %lo(D_8009C6CC)($at)
.L80041014:
    lui $a0, %hi(D_8007054C)
    lw $a0, %lo(D_8007054C)($a0)
    nop
    lhu $v0, 0x0($a0)
    ori $v1, $zero, 0x160
    andi $v0, $v0, 0xFFFF
    bne $v0, $v1, .L80041050
     nop
    lhu $v0, 0x2($a0)
    lui $v1, %hi(D_80081DC0)
    lw $v1, %lo(D_80081DC0)($v1)
    srl $v0, $v0, 10
    andi $v0, $v0, 0x1F
    beq $v0, $v1, .L80041098
     nop
.L80041050:
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L80041074
     nop
    lui $at, %hi(D_80099FC8)
    sw $zero, %lo(D_80099FC8)($at)
    j .L80041078
     nop
.L80041074:
    lhu $v0, 0x0($a0)
.L80041078:
    lui $v1, %hi(D_8007054C)
    lw $v1, %lo(D_8007054C)($v1)
    ori $v0, $zero, 0x5
    lui $at, %hi(D_80051A04)
    sw $v0, %lo(D_80051A04)($at)
    sh $zero, 0x0($v1)
    j .L80041610
     nop
.L80041098:
    lui $v1, %hi(D_80071C10)
    lh $v1, %lo(D_80071C10)($v1)
    lhu $v0, 0x4($a0)
    nop
    bne $v1, $v0, .L800410D4
     nop
    lui $v1, %hi(D_80071740)
    lw $v1, %lo(D_80071740)($v1)
    nop
    beq $v1, $zero, .L80041158
     nop
    lhu $v0, 0x8($a0)
    nop
    beq $v1, $v0, .L80041158
     nop
.L800410D4:
    lui $a0, %hi(D_8009C54C)
    lw $a0, %lo(D_8009C54C)($a0)
    lui $a1, %hi(D_8009C548)
    lw $a1, %lo(D_8009C548)($a1)
    lui $at, %hi(D_80071740)
    sw $zero, %lo(D_80071740)($at)
    lui $at, %hi(D_80071C10)
    sh $zero, %lo(D_80071C10)($at)
    jal func_80040B84
     subu $a1, $a1, $a0
    lui $v0, %hi(D_8009C54C)
    lw $v0, %lo(D_8009C54C)($v0)
    lui $v1, %hi(D_8007054C)
    lw $v1, %lo(D_8007054C)($v1)
    lui $at, %hi(D_8009C548)
    sw $v0, %lo(D_8009C548)($at)
    sh $zero, 0x0($v1)
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L80041148
     ori $v0, $zero, 0x6
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
    ori $v0, $zero, 0x6
.L80041148:
    lui $at, %hi(D_80051A04)
    sw $v0, %lo(D_80051A04)($at)
    j .L80041610
     nop
.L80041158:
    lui $v1, %hi(D_8007054C)
    lw $v1, %lo(D_8007054C)($v1)
    nop
    lhu $v0, 0x4($v1)
    nop
    bne $v0, $zero, .L800413C0
     ori $v0, $zero, 0xA
    lhu $v0, 0x8($v1)
    lui $v1, %hi(D_8009C6C8)
    lw $v1, %lo(D_8009C6C8)($v1)
    lui $at, %hi(D_80071C10)
    sh $zero, %lo(D_80071C10)($at)
    andi $v0, $v0, 0xFFFF
    lui $at, %hi(D_80071740)
    sw $v0, %lo(D_80071740)($at)
    beq $v1, $zero, .L8004124C
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L8004124C
     nop
    lui $a0, %hi(D_8009C54C)
    lw $a0, %lo(D_8009C54C)($a0)
    lui $a1, %hi(D_8009C548)
    lw $a1, %lo(D_8009C548)($a1)
    lui $at, %hi(D_80071740)
    sw $zero, %lo(D_80071740)($at)
    lui $at, %hi(D_80071C10)
    sh $zero, %lo(D_80071C10)($at)
    jal func_80040B84
     subu $a1, $a1, $a0
    lui $v0, %hi(D_8009C54C)
    lw $v0, %lo(D_8009C54C)($v0)
    lui $v1, %hi(D_8007054C)
    lw $v1, %lo(D_8007054C)($v1)
    lui $at, %hi(D_8009C548)
    sw $v0, %lo(D_8009C548)($at)
    sh $zero, 0x0($v1)
    lui $v1, %hi(D_800756E4)
    lw $v1, %lo(D_800756E4)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009C6CC)
    sw $v0, %lo(D_8009C6CC)($at)
    beq $v1, $zero, .L8004120C
     nop
    jalr $v1
     nop
.L8004120C:
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L8004123C
     ori $v0, $zero, 0x7
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
    ori $v0, $zero, 0x7
.L8004123C:
    lui $at, %hi(D_80051A04)
    sw $v0, %lo(D_80051A04)($at)
    j .L80041610
     nop
.L8004124C:
    lui $v0, %hi(D_8009FE90)
    lw $v0, %lo(D_8009FE90)($v0)
    lui $v1, %hi(D_8009C548)
    lw $v1, %lo(D_8009C548)($v1)
    lui $a0, %hi(D_8007054C)
    lw $a0, %lo(D_8007054C)($a0)
    subu $v0, $v0, $v1
    lhu $v1, 0x6($a0)
    addiu $v0, $v0, -0x1
    sltu $v0, $v0, $v1
    beq $v0, $zero, .L800413A8
     nop
    lui $v0, %hi(D_8009C6C8)
    lw $v0, %lo(D_8009C6C8)($v0)
    nop
    bne $v0, $zero, .L800412F8
     ori $v0, $zero, 0x1
    sh $v0, 0x0($a0)
    lui $v1, %hi(D_800756E4)
    lw $v1, %lo(D_800756E4)($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009C6CC)
    sw $v0, %lo(D_8009C6CC)($at)
    beq $v1, $zero, .L800412B8
     nop
    jalr $v1
     nop
.L800412B8:
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L800412E8
     ori $v0, $zero, 0x8
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
    ori $v0, $zero, 0x8
.L800412E8:
    lui $at, %hi(D_80051A04)
    sw $v0, %lo(D_80051A04)($at)
    j .L80041610
     nop
.L800412F8:
    lui $v0, %hi(D_8009C6D4)
    lw $v0, %lo(D_8009C6D4)($v0)
    nop
    lh $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L80041358
     ori $v0, $zero, 0x1
    sh $zero, 0x0($a0)
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L80041348
     ori $v0, $zero, 0x9
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
    ori $v0, $zero, 0x9
.L80041348:
    lui $at, %hi(D_80051A04)
    sw $v0, %lo(D_80051A04)($at)
    j .L80041610
     nop
.L80041358:
    sh $v0, 0x0($a0)
    lui $a1, %hi(D_8009C6D4)
    lw $a1, %lo(D_8009C6D4)($a1)
    lui $a0, %hi(D_8007054C)
    lw $a0, %lo(D_8007054C)($a0)
    addu $v1, $zero, $zero
    lui $at, %hi(D_8009C548)
    sw $zero, %lo(D_8009C548)($at)
.L80041378:
    lw $v0, 0x0($a0)
    addiu $a0, $a0, 0x4
    addiu $v1, $v1, 0x1
    sw $v0, 0x0($a1)
    sltiu $v0, $v1, 0x8
    bne $v0, $zero, .L80041378
     addiu $a1, $a1, 0x4
    lui $v0, %hi(D_8009C6D4)
    lw $v0, %lo(D_8009C6D4)($v0)
    nop
    lui $at, %hi(D_8007054C)
    sw $v0, %lo(D_8007054C)($at)
.L800413A8:
    lui $v0, %hi(D_8009C548)
    lw $v0, %lo(D_8009C548)($v0)
    nop
    lui $at, %hi(D_8009C54C)
    sw $v0, %lo(D_8009C54C)($at)
    ori $v0, $zero, 0xA
.L800413C0:
    lui $at, %hi(D_80051A04)
    sw $v0, %lo(D_80051A04)($at)
    lui $v0, %hi(D_80071C10)
    lhu $v0, %lo(D_80071C10)($v0)
    lui $v1, %hi(D_8009FE90)
    lw $v1, %lo(D_8009FE90)($v1)
    lui $a0, %hi(D_8009C548)
    lw $a0, %lo(D_8009C548)($a0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80071C10)
    sh $v0, %lo(D_80071C10)($at)
    lui $v0, %hi(D_8009C6D4)
    lw $v0, %lo(D_8009C6D4)($v0)
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    sll $v0, $a0, 6
    subu $v0, $v0, $a0
    sll $v0, $v0, 5
    lui $a0, %hi(D_80071C14)
    lw $a0, %lo(D_80071C14)($a0)
    addu $v1, $v1, $v0
    lui $at, %hi(D_8009C6D0)
    sw $v1, %lo(D_8009C6D0)($at)
    beq $a0, $zero, .L80041450
     lui $t0, 0x1100
    lui $v1, 0x2
    lui $v0, %hi(D_800519CC)
    lw $v0, %lo(D_800519CC)($v0)
    ori $v1, $v1, 0x943
    sw $v1, 0x0($v0)
    lui $v1, %hi(D_800519D0)
    lw $v1, %lo(D_800519D0)($v1)
    ori $v0, $zero, 0x1323
    sw $v0, 0x0($v1)
    j .L8004146C
     nop
.L80041450:
    lui $v1, 0x2102
    ori $v1, $v1, 0x843
    lui $t0, 0x1140
    lui $v0, %hi(D_800519CC)
    lw $v0, %lo(D_800519CC)($v0)
    ori $t0, $t0, 0x100
    sw $v1, 0x0($v0)
.L8004146C:
    lui $v0, %hi(D_8007054C)
    lw $v0, %lo(D_8007054C)($v0)
    nop
    lhu $v1, 0x6($v0)
    lhu $v0, 0x4($v0)
    addiu $v1, $v1, -0x1
    bne $v1, $v0, .L80041534
     ori $v1, $zero, 0x1
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    lui $at, %hi(D_80095D80)
    sw $v1, %lo(D_80095D80)($at)
    beq $v0, $zero, .L800414E8
     ori $a2, $zero, 0x1F8
    ori $a3, $zero, 0x1
    lui $a1, %hi(D_80099FC8)
    lw $a1, %lo(D_80099FC8)($a1)
    lui $a0, %hi(D_8009C6D0)
    lw $a0, %lo(D_8009C6D0)($a0)
    sll $a1, $a1, 11
    addu $a1, $a1, $v0
    jal func_80041620
     addiu $a1, $a1, 0x20
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
    j .L8004150C
     nop
.L800414E8:
    ori $a0, $zero, 0x3
    addu $a2, $zero, $zero
    lui $a1, %hi(D_8009C6D0)
    lw $a1, %lo(D_8009C6D0)($a1)
    ori $a3, $zero, 0x1F8
    sw $t0, 0x10($sp)
    sw $v1, 0x14($sp)
    jal func_80041654
     sw $zero, 0x18($sp)
.L8004150C:
    lui $v0, %hi(D_8007E764)
    lw $v0, %lo(D_8007E764)($v0)
    lui $at, %hi(D_80071C10)
    sh $zero, %lo(D_80071C10)($at)
    lui $at, %hi(D_80071740)
    sw $zero, %lo(D_80071740)($at)
    lui $at, %hi(D_80081DC0)
    sw $v0, %lo(D_80081DC0)($at)
    j .L800415B0
     nop
.L80041534:
    lui $v0, %hi(D_8009C6C0)
    lw $v0, %lo(D_8009C6C0)($v0)
    nop
    beq $v0, $zero, .L8004158C
     ori $a2, $zero, 0x1F8
    addu $a3, $zero, $zero
    lui $a1, %hi(D_80099FC8)
    lw $a1, %lo(D_80099FC8)($a1)
    lui $a0, %hi(D_8009C6D0)
    lw $a0, %lo(D_8009C6D0)($a0)
    sll $a1, $a1, 11
    addu $a1, $a1, $v0
    jal func_80041620
     addiu $a1, $a1, 0x20
    lui $v0, %hi(D_80099FC8)
    lw $v0, %lo(D_80099FC8)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80099FC8)
    sw $v0, %lo(D_80099FC8)($at)
    j .L800415B0
     nop
.L8004158C:
    ori $a0, $zero, 0x3
    addu $a2, $zero, $zero
    lui $a1, %hi(D_8009C6D0)
    lw $a1, %lo(D_8009C6D0)($a1)
    ori $a3, $zero, 0x1F8
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    jal func_80041654
     sw $zero, 0x18($sp)
.L800415B0:
    lui $v1, %hi(D_800519D0)
    lw $v1, %lo(D_800519D0)($v1)
    ori $v0, $zero, 0x1325
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_8007054C)
    lw $v1, %lo(D_8007054C)($v1)
    ori $v0, $zero, 0x3
    sh $v0, 0x0($v1)
    lui $v0, %hi(D_8009C548)
    lw $v0, %lo(D_8009C548)($v0)
    lui $v1, %hi(D_8009C6C0)
    lw $v1, %lo(D_8009C6C0)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009C548)
    sw $v0, %lo(D_8009C548)($at)
    beq $v1, $zero, .L80041610
     nop
    lui $v0, %hi(D_80095D80)
    lw $v0, %lo(D_80095D80)($v0)
    nop
    beq $v0, $zero, .L80041610
     nop
    jal func_80040950
     nop
.L80041610:
    lw $ra, 0x38($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @library main 80041620 func_80041620
.section .text.func_80041620, "ax", @progbits
.globl func_80041620
func_80041620:
    addiu $sp, $sp, -0x8
    beq $a2, $zero, .L80041648
     addu $v1, $zero, $zero
.L8004162C:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, 0x1
    sw $v0, 0x0($a0)
    sltu $v0, $v1, $a2
    bne $v0, $zero, .L8004162C
     addiu $a0, $a0, 0x4
.L80041648:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80041654 func_80041654
.section .text.func_80041654, "ax", @progbits
.globl func_80041654
func_80041654:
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
    beq $v1, $zero, .L800416E0
     andi $v0, $s1, 0xFF
    lui $a2, 0x1
    lui $v1, 0x100
.L800416B8:
    beq $a0, $a2, .L80041704
     nop
    lui $at, %hi(D_1F801088)
    addu $at, $a1, $at
    lw $v0, %lo(D_1F801088)($at)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800416B8
     addiu $a0, $a0, 0x1
    andi $v0, $s1, 0xFF
.L800416E0:
    ori $a1, $zero, 0x1
    bne $v0, $a1, .L80041728
     sllv $v0, $a1, $s0
    lui $v1, %hi(D_800519D8)
    lw $v1, %lo(D_800519D8)($v1)
    nop
    lbu $a0, 0x2($v1)
    j .L80041740
     or $a0, $a0, $v0
.L80041704:
    lui $at, %hi(D_1F801088)
    addu $at, $a1, $at
    lw $a1, %lo(D_1F801088)($at)
    lui $a0, %hi(D_80010AB4)
    addiu $a0, $a0, %lo(D_80010AB4)
    jal printf
     nop
    j .L800416E0
     andi $v0, $s1, 0xFF
.L80041728:
    lui $v1, %hi(D_800519D8)
    lw $v1, %lo(D_800519D8)($v1)
    nop
    lbu $a0, 0x2($v1)
    nor $v0, $zero, $v0
    and $a0, $a0, $v0
.L80041740:
    sb $a0, 0x2($v1)
    lui $v0, %hi(D_800519D8)
    lw $v0, %lo(D_800519D8)($v0)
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
    lui $a0, %hi(D_800519D4)
    lw $a0, %lo(D_800519D4)($a0)
    sll $v0, $s3, 16
    lw $a2, 0x0($a0)
    or $v0, $v0, $s4
    or $a2, $a2, $v1
    sw $a2, 0x0($a0)
    sw $s2, 0x0($a1)
    addiu $a1, $a1, 0x4
    sw $v0, 0x0($a1)
    lui $v1, %hi(D_800519BC)
    lw $v1, %lo(D_800519BC)($v1)
    nop
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800417D8
     addiu $a1, $a1, 0x4
.L800417C4:
    lbu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800417C4
     nop
.L800417D8:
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

# @library main 80041810 StRingStatus
.section .text.StRingStatus, "ax", @progbits
.globl StRingStatus
StRingStatus:
    lui $a2, %hi(D_8009FE90)
    lw $a2, %lo(D_8009FE90)($a2)
    sh $zero, 0x0($a0)
    lui $v0, %hi(D_8009C548)
    lhu $v0, %lo(D_8009C548)($v0)
    lui $v1, %hi(D_8009C550)
    lhu $v1, %lo(D_8009C550)($v1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    sll $v0, $v0, 16
    bgez $v0, .L800418C4
     nop
    addiu $a2, $a2, -0x1
    bltz $a2, .L80041880
     ori $a3, $zero, 0x1
    lui $v1, %hi(D_8009C6D4)
    lw $v1, %lo(D_8009C6D4)($v1)
    sll $v0, $a2, 5
    addu $v0, $v0, $v1
.L80041860:
    addu $v1, $v0, $zero
    lhu $v0, 0x0($v1)
    nop
    beq $v0, $a3, .L80041880
     nop
    addiu $a2, $a2, -0x1
    bgez $a2, .L80041860
     addiu $v0, $v1, -0x20
.L80041880:
    lhu $v0, 0x0($a1)
    addiu $a2, $a2, 0x1
    addu $v0, $v0, $a2
    j .L800418C4
     sh $v0, 0x0($a1)
.L80041894:
    lui $v0, %hi(D_8009C6D4)
    lw $v0, %lo(D_8009C6D4)($v0)
    nop
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L800418C4
     nop
    lhu $v0, 0x0($a0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a0)
.L800418C4:
    addiu $a2, $a2, -0x1
    bgez $a2, .L80041894
     sll $v1, $a2, 5
    jr $ra
     nop

# @library main 800418D8 func_800418D8
.section .text.func_800418D8, "ax", @progbits
.globl func_800418D8
func_800418D8:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    andi $a0, $a0, 0xFF
    ori $v0, $zero, 0x1
    sw $ra, 0x28($sp)
    bne $a0, $v0, .L800419DC
     sw $s0, 0x20($sp)
    lui $s0, %hi(D_80051A34)
    addiu $s0, $s0, %lo(D_80051A34)
    lw $v0, 0x0($s0)
    nop
    blez $v0, .L800419EC
     nop
    lui $v1, %hi(D_80051A30)
    lw $v1, %lo(D_80051A30)($v1)
    ori $v0, $zero, 0x200
    bne $v1, $v0, .L80041960
     addiu $a0, $sp, 0x10
    jal CdGetSector
     ori $a1, $zero, 0x3
    jal CdPosToInt
     addiu $a0, $sp, 0x10
    lui $v1, %hi(D_80051A40)
    lw $v1, %lo(D_80051A40)($v1)
    nop
    beq $v0, $v1, .L80041960
     nop
    lui $a0, %hi(D_80010ACC)
    addiu $a0, $a0, %lo(D_80010ACC)
    jal puts
     nop
    addiu $v0, $zero, -0x1
    sw $v0, 0x0($s0)
.L80041960:
    lui $s0, %hi(D_80051A28)
    addiu $s0, $s0, %lo(D_80051A28)
    lw $a0, 0x0($s0)
    lui $a1, %hi(D_80051A30)
    lw $a1, %lo(D_80051A30)($a1)
    jal CdGetSector
     nop
    lui $v0, %hi(D_80051A30)
    lw $v0, %lo(D_80051A30)($v0)
    lw $v1, 0x0($s0)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sw $v0, 0x0($s0)
    lui $v0, %hi(D_80051A34)
    lw $v0, %lo(D_80051A34)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_80051A34)
    sw $v0, %lo(D_80051A34)($at)
    lui $v0, %hi(D_80051A34)
    lw $v0, %lo(D_80051A34)($v0)
    lui $v0, %hi(D_80051A40)
    lw $v0, %lo(D_80051A40)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_80051A40)
    sw $v0, %lo(D_80051A40)($at)
    lui $v0, %hi(D_80051A40)
    lw $v0, %lo(D_80051A40)($v0)
    j .L800419EC
     nop
.L800419DC:
    lui $v1, %hi(D_80051A34)
    addiu $v1, $v1, %lo(D_80051A34)
    addiu $v0, $zero, -0x1
    sw $v0, 0x0($v1)
.L800419EC:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_80051A38)
    addiu $v1, $v1, %lo(D_80051A38)
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051A34)
    lw $v0, %lo(D_80051A34)($v0)
    nop
    bgez $v0, .L80041A1C
     nop
    jal func_80041AFC
     ori $a0, $zero, 0x1
.L80041A1C:
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_80051A3C)
    lw $v1, %lo(D_80051A3C)($v1)
    nop
    addiu $v1, $v1, 0x4B0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80041A48
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_80051A34)
    sw $v0, %lo(D_80051A34)($at)
.L80041A48:
    lui $v0, %hi(D_80051A34)
    lw $v0, %lo(D_80051A34)($v0)
    nop
    beq $v0, $zero, .L80041A80
     nop
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_80051A3C)
    lw $v1, %lo(D_80051A3C)($v1)
    nop
    addiu $v1, $v1, 0x4B0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80041AE4
     nop
.L80041A80:
    lui $a0, %hi(D_80051A44)
    lw $a0, %lo(D_80051A44)($a0)
    jal CdSyncCallback
     nop
    lui $a0, %hi(D_80051A48)
    lw $a0, %lo(D_80051A48)($a0)
    jal CdReadyCallback
     nop
    ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControl
     addu $a2, $zero, $zero
    lui $v1, %hi(D_80051A1C)
    lw $v1, %lo(D_80051A1C)($v1)
    nop
    beq $v1, $zero, .L80041AE4
     nop
    lui $v0, %hi(D_80051A34)
    lw $v0, %lo(D_80051A34)($v0)
    nop
    bne $v0, $zero, .L80041ADC
     ori $a0, $zero, 0x5
    ori $a0, $zero, 0x2
.L80041ADC:
    jalr $v1
     addu $a1, $s1, $zero
.L80041AE4:
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @library main 80041AFC func_80041AFC
.section .text.func_80041AFC, "ax", @progbits
.globl func_80041AFC
func_80041AFC:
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
    beq $v0, $zero, .L80041B8C
     nop
    jal VSync
     addiu $a0, $zero, -0x1
    andi $v0, $v0, 0x3F
    bne $v0, $zero, .L80041B5C
     ori $a0, $zero, 0x1
    lui $a0, %hi(D_80010AE4)
    addiu $a0, $a0, %lo(D_80010AE4)
    jal puts
     nop
    ori $a0, $zero, 0x1
.L80041B5C:
    jal CdControlF
     addu $a1, $zero, $zero
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_80051A3C)
    addiu $v1, $v1, %lo(D_80051A3C)
    sw $v0, 0x0($v1)
    addiu $v0, $zero, -0x1
    lui $at, %hi(D_80051A34)
    sw $v0, %lo(D_80051A34)($at)
    j .L80041CB4
     nop
.L80041B8C:
    beq $s1, $zero, .L80041BEC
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
    bne $v0, $zero, .L80041BEC
     addiu $v1, $zero, -0x1
    lui $v0, %hi(D_80051A34)
    addiu $v0, $v0, %lo(D_80051A34)
    sw $v1, 0x0($v0)
    lw $v0, 0x0($v0)
    j .L80041CBC
     nop
.L80041BEC:
    jal CdFlush
     nop
    lui $v0, %hi(D_80051A2C)
    addiu $v0, $v0, %lo(D_80051A2C)
    lw $s0, 0x0($v0)
    nop
    sb $s0, 0x10($sp)
    jal CdMode
     andi $s0, $s0, 0xFF
    bne $s0, $v0, .L80041C20
     ori $a0, $zero, 0xE
    beq $s1, $zero, .L80041C44
     nop
.L80041C20:
    addiu $a1, $sp, 0x10
    jal CdControl
     addu $a2, $zero, $zero
    bne $v0, $zero, .L80041C44
     addiu $v0, $zero, -0x1
    lui $at, %hi(D_80051A34)
    sw $v0, %lo(D_80051A34)($at)
    j .L80041CB4
     nop
.L80041C44:
    jal CdLastPos
     nop
    jal CdPosToInt
     addu $a0, $v0, $zero
    lui $a0, %hi(func_800418D8)
    addiu $a0, $a0, %lo(func_800418D8)
    lui $v1, %hi(D_80051A40)
    addiu $v1, $v1, %lo(D_80051A40)
    sw $v0, 0x0($v1)
    jal CdReadyCallback
     nop
    ori $a0, $zero, 0x6
    lui $v0, %hi(D_80051A24)
    lw $v0, %lo(D_80051A24)($v0)
    addu $a1, $zero, $zero
    lui $at, %hi(D_80051A28)
    sw $v0, %lo(D_80051A28)($at)
    jal CdControlF
     nop
    lui $v0, %hi(D_80051A20)
    lw $v0, %lo(D_80051A20)($v0)
    addiu $a0, $zero, -0x1
    lui $at, %hi(D_80051A34)
    sw $v0, %lo(D_80051A34)($at)
    jal VSync
     nop
    lui $at, %hi(D_80051A38)
    sw $v0, %lo(D_80051A38)($at)
.L80041CB4:
    lui $v0, %hi(D_80051A34)
    lw $v0, %lo(D_80051A34)($v0)
.L80041CBC:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80041CD4 CdReadBreak
.section .text.CdReadBreak, "ax", @progbits
.globl CdReadBreak
CdReadBreak:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_80051A34)
    addiu $v0, $v0, %lo(D_80051A34)
    sw $ra, 0x10($sp)
    sw $zero, 0x0($v0)
    lui $a0, %hi(D_80051A44)
    lw $a0, %lo(D_80051A44)($a0)
    jal CdSyncCallback
     nop
    lui $a0, %hi(D_80051A48)
    lw $a0, %lo(D_80051A48)($a0)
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

# @library main 80041D28 CdRead
.section .text.CdRead, "ax", @progbits
.globl CdRead
CdRead:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(D_80051A2C)
    addiu $v0, $v0, %lo(D_80051A2C)
    sw $ra, 0x10($sp)
    sw $a2, 0x0($v0)
    lw $v0, 0x0($v0)
    nop
    andi $v1, $v0, 0x30
    beq $v1, $zero, .L80041D64
     addu $a3, $a0, $zero
    ori $v0, $zero, 0x20
    beq $v1, $v0, .L80041D78
     ori $v0, $zero, 0x249
    j .L80041D88
     ori $v0, $zero, 0x246
.L80041D64:
    ori $v0, $zero, 0x200
    lui $at, %hi(D_80051A30)
    sw $v0, %lo(D_80051A30)($at)
    j .L80041D94
     nop
.L80041D78:
    lui $at, %hi(D_80051A30)
    sw $v0, %lo(D_80051A30)($at)
    j .L80041D94
     nop
.L80041D88:
    lui $v1, %hi(D_80051A30)
    addiu $v1, $v1, %lo(D_80051A30)
    sw $v0, 0x0($v1)
.L80041D94:
    lui $v1, %hi(D_80051A2C)
    addiu $v1, $v1, %lo(D_80051A2C)
    lw $v0, 0x0($v1)
    addu $a0, $zero, $zero
    ori $v0, $v0, 0x20
    sw $v0, 0x0($v1)
    lui $at, %hi(D_80051A24)
    sw $a1, %lo(D_80051A24)($at)
    lui $at, %hi(D_80051A20)
    sw $a3, %lo(D_80051A20)($at)
    jal CdSyncCallback
     nop
    addu $a0, $zero, $zero
    lui $at, %hi(D_80051A44)
    sw $v0, %lo(D_80051A44)($at)
    jal CdReadyCallback
     nop
    addiu $a0, $zero, -0x1
    lui $at, %hi(D_80051A48)
    sw $v0, %lo(D_80051A48)($at)
    jal VSync
     nop
    lui $at, %hi(D_80051A3C)
    sw $v0, %lo(D_80051A3C)($at)
    jal CdStatus
     nop
    andi $v0, $v0, 0xE0
    beq $v0, $zero, .L80041E14
     ori $a0, $zero, 0x9
    addu $a1, $zero, $zero
    jal CdControlB
     addu $a2, $zero, $zero
.L80041E14:
    jal func_80041AFC
     addu $a0, $zero, $zero
    slt $v0, $zero, $v0
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041E30 CdReadSync
.section .text.CdReadSync, "ax", @progbits
.globl CdReadSync
CdReadSync:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_80051A3C)
    addiu $s1, $s1, %lo(D_80051A3C)
    sw $ra, 0x20($sp)
    sw $s0, 0x10($sp)
.L80041E58:
    jal VSync
     addiu $a0, $zero, -0x1
    lw $v1, 0x0($s1)
    nop
    addiu $v1, $v1, 0x4B0
    slt $v1, $v1, $v0
    bne $v1, $zero, .L80041EC0
     addiu $s0, $zero, -0x1
    lw $v0, -0x8($s1)
    nop
    bltz $v0, .L80041EA8
     nop
    jal VSync
     addiu $a0, $zero, -0x1
    lw $v1, -0x4($s1)
    nop
    addiu $v1, $v1, 0x3C
    slt $v1, $v1, $v0
    beq $v1, $zero, .L80041EBC
     nop
.L80041EA8:
    jal func_80041AFC
     ori $a0, $zero, 0x1
    lw $s0, -0x1C($s1)
    j .L80041EC0
     nop
.L80041EBC:
    lw $s0, -0x8($s1)
.L80041EC0:
    bne $s2, $zero, .L80041ED0
     ori $a0, $zero, 0x1
    bgtz $s0, .L80041E58
     nop
.L80041ED0:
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

# @library main 80041EFC CdReadCallback
.section .text.CdReadCallback, "ax", @progbits
.globl CdReadCallback
CdReadCallback:
    lui $v0, %hi(D_80051A1C)
    lw $v0, %lo(D_80051A1C)($v0)
    lui $at, %hi(D_80051A1C)
    sw $a0, %lo(D_80051A1C)($at)
    jr $ra
     nop

# @library main 80041F14 DecDCTReset
.section .text.DecDCTReset, "ax", @progbits
.globl DecDCTReset
DecDCTReset:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $s0, $zero, .L80041F30
     sw $ra, 0x14($sp)
    jal ResetCallback
     nop
.L80041F30:
    jal MDEC_rest
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80041F4C DecDCTGetEnv
.section .text.DecDCTGetEnv, "ax", @progbits
.globl DecDCTGetEnv
DecDCTGetEnv:
    addu $a2, $a0, $zero
    lui $a1, %hi(D_80051A50)
    addiu $a1, $a1, %lo(D_80051A50)
    ori $v1, $zero, 0xF
    addiu $a3, $zero, -0x1
.L80041F60:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041F60
     addiu $a2, $a2, 0x4
    addiu $a2, $a0, 0x40
    lui $a1, %hi(D_80051A90)
    addiu $a1, $a1, %lo(D_80051A90)
    ori $v1, $zero, 0xF
    addiu $a3, $zero, -0x1
.L80041F8C:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041F8C
     addiu $a2, $a2, 0x4
    addiu $a2, $a0, 0x80
    lui $a1, %hi(D_80051AD4)
    addiu $a1, $a1, %lo(D_80051AD4)
    ori $v1, $zero, 0x1F
    addiu $a3, $zero, -0x1
.L80041FB8:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041FB8
     addiu $a2, $a2, 0x4
    jr $ra
     addu $v0, $a0, $zero

# @library main 80041FD8 DecDCTPutEnv
.section .text.DecDCTPutEnv, "ax", @progbits
.globl DecDCTPutEnv
DecDCTPutEnv:
    lui $a2, %hi(D_80051A50)
    addiu $a2, $a2, %lo(D_80051A50)
    addu $a1, $a0, $zero
    ori $v1, $zero, 0xF
    addiu $a3, $zero, -0x1
.L80041FEC:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80041FEC
     addiu $a2, $a2, 0x4
    lui $a2, %hi(D_80051A90)
    addiu $a2, $a2, %lo(D_80051A90)
    addiu $a1, $a0, 0x40
    ori $v1, $zero, 0xF
    addiu $a3, $zero, -0x1
.L80042018:
    lw $v0, 0x0($a1)
    addiu $a1, $a1, 0x4
    addiu $v1, $v1, -0x1
    sw $v0, 0x0($a2)
    bne $v1, $a3, .L80042018
     addiu $a2, $a2, 0x4
    jr $ra
     addu $v0, $a0, $zero

# @library main 80042038 DecDCTBufSize
.section .text.DecDCTBufSize, "ax", @progbits
.globl DecDCTBufSize
DecDCTBufSize:
    lhu $v0, 0x0($a0)
    jr $ra
     nop

# @library main 80042044 DecDCTin
.section .text.DecDCTin, "ax", @progbits
.globl DecDCTin
DecDCTin:
    addiu $sp, $sp, -0x18
    andi $v0, $a1, 0x1
    beq $v0, $zero, .L80042068
     sw $ra, 0x10($sp)
    lui $v1, 0xF7FF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    j .L80042074
     and $v0, $v0, $v1
.L80042068:
    lw $v0, 0x0($a0)
    lui $v1, 0x800
    or $v0, $v0, $v1
.L80042074:
    sw $v0, 0x0($a0)
    andi $v0, $a1, 0x2
    beq $v0, $zero, .L80042090
     lui $v1, 0x200
    lw $v0, 0x0($a0)
    j .L800420A0
     or $v0, $v0, $v1
.L80042090:
    lui $v1, 0xFDFF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
.L800420A0:
    sw $v0, 0x0($a0)
    lhu $a1, 0x0($a0)
    jal MDEC_in
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800420C0 DecDCTout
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

# @library main 800420E0 DecDCTinSync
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

# @library main 80042100 DecDCToutSync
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

# @library main 80042120 DecDCTinCallback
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

# @library main 80042144 DecDCToutCallback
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

# @library main 80042168 MDEC_rest
.section .text.MDEC_rest, "ax", @progbits
.globl MDEC_rest
MDEC_rest:
    addiu $sp, $sp, -0x18
    addu $a1, $a0, $zero
    beq $a1, $zero, .L8004218C
     sw $ra, 0x10($sp)
    ori $v0, $zero, 0x1
    beq $a1, $v0, .L800421F0
     lui $v0, 0x8000
    j .L80042248
     nop
.L8004218C:
    lui $v1, %hi(D_80051B88)
    lw $v1, %lo(D_80051B88)($v1)
    lui $v0, 0x8000
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051B5C)
    lw $v0, %lo(D_80051B5C)($v0)
    lui $a0, %hi(D_80051A4C)
    addiu $a0, $a0, %lo(D_80051A4C)
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80051B68)
    lw $v0, %lo(D_80051B68)($v0)
    ori $a1, $zero, 0x20
    sw $zero, 0x0($v0)
    lui $v1, %hi(D_80051B88)
    lw $v1, %lo(D_80051B88)($v1)
    lui $v0, 0x6000
    sw $v0, 0x0($v1)
    jal MDEC_in
     nop
    lui $a0, %hi(D_80051AD0)
    addiu $a0, $a0, %lo(D_80051AD0)
    jal MDEC_in
     ori $a1, $zero, 0x20
    j .L80042260
     nop
.L800421F0:
    lui $v1, %hi(D_80051B88)
    lw $v1, %lo(D_80051B88)($v1)
    nop
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051B5C)
    lw $v0, %lo(D_80051B5C)($v0)
    nop
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80051B68)
    lw $v0, %lo(D_80051B68)($v0)
    nop
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80051B68)
    lw $v0, %lo(D_80051B68)($v0)
    lui $v1, %hi(D_80051B88)
    lw $v1, %lo(D_80051B88)($v1)
    lw $v0, 0x0($v0)
    nop
    lui $v0, 0x6000
    sw $v0, 0x0($v1)
    j .L80042260
     nop
.L80042248:
    lui $a0, %hi(D_80010B10)
    addiu $a0, $a0, %lo(D_80010B10)
    jal printf
     nop
    jal exit
     nop
.L80042260:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80042270 MDEC_in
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
    lui $v1, %hi(D_80051B8C)
    lw $v1, %lo(D_80051B8C)($v1)
    srl $s0, $s0, 5
    lw $v0, 0x0($v1)
    sll $s0, $s0, 16
    ori $v0, $v0, 0x88
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80051B54)
    lw $v1, %lo(D_80051B54)($v1)
    addiu $v0, $s1, 0x4
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051B58)
    lw $v0, %lo(D_80051B58)($v0)
    ori $s0, $s0, 0x20
    sw $s0, 0x0($v0)
    lui $v1, %hi(D_80051B84)
    lw $v1, %lo(D_80051B84)($v1)
    lw $v0, 0x0($s1)
    lui $a0, 0x100
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051B5C)
    lw $v0, %lo(D_80051B5C)($v0)
    ori $a0, $a0, 0x201
    sw $a0, 0x0($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80042304 MDEC_out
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
    lui $v1, %hi(D_80051B8C)
    lw $v1, %lo(D_80051B8C)($v1)
    nop
    lw $v0, 0x0($v1)
    srl $s0, $s0, 5
    ori $v0, $v0, 0x88
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051B68)
    lw $v0, %lo(D_80051B68)($v0)
    sll $s0, $s0, 16
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80051B60)
    lw $v0, %lo(D_80051B60)($v0)
    ori $s0, $s0, 0x20
    sw $s1, 0x0($v0)
    lui $v0, %hi(D_80051B64)
    lw $v0, %lo(D_80051B64)($v0)
    lui $v1, 0x100
    sw $s0, 0x0($v0)
    lui $v0, %hi(D_80051B68)
    lw $v0, %lo(D_80051B68)($v0)
    ori $v1, $v1, 0x200
    sw $v1, 0x0($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80042394 MDEC_in_sync
.section .text.MDEC_in_sync, "ax", @progbits
.globl MDEC_in_sync
MDEC_in_sync:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(D_80051B88)
    lw $v1, %lo(D_80051B88)($v1)
    lui $v0, 0x10
    sw $ra, 0x18($sp)
    sw $v0, 0x10($sp)
    lw $v0, 0x0($v1)
    lui $v1, 0x2000
    and $v0, $v0, $v1
    beq $v0, $zero, .L8004241C
     addu $v0, $zero, $zero
    addiu $a0, $zero, -0x1
.L800423C4:
    lw $v0, 0x10($sp)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
    nop
    bne $v0, $a0, .L800423FC
     nop
    lui $a0, %hi(D_80010B2C)
    addiu $a0, $a0, %lo(D_80010B2C)
    jal func_800424C4
     nop
    j .L8004241C
     addiu $v0, $zero, -0x1
.L800423FC:
    lui $v0, %hi(D_80051B88)
    lw $v0, %lo(D_80051B88)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L800423C4
     addu $v0, $zero, $zero
.L8004241C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8004242C MDEC_out_sync
.section .text.MDEC_out_sync, "ax", @progbits
.globl MDEC_out_sync
MDEC_out_sync:
    addiu $sp, $sp, -0x20
    lui $v1, %hi(D_80051B68)
    lw $v1, %lo(D_80051B68)($v1)
    lui $v0, 0x10
    sw $ra, 0x18($sp)
    sw $v0, 0x10($sp)
    lw $v0, 0x0($v1)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L800424B4
     addu $v0, $zero, $zero
    addiu $a0, $zero, -0x1
.L8004245C:
    lw $v0, 0x10($sp)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x10($sp)
    lw $v0, 0x10($sp)
    nop
    bne $v0, $a0, .L80042494
     nop
    lui $a0, %hi(D_80010B3C)
    addiu $a0, $a0, %lo(D_80010B3C)
    jal func_800424C4
     nop
    j .L800424B4
     addiu $v0, $zero, -0x1
.L80042494:
    lui $v0, %hi(D_80051B68)
    lw $v0, %lo(D_80051B68)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $v1
    bne $v0, $zero, .L8004245C
     addu $v0, $zero, $zero
.L800424B4:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800424C4 func_800424C4
.section .text.func_800424C4, "ax", @progbits
.globl func_800424C4
func_800424C4:
    addiu $sp, $sp, -0x28
    addu $a1, $a0, $zero
    lui $a0, %hi(D_80010BAC)
    addiu $a0, $a0, %lo(D_80010BAC)
    sw $ra, 0x24($sp)
    jal printf
     sw $s0, 0x20($sp)
    lui $a0, %hi(D_80010B4C)
    addiu $a0, $a0, %lo(D_80010B4C)
    lui $v0, %hi(D_80051B88)
    lw $v0, %lo(D_80051B88)($v0)
    lui $v1, %hi(D_80051B5C)
    lw $v1, %lo(D_80051B5C)($v1)
    lw $s0, 0x0($v0)
    lw $a1, 0x0($v1)
    lui $v0, %hi(D_80051B68)
    lw $v0, %lo(D_80051B68)($v0)
    lui $v1, %hi(D_80051B54)
    lw $v1, %lo(D_80051B54)($v1)
    srl $a1, $a1, 24
    lw $a2, 0x0($v0)
    lui $v0, %hi(D_80051B60)
    lw $v0, %lo(D_80051B60)($v0)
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
    lui $v1, %hi(D_80051B88)
    lw $v1, %lo(D_80051B88)($v1)
    lui $v0, 0x8000
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80051B5C)
    lw $v0, %lo(D_80051B5C)($v0)
    nop
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80051B68)
    lw $v0, %lo(D_80051B68)($v0)
    nop
    sw $zero, 0x0($v0)
    addu $v0, $zero, $zero
    lui $v1, %hi(D_80051B68)
    lw $v1, %lo(D_80051B68)($v1)
    lui $a0, %hi(D_80051B88)
    lw $a0, %lo(D_80051B88)($a0)
    lw $v1, 0x0($v1)
    nop
    lui $v1, 0x6000
    sw $v1, 0x0($a0)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 800425FC DecDCTvlcSize
.section .text.DecDCTvlcSize, "ax", @progbits
.globl DecDCTvlcSize
DecDCTvlcSize:
    lui $t0, %hi(D_800425F8)
    addiu $t0, $t0, %lo(D_800425F8)
    addi $at, $a0, -0x1
    blez $at, .L8004261C
     lw $v0, 0x0($t0)
    sll $at, $a0, 1
    jr $ra
     sw $at, 0x0($t0)
.L8004261C:
    lui $at, 0xFF
    ori $at, $at, 0xFFFF
    jr $ra
     sw $at, 0x0($t0)

# @library main 8004262C DecDCTvlc
.section .text.DecDCTvlc, "ax", @progbits
.globl DecDCTvlc
DecDCTvlc:
    lui $t0, %hi(D_800425F8)
    addiu $t0, $t0, %lo(D_800425F8)
    lui $a2, %hi(D_80052390)
    addiu $a2, $a2, %lo(D_80052390)
    lui $a3, %hi(D_80062390)
    addiu $a3, $a3, %lo(D_80062390)
    bne $a0, $zero, .L80042684
     lw $t1, 0x0($t0)
    lui $t0, %hi(D_8004296C)
    addiu $t0, $t0, %lo(D_8004296C)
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
    bgez $zero, .L800427FC
     add $t6, $a1, $t1
.L80042684:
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
    bltz $t2, .L800426C4
     sll $t4, $t4, 10
    addi $t5, $zero, 0x1
.L800426C4:
    addi $a0, $a0, 0xC
    sll $v0, $v0, 16
    or $v0, $v0, $v1
    move $v1, $zero
    sh $t0, 0x0($a1)
    sh $t1, 0x2($a1)
    addi $a1, $a1, 0x2
.L800426E0:
    beq $t5, $zero, .L800427B8
     srl $t0, $v0, 22
    xori $at, $t0, 0x3FF
    beq $at, $zero, .L80042904
     addi $a1, $a1, 0x2
    addi $at, $t5, -0x3
    bltz $at, .L80042704
     addi $at, $a2, -0x400
    addi $at, $at, -0x400
.L80042704:
    srl $t0, $v0, 24
    sll $t0, $t0, 2
    add $t0, $t0, $at
    lhu $t1, 0x0($t0)
    lhu $t2, 0x2($t0)
    and $t0, $zero, $zero
    beq $t2, $zero, .L80042748
     sllv $v0, $v0, $t1
    addi $at, $zero, 0x20
    sub $at, $at, $t2
    srlv $t0, $v0, $at
    bltz $v0, .L80042744
     sllv $v0, $v0, $t2
    addi $t3, $zero, -0x1
    srlv $t3, $t3, $at
    sub $t0, $t0, $t3
.L80042744:
    add $v1, $v1, $t2
.L80042748:
    add $v1, $v1, $t1
    andi $at, $v1, 0x10
    beq $at, $zero, .L80042768
     andi $v1, $v1, 0xF
    lhu $t1, 0x0($a0)
    addi $a0, $a0, 0x2
    sllv $t1, $t1, $v1
    or $v0, $v0, $t1
.L80042768:
    addi $at, $t5, -0x2
    bgtz $at, .L80042790
     add $t1, $t9, $t0
    beq $at, $zero, .L80042788
     add $t1, $t8, $t0
    add $t1, $t7, $t0
    bgez $zero, .L80042794
     add $t7, $t7, $t0
.L80042788:
    bgez $zero, .L80042794
     add $t8, $t8, $t0
.L80042790:
    add $t9, $t9, $t0
.L80042794:
    sll $t1, $t1, 2
    andi $t1, $t1, 0x3FF
    or $t1, $t4, $t1
    addi $t5, $t5, 0x1
    addi $at, $t5, -0x7
    bne $at, $zero, .L800427F0
     sh $t1, 0x0($a1)
    bgez $zero, .L800427F0
     addi $t5, $t5, -0x6
.L800427B8:
    xori $at, $t0, 0x1FF
    beq $at, $zero, .L80042904
     addi $a1, $a1, 0x2
    sll $v0, $v0, 10
    addi $v1, $v1, 0xA
    andi $at, $v1, 0x10
    beq $at, $zero, .L800427E8
     andi $v1, $v1, 0xF
    lhu $t1, 0x0($a0)
    addi $a0, $a0, 0x2
    sllv $t1, $t1, $v1
    or $v0, $v0, $t1
.L800427E8:
    or $t0, $t4, $t0
    sh $t0, 0x0($a1)
.L800427F0:
    subu $at, $a1, $t6
    bgez $at, .L80042938
     addi $a1, $a1, 0x2
.L800427FC:
    srl $t0, $v0, 19
    sll $t0, $t0, 3
    add $t0, $t0, $a2
    lw $t1, 0x0($t0)
    nop
    bne $t1, $zero, .L80042858
     andi $at, $t1, 0xFF
    sll $v0, $v0, 8
    addi $v1, $v1, 0x8
    andi $at, $v1, 0x10
    beq $at, $zero, .L8004283C
     andi $v1, $v1, 0xF
    lhu $t0, 0x0($a0)
    addi $a0, $a0, 0x2
    sllv $t0, $t0, $v1
    or $v0, $v0, $t0
.L8004283C:
    srl $t0, $v0, 23
    sll $t0, $t0, 2
    add $t0, $t0, $a3
    lw $t1, 0x0($t0)
    add $t3, $zero, $zero
    bgez $zero, .L8004285C
     andi $at, $t1, 0xFF
.L80042858:
    lw $t3, 0x4($t0)
.L8004285C:
    sllv $v0, $v0, $at
    add $v1, $v1, $at
    andi $at, $v1, 0x10
    beq $at, $zero, .L80042880
     andi $v1, $v1, 0xF
    lhu $t0, 0x0($a0)
    addi $a0, $a0, 0x2
    sllv $t0, $t0, $v1
    or $v0, $v0, $t0
.L80042880:
    srl $t1, $t1, 16
    xori $at, $t1, 0x7C1F
    beq $at, $zero, .L800428E0
     xori $at, $t1, 0xFE00
    beq $at, $zero, .L800426E0
     sh $t1, 0x0($a1)
    beq $t3, $zero, .L800427FC
     addi $a1, $a1, 0x2
    andi $t2, $t3, 0xFFFF
    xori $at, $t2, 0x7C1F
    beq $at, $zero, .L800428E0
     xori $at, $t2, 0xFE00
    beq $at, $zero, .L800426E0
     sh $t2, 0x0($a1)
    srl $t2, $t3, 16
    beq $t2, $zero, .L800427FC
     addi $a1, $a1, 0x2
    xori $at, $t2, 0x7C1F
    beq $at, $zero, .L800428E0
     xori $at, $t2, 0xFE00
    beq $at, $zero, .L800426E0
     sh $t2, 0x0($a1)
    bgez $zero, .L800427FC
     addi $a1, $a1, 0x2
.L800428E0:
    srl $t0, $v0, 16
    sh $t0, 0x0($a1)
    addi $a1, $a1, 0x2
    lhu $t0, 0x0($a0)
    addi $a0, $a0, 0x2
    sll $v0, $v0, 16
    sllv $t0, $t0, $v1
    bgez $zero, .L800427FC
     or $v0, $v0, $t0
.L80042904:
    ori $t0, $zero, 0xFE00
    addi $v0, $zero, 0x40
.L8004290C:
    sh $t0, 0x0($a1)
    addi $a1, $a1, 0x2
    bne $v0, $zero, .L8004290C
     addi $v0, $v0, -0x1
    mfc0 $t1, $12
    nop
    lui $at, 0x2
    or $t1, $t1, $at
    mtc0 $t1, $12
    jr $ra
     add $v0, $zero, $zero
.L80042938:
    lui $t0, %hi(D_8004296C)
    addiu $t0, $t0, %lo(D_8004296C)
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

# @library main 80042990 InitHeap
.section .text.InitHeap, "ax", @progbits
.globl InitHeap
InitHeap:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x39

# @library main 800429A0 FlushCache
.section .text.FlushCache, "ax", @progbits
.globl FlushCache
FlushCache:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x44

# @library main 800429B4 func_800429B4
.section .text.func_800429B4, "ax", @progbits
.globl func_800429B4
func_800429B4:
    jr $t2
     addiu $t1, $zero, 0x70

# @library main 800429C0 _96_remove
.section .text._96_remove, "ax", @progbits
.globl _96_remove
_96_remove:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x72

# @library main 800429D0 SetMem
.section .text.SetMem, "ax", @progbits
.globl SetMem
SetMem:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x9F

# @library main 800429E4 func_800429E4
.section .text.func_800429E4, "ax", @progbits
.globl func_800429E4
func_800429E4:
    jr $t2
     addiu $t1, $zero, 0xA1

# @library main 800429F0 DeliverEvent
.section .text.DeliverEvent, "ax", @progbits
.globl DeliverEvent
DeliverEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x7

# @library main 80042A00 OpenEvent
.section .text.OpenEvent, "ax", @progbits
.globl OpenEvent
OpenEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x8

# @library main 80042A10 CloseEvent
.section .text.CloseEvent, "ax", @progbits
.globl CloseEvent
CloseEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x9

# @library main 80042A20 WaitEvent
.section .text.WaitEvent, "ax", @progbits
.globl WaitEvent
WaitEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0xA

# @library main 80042A34 func_80042A34
.section .text.func_80042A34, "ax", @progbits
.globl func_80042A34
func_80042A34:
    jr $t2
     addiu $t1, $zero, 0xB

# @library main 80042A40 EnableEvent
.section .text.EnableEvent, "ax", @progbits
.globl EnableEvent
EnableEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0xC

# @library main 80042A50 DisableEvent
.section .text.DisableEvent, "ax", @progbits
.globl DisableEvent
DisableEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0xD

# @library main 80042A60 InitPAD
.section .text.InitPAD, "ax", @progbits
.globl InitPAD
InitPAD:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x12

# @library main 80042A70 StartPAD
.section .text.StartPAD, "ax", @progbits
.globl StartPAD
StartPAD:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x13

# @library main 80042A80 StopPAD
.section .text.StopPAD, "ax", @progbits
.globl StopPAD
StopPAD:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x14

# @library main 80042A90 PAD_init
.section .text.PAD_init, "ax", @progbits
.globl PAD_init
PAD_init:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x15

# @library main 80042AA0 PAD_dr
.section .text.PAD_dr, "ax", @progbits
.globl PAD_dr
PAD_dr:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x16

# @library main 80042AB0 ReturnFromException
.section .text.ReturnFromException, "ax", @progbits
.globl ReturnFromException
ReturnFromException:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x17

# @library main 80042AC0 ResetEntryInt
.section .text.ResetEntryInt, "ax", @progbits
.globl ResetEntryInt
ResetEntryInt:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x18

# @library main 80042AD0 HookEntryInt
.section .text.HookEntryInt, "ax", @progbits
.globl HookEntryInt
HookEntryInt:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x19

# @library main 80042AE0 UnDeliverEvent
.section .text.UnDeliverEvent, "ax", @progbits
.globl UnDeliverEvent
UnDeliverEvent:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x20

# @library main 80042AF0 EnterCriticalSection
.section .text.EnterCriticalSection, "ax", @progbits
.globl EnterCriticalSection
EnterCriticalSection:
    addiu $a0, $zero, 0x1
    syscall
    jr $ra
     nop

# @library main 80042B00 ExitCriticalSection
.section .text.ExitCriticalSection, "ax", @progbits
.globl ExitCriticalSection
ExitCriticalSection:
    addiu $a0, $zero, 0x2
    syscall
    jr $ra
     nop

# @library main 80042B10 SetSp
.section .text.SetSp, "ax", @progbits
.globl SetSp
SetSp:
    addu $v0, $sp, $zero
    jr $ra
     addu $sp, $a0, $zero

# @library main 80042B24 func_80042B24
.section .text.func_80042B24, "ax", @progbits
.globl func_80042B24
func_80042B24:
    jr $t2
     addiu $t1, $zero, 0x32

# @library main 80042B34 func_80042B34
.section .text.func_80042B34, "ax", @progbits
.globl func_80042B34
func_80042B34:
    jr $t2
     addiu $t1, $zero, 0x34

# @library main 80042B44 func_80042B44
.section .text.func_80042B44, "ax", @progbits
.globl func_80042B44
func_80042B44:
    jr $t2
     addiu $t1, $zero, 0x35

# @library main 80042B54 func_80042B54
.section .text.func_80042B54, "ax", @progbits
.globl func_80042B54
func_80042B54:
    jr $t2
     addiu $t1, $zero, 0x36

# @library main 80042B64 func_80042B64
.section .text.func_80042B64, "ax", @progbits
.globl func_80042B64
func_80042B64:
    jr $t2
     addiu $t1, $zero, 0x41

# @library main 80042B74 func_80042B74
.section .text.func_80042B74, "ax", @progbits
.globl func_80042B74
func_80042B74:
    jr $t2
     addiu $t1, $zero, 0x42

# @library main 80042B84 func_80042B84
.section .text.func_80042B84, "ax", @progbits
.globl func_80042B84
func_80042B84:
    jr $t2
     addiu $t1, $zero, 0x43

# @library main 80042B94 func_80042B94
.section .text.func_80042B94, "ax", @progbits
.globl func_80042B94
func_80042B94:
    jr $t2
     addiu $t1, $zero, 0x45

# @library main 80042BA0 ChangeClearPAD
.section .text.ChangeClearPAD, "ax", @progbits
.globl ChangeClearPAD
ChangeClearPAD:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x5B

# @library main 80042BB0 ChangeClearRCnt
.section .text.ChangeClearRCnt, "ax", @progbits
.globl ChangeClearRCnt
ChangeClearRCnt:
    addiu $t2, $zero, 0xC0
    jr $t2
     addiu $t1, $zero, 0xA

# @library main 80042BC0 SetRCnt
.section .text.SetRCnt, "ax", @progbits
.globl SetRCnt
SetRCnt:
    andi $t0, $a0, 0xFFFF
    slti $v0, $t0, 0x3
    bne $v0, $zero, .L80042BD8
     ori $a3, $zero, 0x48
    j .L80042C58
     addu $v0, $zero, $zero
.L80042BD8:
    lui $v0, %hi(D_80062B94)
    lw $v0, %lo(D_80062B94)($v0)
    sll $v1, $t0, 4
    addu $v1, $v1, $v0
    sltiu $v0, $t0, 0x2
    sh $zero, 0x4($v1)
    sh $a1, 0x8($v1)
    beq $v0, $zero, .L80042C18
     andi $v0, $a2, 0x10
    beq $v0, $zero, .L80042C08
     andi $v0, $a2, 0x1
    ori $a3, $zero, 0x49
.L80042C08:
    bne $v0, $zero, .L80042C34
     andi $v0, $a2, 0x1000
    j .L80042C34
     ori $a3, $a3, 0x100
.L80042C18:
    ori $v0, $zero, 0x2
    bne $t0, $v0, .L80042C34
     andi $v0, $a2, 0x1000
    andi $v0, $a2, 0x1
    bne $v0, $zero, .L80042C34
     andi $v0, $a2, 0x1000
    ori $a3, $zero, 0x248
.L80042C34:
    beq $v0, $zero, .L80042C40
     sll $v1, $t0, 4
    ori $a3, $a3, 0x10
.L80042C40:
    ori $v0, $zero, 0x1
    lui $a0, %hi(D_80062B94)
    lw $a0, %lo(D_80062B94)($a0)
    nop
    addu $v1, $v1, $a0
    sh $a3, 0x4($v1)
.L80042C58:
    jr $ra
     nop

# @library main 80042C60 GetRCnt
.section .text.GetRCnt, "ax", @progbits
.globl GetRCnt
GetRCnt:
    andi $v1, $a0, 0xFFFF
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L80042C8C
     sll $v1, $v1, 4
    lui $v0, %hi(D_80062B94)
    lw $v0, %lo(D_80062B94)($v0)
    nop
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    j .L80042C90
     nop
.L80042C8C:
    addu $v0, $zero, $zero
.L80042C90:
    jr $ra
     nop

# @library main 80042C98 StartRCnt
.section .text.StartRCnt, "ax", @progbits
.globl StartRCnt
StartRCnt:
    andi $v0, $a0, 0xFFFF
    sll $a0, $v0, 2
    lui $a1, %hi(D_80062B90)
    lw $a1, %lo(D_80062B90)($a1)
    lui $at, %hi(D_80062B98)
    addu $at, $at, $a0
    lw $a0, %lo(D_80062B98)($at)
    lw $v1, 0x4($a1)
    slti $v0, $v0, 0x3
    or $v1, $v1, $a0
    sw $v1, 0x4($a1)
    jr $ra
     nop

# @library main 80042CCC StopRCnt
.section .text.StopRCnt, "ax", @progbits
.globl StopRCnt
StopRCnt:
    andi $a0, $a0, 0xFFFF
    sll $a0, $a0, 2
    lui $a1, %hi(D_80062B90)
    lw $a1, %lo(D_80062B90)($a1)
    lui $at, %hi(D_80062B98)
    addu $at, $at, $a0
    lw $v0, %lo(D_80062B98)($at)
    lw $v1, 0x4($a1)
    nor $v0, $zero, $v0
    and $v0, $v0, $v1
    sw $v0, 0x4($a1)
    jr $ra
     ori $v0, $zero, 0x1

# @library main 80042D00 ResetRCnt
.section .text.ResetRCnt, "ax", @progbits
.globl ResetRCnt
ResetRCnt:
    andi $v1, $a0, 0xFFFF
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L80042D2C
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_80062B94)
    lw $a0, %lo(D_80062B94)($a0)
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sh $zero, 0x0($v1)
    j .L80042D30
     nop
.L80042D2C:
    addu $v0, $zero, $zero
.L80042D30:
    jr $ra
     nop

# @library main 80042D38 exit
.section .text.exit, "ax", @progbits
.globl exit
exit:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x38

# @library main 80042D48 puts
.section .text.puts, "ax", @progbits
.globl puts
puts:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x3F

# @library main 80042D58 setjmp
.section .text.setjmp, "ax", @progbits
.globl setjmp
setjmp:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x13

# @library main 80042D68 strcmp
.section .text.strcmp, "ax", @progbits
.globl strcmp
strcmp:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x17

# @library main 80042D78 strncmp
.section .text.strncmp, "ax", @progbits
.globl strncmp
strncmp:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x18

# @library main 80042D8C func_80042D8C
.section .text.func_80042D8C, "ax", @progbits
.globl func_80042D8C
func_80042D8C:
    jr $t2
     addiu $t1, $zero, 0x27

# @library main 80042D98 memcpy
.section .text.memcpy, "ax", @progbits
.globl memcpy
memcpy:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x2A

# @library main 80042DAC func_80042DAC
.section .text.func_80042DAC, "ax", @progbits
.globl func_80042DAC
func_80042DAC:
    jr $t2
     addiu $t1, $zero, 0x2F

# @library main 80042DBC func_80042DBC
.section .text.func_80042DBC, "ax", @progbits
.globl func_80042DBC
func_80042DBC:
    jr $t2
     addiu $t1, $zero, 0x30

# @library main 80042DC8 printf
.section .text.printf, "ax", @progbits
.globl printf
printf:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x3F

# @library main 80042DD8 sprintf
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
    beq $a1, $zero, .L800435FC
     addu $s2, $zero, $zero
    ori $s6, $zero, 0x2D
    ori $s5, $zero, 0x2B
    ori $s4, $zero, 0x20
    ori $v0, $zero, 0x25
.L80042E38:
    bne $a1, $v0, .L8004353C
     addu $v0, $s3, $s2
    lui $a1, %hi(D_80062BA8)
    addiu $a1, $a1, %lo(D_80062BA8)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x210($sp)
    sw $v1, 0x214($sp)
    sw $a0, 0x218($sp)
    ori $a2, $zero, 0x23
    ori $v1, $zero, 0x30
.L80042E68:
    lw $a0, 0x24C($sp)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($a0)
    nop
    bne $a1, $s6, .L80042E9C
     nop
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x1
    j .L80042E68
     sw $v0, 0x210($sp)
.L80042E9C:
    bne $a1, $s5, .L80042EB8
     nop
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x2
    j .L80042E68
     sw $v0, 0x210($sp)
.L80042EB8:
    bne $a1, $s4, .L80042EC8
     nop
    j .L80042E68
     sb $a1, 0x211($sp)
.L80042EC8:
    bne $a1, $a2, .L80042EE4
     nop
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x4
    j .L80042E68
     sw $v0, 0x210($sp)
.L80042EE4:
    bne $a1, $v1, .L80042F00
     ori $v0, $zero, 0x2A
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x8
    j .L80042E68
     sw $v0, 0x210($sp)
.L80042F00:
    bne $a1, $v0, .L80042F8C
     addiu $v0, $a1, -0x30
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $v0, 0x0($v1)
    nop
    bgez $v0, .L80042F3C
     sw $v0, 0x214($sp)
    lw $v1, 0x210($sp)
    subu $v0, $zero, $v0
    sw $v0, 0x214($sp)
    ori $v1, $v1, 0x1
    sw $v1, 0x210($sp)
.L80042F3C:
    addiu $v0, $a0, 0x2
    sw $v0, 0x24C($sp)
    lbu $a1, 0x2($a0)
    j .L80042F98
     ori $v0, $zero, 0x2E
.L80042F50:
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
.L80042F8C:
    sltiu $v0, $v0, 0xA
    bne $v0, $zero, .L80042F50
     ori $v0, $zero, 0x2E
.L80042F98:
    bne $a1, $v0, .L80043058
     nop
    lw $a0, 0x24C($sp)
    nop
    addiu $v0, $a0, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($a0)
    ori $v0, $zero, 0x2A
    bne $a1, $v0, .L8004302C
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
    j .L80043038
     nop
.L80042FF0:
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
.L8004302C:
    sltiu $v0, $v0, 0xA
    bne $v0, $zero, .L80042FF0
     nop
.L80043038:
    lw $v0, 0x218($sp)
    nop
    bltz $v0, .L80043058
     nop
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x10
    sw $v0, 0x210($sp)
.L80043058:
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L80043078
     addiu $s1, $sp, 0x210
    addiu $v0, $zero, -0x9
    and $v0, $v1, $v0
    sw $v0, 0x210($sp)
.L80043078:
    addiu $v1, $a1, -0x4C
.L8004307C:
    sltiu $v0, $v1, 0x2D
    beq $v0, $zero, .L80043530
     sll $v0, $v1, 2
    lui $at, %hi(D_80010BE4)
    addu $at, $at, $v0
    lw $v0, %lo(D_80010BE4)($at)
    nop
    jr $v0
     nop
.L800430A0:
    lw $v0, 0x210($sp)
    j .L800430C4
     ori $v0, $v0, 0x20
.L800430AC:
    lw $v0, 0x210($sp)
    j .L800430C4
     ori $v0, $v0, 0x40
.L800430B8:
    lw $v0, 0x210($sp)
    nop
    ori $v0, $v0, 0x80
.L800430C4:
    sw $v0, 0x210($sp)
    lw $v1, 0x24C($sp)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($v1)
    j .L8004307C
     addiu $v1, $a1, -0x4C
.L800430E4:
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $a0, 0x0($v1)
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L80043110
     sll $v0, $a0, 16
    sra $a0, $v0, 16
.L80043110:
    bgez $a0, .L80043124
     andi $v0, $v1, 0x2
    subu $a0, $zero, $a0
    j .L80043160
     sb $s6, 0x211($sp)
.L80043124:
    beq $v0, $zero, .L80043160
     nop
    j .L80043160
     sb $s5, 0x211($sp)
.L80043134:
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $a0, 0x0($v1)
    lw $v0, 0x210($sp)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L80043160
     sb $zero, 0x211($sp)
    andi $a0, $a0, 0xFFFF
.L80043160:
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x10
    bne $v0, $zero, .L800431AC
     andi $v0, $v1, 0x8
    beq $v0, $zero, .L80043198
     nop
    lw $v1, 0x214($sp)
    lbu $v0, 0x211($sp)
    nop
    beq $v0, $zero, .L80043198
     sw $v1, 0x218($sp)
    addiu $v0, $v1, -0x1
    sw $v0, 0x218($sp)
.L80043198:
    lw $v0, 0x218($sp)
    nop
    bgtz $v0, .L800431AC
     ori $v0, $zero, 0x1
    sw $v0, 0x218($sp)
.L800431AC:
    beq $a0, $zero, .L800431F0
     addu $s0, $zero, $zero
    lui $a1, 0xCCCC
    ori $a1, $a1, 0xCCCD
.L800431BC:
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
    bne $a0, $zero, .L800431BC
     sb $v0, 0x0($s1)
.L800431F0:
    lw $v0, 0x218($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L80043228
     nop
    ori $v1, $zero, 0x30
    addiu $s1, $s1, -0x1
.L8004320C:
    sb $v1, 0x0($s1)
    lw $v0, 0x218($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L8004320C
     addiu $s1, $s1, -0x1
    addiu $s1, $s1, 0x1
.L80043228:
    lbu $v0, 0x211($sp)
    nop
    beq $v0, $zero, .L80043548
     nop
    addiu $s1, $s1, -0x1
    lbu $v0, 0x211($sp)
    addiu $s0, $s0, 0x1
    j .L80043548
     sb $v0, 0x0($s1)
.L8004324C:
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $a0, 0x0($v1)
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L80043278
     andi $v0, $v1, 0x10
    andi $a0, $a0, 0xFFFF
.L80043278:
    bne $v0, $zero, .L800432A8
     andi $v0, $v1, 0x8
    beq $v0, $zero, .L80043294
     nop
    lw $v0, 0x214($sp)
    nop
    sw $v0, 0x218($sp)
.L80043294:
    lw $v0, 0x218($sp)
    nop
    bgtz $v0, .L800432A8
     ori $v0, $zero, 0x1
    sw $v0, 0x218($sp)
.L800432A8:
    beq $a0, $zero, .L800432CC
     addu $s0, $zero, $zero
.L800432B0:
    addiu $s1, $s1, -0x1
    andi $v0, $a0, 0x7
    addiu $v0, $v0, 0x30
    sb $v0, 0x0($s1)
    srl $a0, $a0, 3
    bne $a0, $zero, .L800432B0
     addiu $s0, $s0, 0x1
.L800432CC:
    lw $v0, 0x210($sp)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80043304
     nop
    beq $s0, $zero, .L80043304
     ori $v0, $zero, 0x30
    lbu $v1, 0x0($s1)
    nop
    beq $v1, $v0, .L80043304
     ori $v0, $zero, 0x30
    addiu $s1, $s1, -0x1
    sb $v0, 0x0($s1)
    addiu $s0, $s0, 0x1
.L80043304:
    lw $v0, 0x218($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L80043548
     ori $v1, $zero, 0x30
    addiu $s1, $s1, -0x1
.L8004331C:
    sb $v1, 0x0($s1)
    lw $v0, 0x218($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L8004331C
     addiu $s1, $s1, -0x1
    j .L80043548
     addiu $s1, $s1, 0x1
.L8004333C:
    lw $v1, 0x210($sp)
    ori $v0, $zero, 0x8
    sw $v0, 0x218($sp)
    ori $v1, $v1, 0x50
    sw $v1, 0x210($sp)
.L80043350:
    lui $a3, %hi(D_80010BBC)
    addiu $a3, $a3, %lo(D_80010BBC)
    j .L80043368
     nop
.L80043360:
    lui $a3, %hi(D_80010BD0)
    addiu $a3, $a3, %lo(D_80010BD0)
.L80043368:
    lw $v1, 0x220($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x220($sp)
    lw $a0, 0x0($v1)
    lw $v1, 0x210($sp)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L80043394
     andi $v0, $v1, 0x10
    andi $a0, $a0, 0xFFFF
.L80043394:
    bne $v0, $zero, .L800433CC
     andi $v0, $v1, 0x8
    beq $v0, $zero, .L800433B8
     andi $v0, $v1, 0x4
    lw $a2, 0x214($sp)
    beq $v0, $zero, .L800433B8
     sw $a2, 0x218($sp)
    addiu $v0, $a2, -0x2
    sw $v0, 0x218($sp)
.L800433B8:
    lw $v0, 0x218($sp)
    nop
    bgtz $v0, .L800433CC
     ori $v0, $zero, 0x1
    sw $v0, 0x218($sp)
.L800433CC:
    beq $a0, $zero, .L800433F4
     addu $s0, $zero, $zero
.L800433D4:
    addiu $s1, $s1, -0x1
    andi $v0, $a0, 0xF
    srl $a0, $a0, 4
    addu $v0, $a3, $v0
    lbu $v0, 0x0($v0)
    addiu $s0, $s0, 0x1
    bne $a0, $zero, .L800433D4
     sb $v0, 0x0($s1)
.L800433F4:
    lw $v0, 0x218($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L8004342C
     nop
    ori $v1, $zero, 0x30
    addiu $s1, $s1, -0x1
.L80043410:
    sb $v1, 0x0($s1)
    lw $v0, 0x218($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L80043410
     addiu $s1, $s1, -0x1
    addiu $s1, $s1, 0x1
.L8004342C:
    lw $v0, 0x210($sp)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L80043548
     ori $v0, $zero, 0x30
    addiu $s1, $s1, -0x1
    sb $a1, 0x0($s1)
    addiu $s1, $s1, -0x1
    addiu $s0, $s0, 0x2
    j .L80043548
     sb $v0, 0x0($s1)
.L80043458:
    lw $v0, 0x220($sp)
    addiu $s1, $s1, -0x1
    addiu $v1, $v0, 0x4
    sw $v1, 0x220($sp)
    lbu $v0, 0x0($v0)
    ori $s0, $zero, 0x1
    j .L80043548
     sb $v0, 0x0($s1)
.L80043478:
    lw $v0, 0x220($sp)
    nop
    addiu $v1, $v0, 0x4
    sw $v1, 0x220($sp)
    lw $v1, 0x210($sp)
    lw $s1, 0x0($v0)
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L800434C4
     andi $v0, $v1, 0x10
    lbu $s0, 0x0($s1)
    beq $v0, $zero, .L80043548
     addiu $s1, $s1, 0x1
    lw $v1, 0x218($sp)
    nop
    slt $v0, $v1, $s0
    beq $v0, $zero, .L80043548
     nop
    j .L80043548
     addu $s0, $v1, $zero
.L800434C4:
    bne $v0, $zero, .L800434DC
     addu $a0, $s1, $zero
    jal strlen
     addu $a0, $s1, $zero
    j .L80043548
     addu $s0, $v0, $zero
.L800434DC:
    lw $a2, 0x218($sp)
    jal memchr
     addu $a1, $zero, $zero
    bne $v0, $zero, .L80043548
     subu $s0, $v0, $s1
    lw $s0, 0x218($sp)
    j .L80043548
     nop
.L800434FC:
    lw $v0, 0x220($sp)
    nop
    addiu $v1, $v0, 0x4
    sw $v1, 0x220($sp)
    lw $v1, 0x210($sp)
    lw $s1, 0x0($v0)
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L80043528
     nop
    j .L800435DC
     sh $s2, 0x0($s1)
.L80043528:
    j .L800435DC
     sw $s2, 0x0($s1)
.L80043530:
    ori $v0, $zero, 0x25
    bne $a1, $v0, .L800435FC
     addu $v0, $s3, $s2
.L8004353C:
    sb $a1, 0x0($v0)
    j .L800435DC
     addiu $s2, $s2, 0x1
.L80043548:
    lw $v0, 0x214($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L8004359C
     addu $a0, $s3, $s2
    lw $v0, 0x210($sp)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800435A0
     addu $a1, $s1, $zero
    addu $v1, $s2, $s3
.L80043574:
    sb $s4, 0x0($v1)
    addiu $v1, $v1, 0x1
    lw $v0, 0x214($sp)
    nop
    addiu $v0, $v0, -0x1
    sw $v0, 0x214($sp)
    slt $v0, $s0, $v0
    bne $v0, $zero, .L80043574
     addiu $s2, $s2, 0x1
    addu $a0, $s3, $s2
.L8004359C:
    addu $a1, $s1, $zero
.L800435A0:
    jal memmove
     addu $a2, $s0, $zero
    lw $v0, 0x214($sp)
    nop
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800435DC
     addu $s2, $s2, $s0
    addu $v1, $s2, $s3
.L800435C0:
    sb $s4, 0x0($v1)
    addiu $v1, $v1, 0x1
    lw $v0, 0x214($sp)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800435C0
     addiu $s2, $s2, 0x1
.L800435DC:
    lw $v1, 0x24C($sp)
    nop
    addiu $v0, $v1, 0x1
    sw $v0, 0x24C($sp)
    lbu $a1, 0x1($v1)
    nop
    bne $a1, $zero, .L80042E38
     ori $v0, $zero, 0x25
.L800435FC:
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
    .word .L800430B8
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043350
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L80043458
    .word .L800430E4
    .word .L80043530
    .word .L80043530
    .word .L80043530
    .word .L800430A0
    .word .L800430E4
    .word .L80043530
    .word .L80043530
    .word .L800430AC
    .word .L80043530
    .word .L800434FC
    .word .L8004324C
    .word .L8004333C
    .word .L80043530
    .word .L80043530
    .word .L80043478
    .word .L80043530
    .word .L80043134
    .word .L80043530
    .word .L80043530
    .word .L80043360

# @library main 80043634 strlen
.section .text.strlen, "ax", @progbits
.globl strlen
strlen:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x1B

# @library main 80043644 memchr
.section .text.memchr, "ax", @progbits
.globl memchr
memchr:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x2E

# @library main 80043654 memmove
.section .text.memmove, "ax", @progbits
.globl memmove
memmove:
    sltu $v0, $a0, $a1
    bne $v0, $zero, .L80043694
     addu $v0, $a2, $zero
    blez $v0, .L800436B8
     addiu $a2, $a2, -0x1
    addu $a3, $a2, $a0
    addu $a1, $a2, $a1
.L80043670:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, -0x1
    addu $v1, $a2, $zero
    addiu $a2, $a2, -0x1
    sb $v0, 0x0($a3)
    bgtz $v1, .L80043670
     addiu $a3, $a3, -0x1
    j .L800436B8
     nop
.L80043694:
    blez $v0, .L800436B8
     addiu $a2, $a2, -0x1
.L8004369C:
    lbu $v0, 0x0($a1)
    addiu $a1, $a1, 0x1
    addu $v1, $a2, $zero
    addiu $a2, $a2, -0x1
    sb $v0, 0x0($a0)
    bgtz $v1, .L8004369C
     addiu $a0, $a0, 0x1
.L800436B8:
    jr $ra
     addu $v0, $a0, $zero

# @library main 800436C0 LoadTPage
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
    beq $s0, $v0, .L80043750
     sh $s3, 0x12($sp)
    slti $v0, $s0, 0x2
    beq $v0, $zero, .L80043724
     nop
    beq $s0, $zero, .L80043738
     addiu $a0, $sp, 0x10
    j .L8004376C
     nop
.L80043724:
    ori $v0, $zero, 0x2
    beq $s0, $v0, .L80043764
     addiu $a0, $sp, 0x10
    j .L8004376C
     nop
.L80043738:
    bgez $v1, .L80043744
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3
.L80043744:
    sra $v0, $v0, 2
    j .L80043768
     sh $v0, 0x14($sp)
.L80043750:
    srl $v0, $v1, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    j .L80043768
     sh $v0, 0x14($sp)
.L80043764:
    sh $v1, 0x14($sp)
.L80043768:
    addiu $a0, $sp, 0x10
.L8004376C:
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

# @library main 800437AC LoadClut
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

# @library main 80043814 SetDefDrawEnv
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
    beq $v0, $v1, .L800438A4
     addu $v0, $s4, $zero
    jal GetGraphType
     nop
    addu $v0, $s4, $zero
.L800438A4:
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

# @library main 800438D4 SetDefDispEnv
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

# @library main 80043910 SetVideoMode
.section .text.SetVideoMode, "ax", @progbits
.globl SetVideoMode
SetVideoMode:
    lui $v0, %hi(D_80062BB4)
    lw $v0, %lo(D_80062BB4)($v0)
    lui $at, %hi(D_80062BB4)
    sw $a0, %lo(D_80062BB4)($at)
    jr $ra
     nop

# @library main 80043928 GetVideoMode
.section .text.GetVideoMode, "ax", @progbits
.globl GetVideoMode
GetVideoMode:
    lui $v0, %hi(D_80062BB4)
    lw $v0, %lo(D_80062BB4)($v0)
    jr $ra
     nop

# @library main 80043938 ResetGraph
.section .text.ResetGraph, "ax", @progbits
.globl ResetGraph
ResetGraph:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    andi $v0, $s1, 0x7
    sw $ra, 0x18($sp)
    bne $v0, $zero, .L80043A2C
     sw $s0, 0x10($sp)
    lui $a0, %hi(D_80010CCC)
    addiu $a0, $a0, %lo(D_80010CCC)
    lui $a1, %hi(D_80062BB8)
    addiu $a1, $a1, %lo(D_80062BB8)
    lui $s0, %hi(D_80062C00)
    addiu $s0, $s0, %lo(D_80062C00)
    jal printf
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    jal func_80046530
     ori $a2, $zero, 0x80
    jal ResetCallback
     nop
    lui $v0, 0xFF
    lui $a0, %hi(D_80062BF8)
    lw $a0, %lo(D_80062BF8)($a0)
    ori $v0, $v0, 0xFFFF
    jal GPU_cw
     and $a0, $a0, $v0
    jal _reset
     addu $a0, $s1, $zero
    addiu $a0, $s0, 0x10
    sb $v0, 0x0($s0)
    lbu $v0, 0x0($s0)
    ori $v1, $zero, 0x1
    lui $at, %hi(D_80062C01)
    sb $v1, %lo(D_80062C01)($at)
    sll $v0, $v0, 2
    lui $at, %hi(D_80062C80)
    addiu $at, $at, %lo(D_80062C80)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lbu $v0, 0x0($s0)
    addiu $a1, $zero, -0x1
    sll $v0, $v0, 2
    lui $at, %hi(D_80062C04)
    sh $v1, %lo(D_80062C04)($at)
    lui $at, %hi(D_80062C94)
    addiu $at, $at, %lo(D_80062C94)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80062C06)
    sh $v0, %lo(D_80062C06)($at)
    jal func_80046530
     ori $a2, $zero, 0x5C
    addiu $a0, $s0, 0x6C
    addiu $a1, $zero, -0x1
    jal func_80046530
     ori $a2, $zero, 0x14
    lbu $v0, 0x0($s0)
    j .L80043A7C
     nop
.L80043A2C:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043A60
     nop
    lui $a0, %hi(D_80010CEC)
    addiu $a0, $a0, %lo(D_80010CEC)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
.L80043A60:
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
    nop
    lw $v0, 0x34($v0)
    nop
    jalr $v0
     ori $a0, $zero, 0x1
.L80043A7C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043A94 SetGraphReverse
.section .text.SetGraphReverse, "ax", @progbits
.globl SetGraphReverse
SetGraphReverse:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_80062C03)
    addiu $s0, $s0, %lo(D_80062C03)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    lbu $s2, 0x0($s0)
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043AE4
     addu $s1, $a0, $zero
    lui $a0, %hi(D_80010D00)
    addiu $a0, $a0, %lo(D_80010D00)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
.L80043AE4:
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
    sb $s1, 0x0($s0)
    lw $v0, 0x28($v0)
    nop
    jalr $v0
     ori $a0, $zero, 0x8
    lbu $v1, 0x0($s0)
    nop
    beq $v1, $zero, .L80043B1C
     addu $a0, $v0, $zero
    lui $v0, 0x800
    j .L80043B20
     ori $v0, $v0, 0x80
.L80043B1C:
    lui $v0, 0x800
.L80043B20:
    or $a0, $a0, $v0
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
    nop
    lw $v0, 0x10($v0)
    nop
    jalr $v0
     nop
    lui $v1, %hi(D_80062C00)
    lbu $v1, %lo(D_80062C00)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L80043B8C
     addu $v0, $s2, $zero
    lui $a0, 0x2000
    lui $v0, %hi(D_80062C03)
    lbu $v0, %lo(D_80062C03)($v0)
    lui $v1, %hi(D_80062BF8)
    lw $v1, %lo(D_80062BF8)($v1)
    beq $v0, $zero, .L80043B78
     ori $a0, $a0, 0x504
    lui $a0, 0x2000
    ori $a0, $a0, 0x501
.L80043B78:
    lw $v0, 0x10($v1)
    nop
    jalr $v0
     nop
    addu $v0, $s2, $zero
.L80043B8C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043BA8 SetGraphDebug
.section .text.SetGraphDebug, "ax", @progbits
.globl SetGraphDebug
SetGraphDebug:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(D_80062C02)
    addiu $v1, $v1, %lo(D_80062C02)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $s0, 0x0($v1)
    sb $a0, 0x0($v1)
    andi $a0, $a0, 0xFF
    beq $a0, $zero, .L80043C00
     addu $v0, $s0, $zero
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    lbu $a1, 0x0($v1)
    lui $a2, %hi(D_80062C00)
    lbu $a2, %lo(D_80062C00)($a2)
    lui $a3, %hi(D_80062C03)
    lbu $a3, %lo(D_80062C03)($a3)
    lui $a0, %hi(D_80010D18)
    addiu $a0, $a0, %lo(D_80010D18)
    jalr $v0
     nop
    addu $v0, $s0, $zero
.L80043C00:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80043C14 SetGraphQueue
.section .text.SetGraphQueue, "ax", @progbits
.globl SetGraphQueue
SetGraphQueue:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_80062C01)
    addiu $s1, $s1, %lo(D_80062C01)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    lbu $s2, 0x0($s1)
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043C64
     addu $s0, $a0, $zero
    lui $a0, %hi(D_80010D44)
    addiu $a0, $a0, %lo(D_80010D44)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80043C64:
    lbu $v0, 0x0($s1)
    nop
    beq $s0, $v0, .L80043CA4
     addu $v0, $s2, $zero
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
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
.L80043CA4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043CC0 GetGraphType
.section .text.GetGraphType, "ax", @progbits
.globl GetGraphType
GetGraphType:
    lui $v0, %hi(D_80062C00)
    lbu $v0, %lo(D_80062C00)($v0)
    jr $ra
     nop

# @library main 80043CD0 GetGraphDebug
.section .text.GetGraphDebug, "ax", @progbits
.globl GetGraphDebug
GetGraphDebug:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    jr $ra
     nop

# @library main 80043CE0 DrawSyncCallback
.section .text.DrawSyncCallback, "ax", @progbits
.globl DrawSyncCallback
DrawSyncCallback:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043D18
     sw $ra, 0x14($sp)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    lui $a0, %hi(D_80010D58)
    addiu $a0, $a0, %lo(D_80010D58)
    jalr $v0
     addu $a1, $s0, $zero
.L80043D18:
    lui $v0, %hi(D_80062C0C)
    lw $v0, %lo(D_80062C0C)($v0)
    lui $at, %hi(D_80062C0C)
    sw $s0, %lo(D_80062C0C)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80043D3C SetDispMask
.section .text.SetDispMask, "ax", @progbits
.globl SetDispMask
SetDispMask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(D_80062C02)
    addiu $s1, $s1, %lo(D_80062C02)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x0($s1)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043D84
     addu $s0, $a0, $zero
    lui $a0, %hi(D_80010D74)
    addiu $a0, $a0, %lo(D_80010D74)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80043D84:
    bne $s0, $zero, .L80043D98
     addiu $a0, $s1, 0x6A
    addiu $a1, $zero, -0x1
    jal func_80046530
     ori $a2, $zero, 0x14
.L80043D98:
    lui $a0, 0x300
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
    beq $s0, $zero, .L80043DB0
     ori $a0, $a0, 0x1
    lui $a0, 0x300
.L80043DB0:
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

# @library main 80043DD8 DrawSync
.section .text.DrawSync, "ax", @progbits
.globl DrawSync
DrawSync:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80043E14
     sw $ra, 0x14($sp)
    lui $a0, %hi(D_80010D88)
    addiu $a0, $a0, %lo(D_80010D88)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80043E14:
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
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

# @library main 80043E44 checkRECT
.section .text.checkRECT, "ax", @progbits
.globl checkRECT
checkRECT:
    addiu $sp, $sp, -0x20
    addu $t0, $a0, $zero
    sw $s0, 0x18($sp)
    addu $s0, $a1, $zero
    lui $v1, %hi(D_80062C02)
    lbu $v1, %lo(D_80062C02)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L80043E7C
     sw $ra, 0x1C($sp)
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L80043F14
     nop
    j .L80043F58
     nop
.L80043E7C:
    lh $a1, 0x4($s0)
    lui $v1, %hi(D_80062C04)
    lh $v1, %lo(D_80062C04)($v1)
    nop
    slt $v0, $v1, $a1
    bne $v0, $zero, .L80043F04
     nop
    lh $a3, 0x0($s0)
    nop
    addu $v0, $a1, $a3
    slt $v0, $v1, $v0
    bne $v0, $zero, .L80043F04
     nop
    lh $v1, 0x2($s0)
    lui $a0, %hi(D_80062C06)
    lh $a0, %lo(D_80062C06)($a0)
    nop
    slt $v0, $a0, $v1
    bne $v0, $zero, .L80043F04
     nop
    lh $a2, 0x6($s0)
    nop
    addu $v0, $v1, $a2
    slt $v0, $a0, $v0
    bne $v0, $zero, .L80043F04
     nop
    blez $a1, .L80043F04
     nop
    bltz $a3, .L80043F04
     nop
    bltz $v1, .L80043F04
     nop
    bgtz $a2, .L80043F58
     nop
.L80043F04:
    lui $a0, %hi(D_80010D9C)
    addiu $a0, $a0, %lo(D_80010D9C)
    j .L80043F1C
     nop
.L80043F14:
    lui $a0, %hi(D_80010DBC)
    addiu $a0, $a0, %lo(D_80010DBC)
.L80043F1C:
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $t0, $zero
    lh $a1, 0x0($s0)
    lh $a2, 0x2($s0)
    lh $a3, 0x4($s0)
    lh $v0, 0x6($s0)
    lui $v1, %hi(D_80062BFC)
    lw $v1, %lo(D_80062BFC)($v1)
    lui $a0, %hi(D_80010DA8)
    addiu $a0, $a0, %lo(D_80010DA8)
    jalr $v1
     sw $v0, 0x10($sp)
.L80043F58:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80043F6C ClearImage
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
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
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

# @library main 80044000 LoadImage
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
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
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

# @library main 80044064 StoreImage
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
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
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

# @library main 800440C8 MoveImage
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
    beq $v0, $zero, .L80044170
     addiu $v0, $zero, -0x1
    lh $v0, 0x6($s0)
    nop
    bne $v0, $zero, .L80044120
     sll $v0, $s1, 16
    j .L80044170
     addiu $v0, $zero, -0x1
.L80044120:
    andi $v1, $s2, 0xFFFF
    or $v0, $v0, $v1
    lui $a1, %hi(D_80062CB0)
    addiu $a1, $a1, %lo(D_80062CB0)
    lw $a0, 0x0($s0)
    lui $v1, %hi(D_80062BF8)
    lw $v1, %lo(D_80062BF8)($v1)
    ori $a2, $zero, 0x14
    lui $at, %hi(D_80062CB4)
    sw $v0, %lo(D_80062CB4)($at)
    sw $a0, 0x0($a1)
    lw $v0, 0x4($s0)
    addu $a3, $zero, $zero
    lui $at, %hi(D_80062CB8)
    sw $v0, %lo(D_80062CB8)($at)
    lw $a0, 0x18($v1)
    lw $v0, 0x8($v1)
    nop
    jalr $v0
     addiu $a1, $a1, -0x8
.L80044170:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8004418C ClearOTag
.section .text.ClearOTag, "ax", @progbits
.globl ClearOTag
ClearOTag:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800441D0
     sw $ra, 0x18($sp)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    lui $a0, %hi(D_80010DF0)
    addiu $a0, $a0, %lo(D_80010DF0)
    addu $a1, $s0, $zero
    jalr $v0
     addu $a2, $s1, $zero
.L800441D0:
    addiu $s1, $s1, -0x1
    beq $s1, $zero, .L80044214
     lui $v1, 0xFF
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a2, 0xFF00
.L800441E8:
    addiu $s1, $s1, -0x1
    addiu $a0, $s0, 0x4
    sb $zero, 0x3($s0)
    lw $v0, 0x0($s0)
    and $v1, $a0, $a1
    and $v0, $v0, $a2
    or $v0, $v0, $v1
    sw $v0, 0x0($s0)
    bne $s1, $zero, .L800441E8
     addu $s0, $a0, $zero
    lui $v1, 0xFF
.L80044214:
    ori $v1, $v1, 0xFFFF
    lui $v0, %hi(D_80062CBC)
    addiu $v0, $v0, %lo(D_80062CBC)
    and $v0, $v0, $v1
    sw $v0, 0x0($s0)
    addu $v0, $s0, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80044244 ClearOTagR
.section .text.ClearOTagR, "ax", @progbits
.globl ClearOTagR
ClearOTagR:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L8004428C
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_80010E08)
    addiu $a0, $a0, %lo(D_80010E08)
    addu $a1, $s0, $zero
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a2, $s1, $zero
.L8004428C:
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
    addu $a0, $s0, $zero
    lw $v0, 0x2C($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    addu $v0, $s0, $zero
    lui $v1, %hi(D_80062CBC)
    addiu $v1, $v1, %lo(D_80062CBC)
    and $v1, $v1, $a0
    sw $v1, 0x0($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800442DC DrawPrim
.section .text.DrawPrim, "ax", @progbits
.globl DrawPrim
DrawPrim:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x3C($v0)
    lbu $s1, 0x3($s0)
    jalr $v0
     addu $a0, $zero, $zero
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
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

# @library main 8004433C DrawOTag
.section .text.DrawOTag, "ax", @progbits
.globl DrawOTag
DrawOTag:
    lui $v0, %hi(D_80062C02)
    lbu $v0, %lo(D_80062C02)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044378
     sw $ra, 0x14($sp)
    lui $a0, %hi(D_80010E20)
    addiu $a0, $a0, %lo(D_80010E20)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80044378:
    addu $a1, $s0, $zero
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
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

# @library main 800443B0 PutDrawEnv
.section .text.PutDrawEnv, "ax", @progbits
.globl PutDrawEnv
PutDrawEnv:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(D_80062C02)
    addiu $s2, $s2, %lo(D_80062C02)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lbu $v0, 0x0($s2)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800443FC
     addu $s1, $a0, $zero
    lui $a0, %hi(D_80010E34)
    addiu $a0, $a0, %lo(D_80010E34)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $s1, $zero
.L800443FC:
    addiu $s0, $s1, 0x1C
    addu $a0, $s0, $zero
    jal SetDrawEnv
     addu $a1, $s1, $zero
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    addu $a1, $s0, $zero
    ori $a2, $zero, 0x40
    lw $v0, 0x1C($s1)
    lui $v1, %hi(D_80062BF8)
    lw $v1, %lo(D_80062BF8)($v1)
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

# @library main 80044474 GetDrawEnv
.section .text.GetDrawEnv, "ax", @progbits
.globl GetDrawEnv
GetDrawEnv:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a1, %hi(D_80062C10)
    addiu $a1, $a1, %lo(D_80062C10)
    sw $ra, 0x14($sp)
    jal memcpy
     ori $a2, $zero, 0x5C
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800444AC PutDispEnv
.section .text.PutDispEnv, "ax", @progbits
.globl PutDispEnv
PutDispEnv:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $v0, %hi(D_80062C02)
    addiu $v0, $v0, %lo(D_80062C02)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    lbu $v0, 0x0($v0)
    nop
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044500
     lui $s2, 0x800
    lui $a0, %hi(D_80010E4C)
    addiu $a0, $a0, %lo(D_80010E4C)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    nop
    jalr $v0
     addu $a1, $s0, $zero
.L80044500:
    lui $v0, %hi(D_80062C00)
    lbu $v0, %lo(D_80062C00)($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L80044540
     nop
    jal get_dx
     addu $a0, $s0, $zero
    lhu $v1, 0x2($s0)
    andi $v0, $v0, 0xFFF
    andi $v1, $v1, 0xFFF
    sll $v1, $v1, 12
    or $v1, $v1, $v0
    j .L8004455C
     lui $v0, 0x500
.L80044540:
    lhu $v0, 0x2($s0)
    lhu $v1, 0x0($s0)
    andi $v0, $v0, 0x3FF
    sll $v0, $v0, 10
    andi $v1, $v1, 0x3FF
    or $v0, $v0, $v1
    lui $v1, 0x500
.L8004455C:
    or $a0, $v0, $v1
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
    nop
    lw $v0, 0x10($v0)
    nop
    jalr $v0
     nop
    lui $v1, %hi(D_80062C74)
    lw $v1, %lo(D_80062C74)($v1)
    lw $v0, 0x8($s0)
    nop
    bne $v1, $v0, .L800445AC
     nop
    lui $v1, %hi(D_80062C78)
    lw $v1, %lo(D_80062C78)($v1)
    lw $v0, 0xC($s0)
    nop
    beq $v1, $v0, .L80044768
     nop
.L800445AC:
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
    bne $v0, $zero, .L800445E0
     addiu $s1, $a0, 0x13
    addiu $s1, $a0, 0x10
.L800445E0:
    lh $v1, 0xC($s0)
    nop
    beq $v1, $zero, .L80044600
     sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    j .L80044604
     addu $a2, $a1, $v0
.L80044600:
    addiu $a2, $a1, 0xA00
.L80044604:
    lh $v0, 0xE($s0)
    nop
    bne $v0, $zero, .L80044618
     addu $s3, $s1, $v0
    addiu $s3, $s1, 0xF0
.L80044618:
    slti $v0, $a1, 0x1F4
    bne $v0, $zero, .L80044638
     ori $a0, $zero, 0x1F4
    addu $a0, $a1, $zero
    slti $v0, $a0, 0xCDB
    bne $v0, $zero, .L8004463C
     addu $a1, $a0, $zero
    ori $a0, $zero, 0xCDA
.L80044638:
    addu $a1, $a0, $zero
.L8004463C:
    addiu $v1, $a1, 0x50
    slt $v0, $a2, $v1
    bne $v0, $zero, .L80044658
     slti $v0, $a2, 0xCDB
    bne $v0, $zero, .L80044658
     addu $v1, $a2, $zero
    ori $v1, $zero, 0xCDA
.L80044658:
    bltz $s1, .L800446AC
     addu $a2, $v1, $zero
    lbu $v0, 0x12($s0)
    nop
    beq $v0, $zero, .L80044680
     slti $v0, $s1, 0x137
    beq $v0, $zero, .L8004468C
     nop
    j .L800446B0
     addu $a0, $s1, $zero
.L80044680:
    slti $v0, $s1, 0xFF
    bne $v0, $zero, .L800446A4
     nop
.L8004468C:
    lbu $v0, 0x12($s0)
    nop
    beq $v0, $zero, .L800446B0
     ori $a0, $zero, 0xFE
    j .L800446B0
     ori $a0, $zero, 0x136
.L800446A4:
    j .L800446B0
     addu $a0, $s1, $zero
.L800446AC:
    addu $a0, $zero, $zero
.L800446B0:
    addu $s1, $a0, $zero
    addiu $v1, $s1, 0x1
    slt $v0, $s3, $v1
    bne $v0, $zero, .L8004470C
     nop
    lbu $v0, 0x12($s0)
    nop
    beq $v0, $zero, .L800446E4
     slti $v0, $s3, 0x139
    beq $v0, $zero, .L800446F0
     nop
    j .L8004470C
     addu $v1, $s3, $zero
.L800446E4:
    slti $v0, $s3, 0x101
    bne $v0, $zero, .L80044708
     nop
.L800446F0:
    lbu $v0, 0x12($s0)
    nop
    beq $v0, $zero, .L8004470C
     ori $v1, $zero, 0x100
    j .L8004470C
     ori $v1, $zero, 0x138
.L80044708:
    addu $v1, $s3, $zero
.L8004470C:
    addu $s3, $v1, $zero
    andi $v0, $a2, 0xFFF
    sll $v0, $v0, 12
    andi $a0, $a1, 0xFFF
    lui $v1, 0x600
    lui $a1, %hi(D_80062BF8)
    lw $a1, %lo(D_80062BF8)($a1)
    or $a0, $a0, $v1
    lw $v1, 0x10($a1)
    nop
    jalr $v1
     or $a0, $v0, $a0
    andi $v0, $s3, 0x3FF
    sll $v0, $v0, 10
    andi $a0, $s1, 0x3FF
    lui $v1, 0x700
    lui $a1, %hi(D_80062BF8)
    lw $a1, %lo(D_80062BF8)($a1)
    or $a0, $a0, $v1
    lw $v1, 0x10($a1)
    nop
    jalr $v1
     or $a0, $v0, $a0
.L80044768:
    lui $v1, %hi(D_80062C7C)
    lw $v1, %lo(D_80062C7C)($v1)
    lw $v0, 0x10($s0)
    nop
    bne $v1, $v0, .L800447B0
     nop
    lui $v1, %hi(D_80062C6C)
    lw $v1, %lo(D_80062C6C)($v1)
    lw $v0, 0x0($s0)
    nop
    bne $v1, $v0, .L800447B0
     nop
    lui $v1, %hi(D_80062C70)
    lw $v1, %lo(D_80062C70)($v1)
    lw $v0, 0x4($s0)
    nop
    beq $v1, $v0, .L80044898
     nop
.L800447B0:
    jal GetVideoMode
     nop
    sb $v0, 0x12($s0)
    lbu $v1, 0x12($s0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800447D0
     nop
    ori $s2, $s2, 0x8
.L800447D0:
    lbu $v0, 0x11($s0)
    nop
    beq $v0, $zero, .L800447E4
     nop
    ori $s2, $s2, 0x10
.L800447E4:
    lbu $v0, 0x10($s0)
    nop
    beq $v0, $zero, .L800447F8
     nop
    ori $s2, $s2, 0x20
.L800447F8:
    lui $v0, %hi(D_80062C03)
    addiu $v0, $v0, %lo(D_80062C03)
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L80044814
     nop
    ori $s2, $s2, 0x80
.L80044814:
    lh $v1, 0x4($s0)
    nop
    slti $v0, $v1, 0x119
    bne $v0, $zero, .L8004485C
     slti $v0, $v1, 0x161
    beq $v0, $zero, .L80044838
     slti $v0, $v1, 0x191
    j .L8004485C
     ori $s2, $s2, 0x1
.L80044838:
    beq $v0, $zero, .L80044848
     slti $v0, $v1, 0x231
    j .L8004485C
     ori $s2, $s2, 0x40
.L80044848:
    beq $v0, $zero, .L80044858
     nop
    j .L8004485C
     ori $s2, $s2, 0x2
.L80044858:
    ori $s2, $s2, 0x3
.L8004485C:
    lbu $v0, 0x12($s0)
    lh $v1, 0x6($s0)
    bne $v0, $zero, .L80044870
     slti $v0, $v1, 0x121
    slti $v0, $v1, 0x101
.L80044870:
    bne $v0, $zero, .L8004487C
     nop
    ori $s2, $s2, 0x24
.L8004487C:
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
    nop
    lw $v0, 0x10($v0)
    nop
    jalr $v0
     addu $a0, $s2, $zero
.L80044898:
    lui $a0, %hi(D_80062C6C)
    addiu $a0, $a0, %lo(D_80062C6C)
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

# @library main 800448D0 GetDispEnv
.section .text.GetDispEnv, "ax", @progbits
.globl GetDispEnv
GetDispEnv:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a1, %hi(D_80062C6C)
    addiu $a1, $a1, %lo(D_80062C6C)
    sw $ra, 0x14($sp)
    jal memcpy
     ori $a2, $zero, 0x14
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80044908 GetODE
.section .text.GetODE, "ax", @progbits
.globl GetODE
GetODE:
    lui $v0, %hi(D_80062BF8)
    lw $v0, %lo(D_80062BF8)($v0)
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

# @library main 8004493C SetTexWindow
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

# @library main 80044978 SetDrawArea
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

# @library main 800449FC SetDrawOffset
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

# @library main 80044A40 SetPriority
.section .text.SetPriority, "ax", @progbits
.globl SetPriority
SetPriority:
    ori $v0, $zero, 0x2
    sb $v0, 0x3($a0)
    beq $a1, $zero, .L80044A54
     lui $v1, 0xE600
    ori $v1, $v1, 0x2
.L80044A54:
    sltu $v0, $zero, $a2
    or $v0, $v1, $v0
    sw $v0, 0x4($a0)
    jr $ra
     sw $zero, 0x8($a0)

# @library main 80044A68 SetDrawMode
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

# @library main 80044AC0 SetDrawEnv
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
    beq $v0, $zero, .L80044D44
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
    bltz $v1, .L80044BE0
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80062C04)
    addiu $v0, $v0, %lo(D_80062C04)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a0, $v0, -0x1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L80044BE0
     addu $v0, $v1, $zero
    addu $v1, $a0, $zero
    addu $v0, $v1, $zero
.L80044BE0:
    lh $v1, 0x16($sp)
    nop
    bltz $v1, .L80044C24
     sh $v0, 0x14($sp)
    lui $v0, %hi(D_80062C06)
    addiu $v0, $v0, %lo(D_80062C06)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a0, $v0, -0x1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L80044C28
     addu $v0, $v1, $zero
    addu $v1, $a0, $zero
    j .L80044C28
     addu $v0, $v1, $zero
.L80044C24:
    addu $v0, $zero, $zero
.L80044C28:
    lhu $v1, 0x10($sp)
    sh $v0, 0x16($sp)
    andi $v0, $v1, 0x3F
    bne $v0, $zero, .L80044C50
     sll $a2, $t0, 2
    lhu $v0, 0x14($sp)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L80044CEC
     sll $a1, $t0, 2
.L80044C50:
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
    j .L80044D44
     sh $v0, 0x12($sp)
.L80044CEC:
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
.L80044D44:
    addiu $v0, $t0, -0x1
    sb $v0, 0x3($s1)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80044D64 get_mode
.section .text.get_mode, "ax", @progbits
.globl get_mode
get_mode:
    lui $v0, %hi(D_80062C00)
    addiu $v0, $v0, %lo(D_80062C00)
    lbu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L80044DA0
     nop
    beq $a1, $zero, .L80044D90
     lui $v1, 0xE100
    ori $v1, $v1, 0x800
.L80044D90:
    beq $a0, $zero, .L80044DB8
     andi $v0, $a2, 0x27FF
    j .L80044DB8
     ori $v0, $v0, 0x1000
.L80044DA0:
    beq $a1, $zero, .L80044DAC
     lui $v1, 0xE100
    ori $v1, $v1, 0x200
.L80044DAC:
    beq $a0, $zero, .L80044DB8
     andi $v0, $a2, 0x9FF
    ori $v0, $v0, 0x400
.L80044DB8:
    jr $ra
     or $v0, $v1, $v0

# @library main 80044DC0 get_cs
.section .text.get_cs, "ax", @progbits
.globl get_cs
get_cs:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    bltz $a0, .L80044E00
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80062C04)
    addiu $v0, $v0, %lo(D_80062C04)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a2, $v0, -0x1
    slt $v0, $a2, $a0
    beq $v0, $zero, .L80044E00
     addu $v0, $a0, $zero
    addu $a0, $a2, $zero
    addu $v0, $a0, $zero
.L80044E00:
    addu $a0, $v0, $zero
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    bltz $v1, .L80044E44
     addu $a1, $zero, $zero
    lui $v0, %hi(D_80062C06)
    addiu $v0, $v0, %lo(D_80062C06)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a1, $v0, -0x1
    slt $v0, $a1, $v1
    beq $v0, $zero, .L80044E40
     nop
    addu $v1, $a1, $zero
.L80044E40:
    addu $a1, $v1, $zero
.L80044E44:
    lui $v0, %hi(D_80062C00)
    addiu $v0, $v0, %lo(D_80062C00)
    lbu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044E74
     andi $v1, $a1, 0xFFF
    andi $v1, $a1, 0x3FF
    sll $v1, $v1, 10
    j .L80044E7C
     andi $v0, $a0, 0x3FF
.L80044E74:
    sll $v1, $v1, 12
    andi $v0, $a0, 0xFFF
.L80044E7C:
    lui $a0, 0xE300
    or $v0, $v0, $a0
    jr $ra
     or $v0, $v1, $v0

# @library main 80044E8C get_ce
.section .text.get_ce, "ax", @progbits
.globl get_ce
get_ce:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    bltz $a0, .L80044ECC
     addu $v0, $zero, $zero
    lui $v0, %hi(D_80062C04)
    addiu $v0, $v0, %lo(D_80062C04)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a2, $v0, -0x1
    slt $v0, $a2, $a0
    beq $v0, $zero, .L80044ECC
     addu $v0, $a0, $zero
    addu $a0, $a2, $zero
    addu $v0, $a0, $zero
.L80044ECC:
    addu $a0, $v0, $zero
    sll $v0, $a1, 16
    sra $v1, $v0, 16
    bltz $v1, .L80044F10
     addu $a1, $zero, $zero
    lui $v0, %hi(D_80062C06)
    addiu $v0, $v0, %lo(D_80062C06)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a1, $v0, -0x1
    slt $v0, $a1, $v1
    beq $v0, $zero, .L80044F0C
     nop
    addu $v1, $a1, $zero
.L80044F0C:
    addu $a1, $v1, $zero
.L80044F10:
    lui $v0, %hi(D_80062C00)
    addiu $v0, $v0, %lo(D_80062C00)
    lbu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044F40
     andi $v1, $a1, 0xFFF
    andi $v1, $a1, 0x3FF
    sll $v1, $v1, 10
    j .L80044F48
     andi $v0, $a0, 0x3FF
.L80044F40:
    sll $v1, $v1, 12
    andi $v0, $a0, 0xFFF
.L80044F48:
    lui $a0, 0xE400
    or $v0, $v0, $a0
    jr $ra
     or $v0, $v1, $v0

# @library main 80044F58 get_ofs
.section .text.get_ofs, "ax", @progbits
.globl get_ofs
get_ofs:
    lui $v0, %hi(D_80062C00)
    addiu $v0, $v0, %lo(D_80062C00)
    lbu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80044F88
     andi $v1, $a1, 0xFFF
    andi $v1, $a1, 0x7FF
    sll $v1, $v1, 11
    j .L80044F90
     andi $v0, $a0, 0x7FF
.L80044F88:
    sll $v1, $v1, 12
    andi $v0, $a0, 0xFFF
.L80044F90:
    lui $a0, 0xE500
    or $v0, $v0, $a0
    jr $ra
     or $v0, $v1, $v0

# @library main 80044FA0 get_tw
.section .text.get_tw, "ax", @progbits
.globl get_tw
get_tw:
    bne $a0, $zero, .L80044FB0
     addiu $sp, $sp, -0x10
    j .L80045018
     addu $v0, $zero, $zero
.L80044FB0:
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
.L80045018:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @library main 80045024 get_dx
.section .text.get_dx, "ax", @progbits
.globl get_dx
get_dx:
    lui $v0, %hi(D_80062C00)
    addiu $v0, $v0, %lo(D_80062C00)
    lbu $v0, 0x0($v0)
    nop
    andi $v1, $v0, 0xFF
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L80045054
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L8004507C
     nop
    j .L800450D4
     nop
.L80045054:
    lui $v0, %hi(D_80062C03)
    lbu $v0, %lo(D_80062C03)($v0)
    nop
    beq $v0, $zero, .L800450D4
     ori $v0, $zero, 0x400
    lh $v1, 0x4($a0)
    lh $a0, 0x0($a0)
.L80045070:
    subu $v0, $v0, $v1
    j .L800450D8
     subu $v0, $v0, $a0
.L8004507C:
    lui $v0, %hi(D_80062C03)
    lbu $v0, %lo(D_80062C03)($v0)
    nop
    beq $v0, $zero, .L800450B4
     nop
    lhu $v0, 0x4($a0)
    lh $a0, 0x0($a0)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    j .L80045070
     ori $v0, $zero, 0x400
.L800450B4:
    lhu $v0, 0x0($a0)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v1, $v1, $v0
    j .L800450D8
     sra $v0, $v1, 1
.L800450D4:
    lh $v0, 0x0($a0)
.L800450D8:
    jr $ra
     nop

# @library main 800450E0 _status
.section .text._status, "ax", @progbits
.globl _status
_status:
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    lw $v0, 0x0($v0)
    jr $ra
     nop

# @library main 800450F8 _otc
.section .text._otc, "ax", @progbits
.globl _otc
_otc:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    lui $a1, %hi(D_80062CF0)
    lw $a1, %lo(D_80062CF0)($a1)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    lw $v0, 0x0($a1)
    lui $v1, 0x800
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    lui $v0, %hi(D_80062CEC)
    lw $v0, %lo(D_80062CEC)($v0)
    nop
    sw $zero, 0x0($v0)
    sll $v0, $s0, 2
    addiu $v0, $v0, -0x4
    lui $v1, %hi(D_80062CE4)
    lw $v1, %lo(D_80062CE4)($v1)
    addu $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lui $v0, %hi(D_80062CE8)
    lw $v0, %lo(D_80062CE8)($v0)
    lui $v1, 0x1100
    sw $s0, 0x0($v0)
    lui $v0, %hi(D_80062CEC)
    lw $v0, %lo(D_80062CEC)($v0)
    ori $v1, $v1, 0x2
    sw $v1, 0x0($v0)
    jal set_alarm
     nop
    lui $v0, %hi(D_80062CEC)
    lw $v0, %lo(D_80062CEC)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L800451C8
     addu $v0, $s0, $zero
    lui $s1, 0x100
.L80045198:
    jal get_alarm
     nop
    bne $v0, $zero, .L800451C8
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80062CEC)
    lw $v0, %lo(D_80062CEC)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s1
    bne $v0, $zero, .L80045198
     addu $v0, $s0, $zero
.L800451C8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 800451E0 _clr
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
    bltz $v1, .L80045238
     addu $t1, $a1, $zero
    lui $v0, %hi(D_80062C04)
    addiu $v0, $v0, %lo(D_80062C04)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a0, $v0, -0x1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L8004523C
     addu $v0, $v1, $zero
    addu $v1, $a0, $zero
    j .L8004523C
     addu $v0, $v1, $zero
.L80045238:
    addu $v0, $zero, $zero
.L8004523C:
    lh $v1, 0x6($t0)
    nop
    bltz $v1, .L8004527C
     sh $v0, 0x4($t0)
    lui $v0, %hi(D_80062C06)
    addiu $v0, $v0, %lo(D_80062C06)
    lhu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addiu $a0, $v0, -0x1
    slt $v0, $a0, $v1
    beq $v0, $zero, .L80045280
     nop
    j .L80045280
     addu $v1, $a0, $zero
.L8004527C:
    addu $v1, $zero, $zero
.L80045280:
    lhu $v0, 0x0($t0)
    nop
    andi $v0, $v0, 0x3F
    bne $v0, $zero, .L800452A8
     sh $v1, 0x6($t0)
    lhu $v0, 0x4($t0)
    nop
    andi $v0, $v0, 0x3F
    beq $v0, $zero, .L80045380
     lui $v0, 0x4FF
.L800452A8:
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0xE4FF
    ori $a1, $a1, 0xFFFF
    lui $a3, 0x3FF
    lui $a2, %hi(D_80070570)
    addiu $a2, $a2, %lo(D_80070570)
    and $v0, $a2, $a0
    lui $v1, 0x700
    or $v0, $v0, $v1
    lui $s0, 0xE300
    lui $s1, 0xE500
    lui $at, %hi(D_80070550)
    sw $v0, %lo(D_80070550)($at)
    lui $v0, 0xE600
    and $a0, $t1, $a0
    lui $at, %hi(D_80070560)
    sw $v0, %lo(D_80070560)($at)
    lui $v0, 0x6000
    or $a0, $a0, $v0
    lui $at, %hi(D_80070554)
    sw $s0, %lo(D_80070554)($at)
    lui $at, %hi(D_80070558)
    sw $a1, %lo(D_80070558)($at)
    lui $at, %hi(D_8007055C)
    sw $s1, %lo(D_8007055C)($at)
    lui $at, %hi(D_80070564)
    sw $a0, %lo(D_80070564)($at)
    lw $v0, 0x0($t0)
    ori $a3, $a3, 0xFFFF
    lui $at, %hi(D_80070568)
    sw $v0, %lo(D_80070568)($at)
    lw $v0, 0x4($t0)
    sw $a3, 0x0($a2)
    lui $at, %hi(D_8007056C)
    sw $v0, %lo(D_8007056C)($at)
    jal _param
     ori $a0, $zero, 0x3
    or $v0, $v0, $s0
    lui $at, %hi(D_80070574)
    sw $v0, %lo(D_80070574)($at)
    jal _param
     ori $a0, $zero, 0x4
    lui $v1, 0xE400
    or $v0, $v0, $v1
    lui $at, %hi(D_80070578)
    sw $v0, %lo(D_80070578)($at)
    jal _param
     ori $a0, $zero, 0x5
    or $v0, $v0, $s1
    lui $at, %hi(D_8007057C)
    sw $v0, %lo(D_8007057C)($at)
    j .L800453D4
     nop
.L80045380:
    ori $v0, $v0, 0xFFFF
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $at, %hi(D_80070550)
    sw $v0, %lo(D_80070550)($at)
    lui $v0, 0xE600
    and $v1, $t1, $v1
    lui $at, %hi(D_80070554)
    sw $v0, %lo(D_80070554)($at)
    lui $v0, 0x200
    or $v1, $v1, $v0
    lui $at, %hi(D_80070558)
    sw $v1, %lo(D_80070558)($at)
    lw $v0, 0x0($t0)
    nop
    lui $at, %hi(D_8007055C)
    sw $v0, %lo(D_8007055C)($at)
    lw $v0, 0x4($t0)
    nop
    lui $at, %hi(D_80070560)
    sw $v0, %lo(D_80070560)($at)
.L800453D4:
    lui $a0, %hi(D_80070550)
    addiu $a0, $a0, %lo(D_80070550)
    jal _cwc
     nop
    addu $v0, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80045400 _dws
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
    bltz $a0, .L8004546C
     addu $v1, $a0, $zero
    lui $a1, %hi(D_80062C04)
    addiu $a1, $a1, %lo(D_80062C04)
    lhu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a0
    beq $v0, $zero, .L80045470
     nop
    lhu $v1, 0x0($a1)
    j .L80045470
     nop
.L8004546C:
    addu $v1, $zero, $zero
.L80045470:
    lh $a1, 0x6($s1)
    sh $v1, 0x4($s1)
    bltz $a1, .L800454B0
     addu $v1, $a1, $zero
    lui $a2, %hi(D_80062C06)
    addiu $a2, $a2, %lo(D_80062C06)
    lhu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a1
    beq $v0, $zero, .L800454B4
     addu $a0, $v1, $zero
    lhu $a0, 0x0($a2)
    j .L800454B8
     sll $v0, $a0, 16
.L800454B0:
    addu $a0, $zero, $zero
.L800454B4:
    sll $v0, $a0, 16
.L800454B8:
    lh $v1, 0x4($s1)
    sra $v0, $v0, 16
    mult $v1, $v0
    sh $a0, 0x6($s1)
    mflo $v0
    addiu $v0, $v0, 0x1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a0, $v0, 1
    bgtz $a0, .L800454EC
     sra $s0, $v0, 5
    j .L8004562C
     addiu $v0, $zero, -0x1
.L800454EC:
    addu $v1, $s0, $zero
    sll $v0, $v1, 4
    subu $s0, $a0, $v0
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    addu $s4, $v1, $zero
    lw $v0, 0x0($v0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L8004554C
     lui $a0, 0xA000
    lui $s3, 0x400
.L8004551C:
    jal get_alarm
     nop
    bne $v0, $zero, .L8004562C
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s3
    beq $v0, $zero, .L8004551C
     lui $a0, 0xA000
.L8004554C:
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lui $v0, 0x400
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD0)
    lw $v1, %lo(D_80062CD0)($v1)
    lui $v0, 0x100
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062CD0)
    lw $v0, %lo(D_80062CD0)($v0)
    beq $s5, $zero, .L80045580
     nop
    lui $a0, 0xB000
.L80045580:
    sw $a0, 0x0($v0)
    lui $v1, %hi(D_80062CD0)
    lw $v1, %lo(D_80062CD0)($v1)
    lw $v0, 0x0($s1)
    nop
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD0)
    lw $v1, %lo(D_80062CD0)($v1)
    lw $v0, 0x4($s1)
    addiu $s0, $s0, -0x1
    sw $v0, 0x0($v1)
    addiu $v0, $zero, -0x1
    beq $s0, $v0, .L800455DC
     nop
    addiu $a0, $zero, -0x1
.L800455BC:
    lw $v1, 0x0($s2)
    addiu $s2, $s2, 0x4
    lui $v0, %hi(D_80062CD0)
    lw $v0, %lo(D_80062CD0)($v0)
    addiu $s0, $s0, -0x1
    sw $v1, 0x0($v0)
    bne $s0, $a0, .L800455BC
     nop
.L800455DC:
    beq $s4, $zero, .L80045628
     lui $v1, 0x400
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    ori $v1, $v1, 0x2
    sw $v1, 0x0($v0)
    lui $v0, %hi(D_80062CD8)
    lw $v0, %lo(D_80062CD8)($v0)
    lui $a0, 0x100
    sw $s2, 0x0($v0)
    sll $v0, $s4, 16
    lui $v1, %hi(D_80062CDC)
    lw $v1, %lo(D_80062CDC)($v1)
    ori $v0, $v0, 0x10
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    ori $a0, $a0, 0x201
    sw $a0, 0x0($v0)
.L80045628:
    addu $v0, $zero, $zero
.L8004562C:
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

# @library main 80045654 _drs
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
    bltz $a0, .L800456BC
     addu $v1, $a0, $zero
    lui $a1, %hi(D_80062C04)
    addiu $a1, $a1, %lo(D_80062C04)
    lhu $v0, 0x0($a1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a0
    beq $v0, $zero, .L800456C0
     nop
    lhu $v1, 0x0($a1)
    j .L800456C0
     nop
.L800456BC:
    addu $v1, $zero, $zero
.L800456C0:
    lh $a1, 0x6($s1)
    sh $v1, 0x4($s1)
    bltz $a1, .L80045700
     addu $v1, $a1, $zero
    lui $a2, %hi(D_80062C06)
    addiu $a2, $a2, %lo(D_80062C06)
    lhu $v0, 0x0($a2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a1
    beq $v0, $zero, .L80045704
     addu $a0, $v1, $zero
    lhu $a0, 0x0($a2)
    j .L80045708
     sll $v0, $a0, 16
.L80045700:
    addu $a0, $zero, $zero
.L80045704:
    sll $v0, $a0, 16
.L80045708:
    lh $v1, 0x4($s1)
    sra $v0, $v0, 16
    mult $v1, $v0
    sh $a0, 0x6($s1)
    mflo $v0
    addiu $v0, $v0, 0x1
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a0, $v0, 1
    bgtz $a0, .L8004573C
     sra $s0, $v0, 5
    j .L800458CC
     addiu $v0, $zero, -0x1
.L8004573C:
    addu $v1, $s0, $zero
    sll $v0, $v1, 4
    subu $s0, $a0, $v0
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    addu $s4, $v1, $zero
    lw $v0, 0x0($v0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L8004579C
     nop
    lui $s3, 0x400
.L8004576C:
    jal get_alarm
     nop
    bne $v0, $zero, .L800458CC
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s3
    beq $v0, $zero, .L8004576C
     nop
.L8004579C:
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lui $v0, 0x400
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD0)
    lw $v1, %lo(D_80062CD0)($v1)
    lui $v0, 0x100
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD0)
    lw $v1, %lo(D_80062CD0)($v1)
    lui $v0, 0xC000
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD0)
    lw $v1, %lo(D_80062CD0)($v1)
    lw $v0, 0x0($s1)
    nop
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD0)
    lw $v1, %lo(D_80062CD0)($v1)
    lw $v0, 0x4($s1)
    nop
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x800
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045848
     nop
    lui $s1, 0x800
.L80045818:
    jal get_alarm
     nop
    bne $v0, $zero, .L800458CC
     addiu $v0, $zero, -0x1
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s1
    beq $v0, $zero, .L80045818
     nop
.L80045848:
    addiu $s0, $s0, -0x1
    addiu $v0, $zero, -0x1
    beq $s0, $v0, .L8004587C
     nop
    addiu $v1, $zero, -0x1
.L8004585C:
    lui $v0, %hi(D_80062CD0)
    lw $v0, %lo(D_80062CD0)($v0)
    nop
    lw $v0, 0x0($v0)
    addiu $s0, $s0, -0x1
    sw $v0, 0x0($s2)
    bne $s0, $v1, .L8004585C
     addiu $s2, $s2, 0x4
.L8004587C:
    beq $s4, $zero, .L800458C8
     lui $v1, 0x400
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    ori $v1, $v1, 0x3
    sw $v1, 0x0($v0)
    lui $v0, %hi(D_80062CD8)
    lw $v0, %lo(D_80062CD8)($v0)
    lui $a0, 0x100
    sw $s2, 0x0($v0)
    sll $v0, $s4, 16
    lui $v1, %hi(D_80062CDC)
    lw $v1, %lo(D_80062CDC)($v1)
    ori $v0, $v0, 0x10
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    ori $a0, $a0, 0x200
    sw $a0, 0x0($v0)
.L800458C8:
    addu $v0, $zero, $zero
.L800458CC:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @library main 800458F0 _ctl
.section .text._ctl, "ax", @progbits
.globl _ctl
_ctl:
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    sw $a0, 0x0($v0)
    srl $v0, $a0, 24
    lui $at, %hi(D_80070590)
    addiu $at, $at, %lo(D_80070590)
    addu $at, $at, $v0
    sb $a0, 0x0($at)
    jr $ra
     nop

# @library main 8004591C _getctl
.section .text._getctl, "ax", @progbits
.globl _getctl
_getctl:
    lui $at, %hi(D_80070590)
    addiu $at, $at, %lo(D_80070590)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    jr $ra
     nop

# @library main 80045934 _cwb
.section .text._cwb, "ax", @progbits
.globl _cwb
_cwb:
    addiu $sp, $sp, -0x8
    addiu $a2, $a1, -0x1
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lui $v0, 0x400
    sw $v0, 0x0($v1)
    beq $a1, $zero, .L80045978
     addu $v0, $zero, $zero
    addiu $a1, $zero, -0x1
.L80045958:
    lw $v1, 0x0($a0)
    addiu $a0, $a0, 0x4
    lui $v0, %hi(D_80062CD0)
    lw $v0, %lo(D_80062CD0)($v0)
    addiu $a2, $a2, -0x1
    sw $v1, 0x0($v0)
    bne $a2, $a1, .L80045958
     addu $v0, $zero, $zero
.L80045978:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80045984 _cwc
.section .text._cwc, "ax", @progbits
.globl _cwc
_cwc:
    lui $v1, 0x400
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    ori $v1, $v1, 0x2
    sw $v1, 0x0($v0)
    lui $v0, %hi(D_80062CD8)
    lw $v0, %lo(D_80062CD8)($v0)
    nop
    sw $a0, 0x0($v0)
    lui $v0, %hi(D_80062CDC)
    lw $v0, %lo(D_80062CDC)($v0)
    lui $v1, 0x100
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    ori $v1, $v1, 0x401
    sw $v1, 0x0($v0)
    jr $ra
     nop

# @library main 800459D0 _param
.section .text._param, "ax", @progbits
.globl _param
_param:
    lui $v0, 0x1000
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    or $a0, $a0, $v0
    sw $a0, 0x0($v1)
    lui $v0, %hi(D_80062CD0)
    lw $v0, %lo(D_80062CD0)($v0)
    lui $v1, 0xFF
    lw $v0, 0x0($v0)
    ori $v1, $v1, 0xFFFF
    jr $ra
     and $v0, $v0, $v1

# @library main 80045A00 _addque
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

# @library main 80045A24 _addque2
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
    j .L80045A70
     nop
.L80045A58:
    jal get_alarm
     nop
    bne $v0, $zero, .L80045CF8
     addiu $v0, $zero, -0x1
    jal _exeque
     nop
.L80045A70:
    lui $v0, %hi(D_80062D04)
    lw $v0, %lo(D_80062D04)($v0)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3F
    beq $v0, $v1, .L80045A58
     nop
    jal SetIntrMask
     addu $a0, $zero, $zero
    lui $v1, %hi(D_80062C08)
    addiu $v1, $v1, %lo(D_80062C08)
    ori $a0, $zero, 0x1
    sw $a0, 0x0($v1)
    lui $v1, %hi(D_80062C01)
    lbu $v1, %lo(D_80062C01)($v1)
    lui $at, %hi(D_80062D0C)
    sw $v0, %lo(D_80062D0C)($at)
    beq $v1, $zero, .L80045B10
     lui $a0, 0x400
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    lui $v0, %hi(D_80062D08)
    lw $v0, %lo(D_80062D08)($v0)
    nop
    bne $v1, $v0, .L80045B70
     nop
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045B70
     nop
    lui $v0, %hi(D_80062C0C)
    lw $v0, %lo(D_80062C0C)($v0)
    nop
    bne $v0, $zero, .L80045B70
     nop
.L80045B10:
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
.L80045B18:
    nop
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a0
    beq $v0, $zero, .L80045B18
     nop
    addu $a0, $s0, $zero
    jalr $s3
     addu $a1, $s2, $zero
    lui $a0, %hi(D_80062D0C)
    lw $a0, %lo(D_80062D0C)($a0)
    lui $v0, %hi(D_80062CF4)
    addiu $v0, $v0, %lo(D_80062CF4)
    sw $s3, 0x0($v0)
    lui $at, %hi(D_80062CF8)
    sw $s0, %lo(D_80062CF8)($at)
    lui $at, %hi(D_80062CFC)
    sw $s2, %lo(D_80062CFC)($at)
    jal SetIntrMask
     nop
    j .L80045CF8
     addu $v0, $zero, $zero
.L80045B70:
    lui $a1, %hi(_exeque)
    addiu $a1, $a1, %lo(_exeque)
    jal DMACallback
     ori $a0, $zero, 0x2
    beq $s1, $zero, .L80045C34
     addu $a2, $zero, $zero
    lui $t0, %hi(D_8009AD4C)
    addiu $t0, $t0, %lo(D_8009AD4C)
    addu $a3, $s0, $zero
    addu $v0, $s1, $zero
.L80045B98:
    bgez $v0, .L80045BA4
     nop
    addiu $v0, $v0, 0x3
.L80045BA4:
    sra $v0, $v0, 2
    slt $v0, $a2, $v0
    beq $v0, $zero, .L80045BE8
     sll $a0, $a2, 2
    lw $a1, 0x0($a3)
    addiu $a3, $a3, 0x4
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    addiu $a2, $a2, 0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $t0
    addu $a0, $a0, $v0
    sw $a1, 0x0($a0)
    j .L80045B98
     addu $v0, $s1, $zero
.L80045BE8:
    lui $v0, %hi(D_80062D04)
    lw $v0, %lo(D_80062D04)($v0)
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 5
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $v1, %hi(D_8009AD4C)
    addiu $v1, $v1, %lo(D_8009AD4C)
    addu $v0, $v0, $v1
    lui $at, %hi(D_8009AD44)
    addiu $at, $at, %lo(D_8009AD44)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    j .L80045C5C
     nop
.L80045C34:
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009AD44)
    addiu $at, $at, %lo(D_8009AD44)
    addu $at, $at, $v0
    sw $s0, 0x0($at)
.L80045C5C:
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009AD48)
    addiu $at, $at, %lo(D_8009AD48)
    addu $at, $at, $v0
    sw $s2, 0x0($at)
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009AD40)
    addiu $at, $at, %lo(D_8009AD40)
    addu $at, $at, $v0
    sw $s3, 0x0($at)
    lui $v0, %hi(D_80062D04)
    lw $v0, %lo(D_80062D04)($v0)
    lui $a0, %hi(D_80062D0C)
    lw $a0, %lo(D_80062D0C)($a0)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3F
    lui $at, %hi(D_80062D04)
    sw $v0, %lo(D_80062D04)($at)
    jal SetIntrMask
     nop
    jal _exeque
     nop
    lui $v0, %hi(D_80062D04)
    lw $v0, %lo(D_80062D04)($v0)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    nop
    subu $v0, $v0, $v1
    andi $v0, $v0, 0x3F
.L80045CF8:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80045D18 _exeque
.section .text._exeque, "ax", @progbits
.globl _exeque
_exeque:
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($v0)
    lui $s0, 0x100
    and $v0, $v0, $s0
    bne $v0, $zero, .L80046018
     ori $v0, $zero, 0x1
    jal SetIntrMask
     addu $a0, $zero, $zero
    lui $a0, %hi(D_80062D04)
    lw $a0, %lo(D_80062D04)($a0)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    lui $at, %hi(D_80062D10)
    sw $v0, %lo(D_80062D10)($at)
    beq $a0, $v1, .L80045F6C
     nop
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    nop
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $s0
    bne $v0, $zero, .L80045F6C
     nop
    lui $s0, %hi(D_80062CF4)
    addiu $s0, $s0, %lo(D_80062CF4)
.L80045D90:
    lui $v0, %hi(D_80062D08)
    lw $v0, %lo(D_80062D08)($v0)
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3F
    bne $v0, $v1, .L80045DD0
     nop
    lui $v0, %hi(D_80062C0C)
    addiu $v0, $v0, %lo(D_80062C0C)
    lw $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80045DD0
     ori $a0, $zero, 0x2
    jal DMACallback
     addu $a1, $zero, $zero
.L80045DD0:
    lui $a0, %hi(D_80062CD4)
    lw $a0, %lo(D_80062CD4)($a0)
    nop
    lw $v0, 0x0($a0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045E08
     addu $v1, $a0, $zero
    lui $a0, 0x400
.L80045DF4:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a0
    beq $v0, $zero, .L80045DF4
     nop
.L80045E08:
    lui $a1, %hi(D_80062D08)
    lw $a1, %lo(D_80062D08)($a1)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_8009AD44)
    addiu $at, $at, %lo(D_8009AD44)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    lui $a1, %hi(D_80062D08)
    lw $a1, %lo(D_80062D08)($a1)
    sll $v1, $v1, 5
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009AD48)
    addiu $at, $at, %lo(D_8009AD48)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    lui $at, %hi(D_8009AD40)
    addiu $at, $at, %lo(D_8009AD40)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009AD40)
    addiu $at, $at, %lo(D_8009AD40)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x0($s0)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009AD44)
    addiu $at, $at, %lo(D_8009AD44)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x4($s0)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    lui $at, %hi(D_8009AD48)
    addiu $at, $at, %lo(D_8009AD48)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x8($s0)
    lui $v0, %hi(D_80062D08)
    lw $v0, %lo(D_80062D08)($v0)
    nop
    addiu $v0, $v0, 0x1
    andi $v0, $v0, 0x3F
    lui $at, %hi(D_80062D08)
    sw $v0, %lo(D_80062D08)($at)
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    lui $v0, %hi(D_80062D08)
    lw $v0, %lo(D_80062D08)($v0)
    nop
    beq $v1, $v0, .L80045F6C
     nop
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L80045D90
     nop
.L80045F6C:
    lui $a0, %hi(D_80062D10)
    lw $a0, %lo(D_80062D10)($a0)
    jal SetIntrMask
     nop
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    lui $v0, %hi(D_80062D08)
    lw $v0, %lo(D_80062D08)($v0)
    nop
    bne $v1, $v0, .L80045FFC
     nop
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    bne $v0, $zero, .L80045FFC
     nop
    lui $v1, %hi(D_80062C08)
    addiu $v1, $v1, %lo(D_80062C08)
    lw $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L80045FFC
     nop
    lui $v0, %hi(D_80062C0C)
    lw $v0, %lo(D_80062C0C)($v0)
    nop
    beq $v0, $zero, .L80045FFC
     nop
    sw $zero, 0x0($v1)
    lui $v0, %hi(D_80062C0C)
    lw $v0, %lo(D_80062C0C)($v0)
    nop
    jalr $v0
     nop
.L80045FFC:
    lui $v0, %hi(D_80062D04)
    lw $v0, %lo(D_80062D04)($v0)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    nop
    subu $v0, $v0, $v1
    andi $v0, $v0, 0x3F
.L80046018:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8004602C _reset
.section .text._reset, "ax", @progbits
.globl _reset
_reset:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal SetIntrMask
     addu $a0, $zero, $zero
    lui $at, %hi(D_80062D08)
    sw $zero, %lo(D_80062D08)($at)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    lui $at, %hi(D_80062D14)
    sw $v0, %lo(D_80062D14)($at)
    lui $at, %hi(D_80062D04)
    sw $v1, %lo(D_80062D04)($at)
    andi $v1, $s0, 0x7
    beq $v1, $zero, .L80046080
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L800460E4
     ori $v0, $zero, 0x401
    j .L80046130
     nop
.L80046080:
    lui $v1, %hi(D_80062CE0)
    lw $v1, %lo(D_80062CE0)($v1)
    ori $v0, $zero, 0x401
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CF0)
    lw $v1, %lo(D_80062CF0)($v1)
    lui $a0, %hi(D_80070590)
    addiu $a0, $a0, %lo(D_80070590)
    lw $v0, 0x0($v1)
    addu $a1, $zero, $zero
    ori $v0, $v0, 0x800
    sw $v0, 0x0($v1)
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    ori $a2, $zero, 0x100
    sw $zero, 0x0($v0)
    jal func_80046530
     nop
    lui $a0, %hi(D_8009AD40)
    addiu $a0, $a0, %lo(D_8009AD40)
    addu $a1, $zero, $zero
    jal func_80046530
     ori $a2, $zero, 0x1800
    j .L80046130
     nop
.L800460E4:
    lui $v1, %hi(D_80062CE0)
    lw $v1, %lo(D_80062CE0)($v1)
    nop
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CF0)
    lw $v1, %lo(D_80062CF0)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x800
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lui $v0, 0x200
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lui $v0, 0x100
    sw $v0, 0x0($v1)
.L80046130:
    lui $a0, %hi(D_80062D14)
    lw $a0, %lo(D_80062D14)($a0)
    jal SetIntrMask
     nop
    andi $v0, $s0, 0x7
    bne $v0, $zero, .L80046154
     addu $v0, $zero, $zero
    jal _version
     addu $a0, $s0, $zero
.L80046154:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80046168 _sync
.section .text._sync, "ax", @progbits
.globl _sync
_sync:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $a0, $zero, .L8004621C
     sw $s0, 0x10($sp)
    jal set_alarm
     nop
    j .L800461A0
     nop
.L80046188:
    jal _exeque
     nop
    jal get_alarm
     nop
    bne $v0, $zero, .L8004629C
     addiu $v0, $zero, -0x1
.L800461A0:
    lui $v1, %hi(D_80062D04)
    lw $v1, %lo(D_80062D04)($v1)
    lui $v0, %hi(D_80062D08)
    lw $v0, %lo(D_80062D08)($v0)
    nop
    beq $v1, $v0, .L800461D4
     nop
    j .L80046188
     nop
.L800461C4:
    jal get_alarm
     nop
    bne $v0, $zero, .L8004629C
     addiu $v0, $zero, -0x1
.L800461D4:
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    bne $v0, $zero, .L800461C4
     nop
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    beq $v0, $zero, .L800461C4
     addu $v0, $zero, $zero
    j .L8004629C
     nop
.L8004621C:
    lui $v0, %hi(D_80062D04)
    lw $v0, %lo(D_80062D04)($v0)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    nop
    subu $v0, $v0, $v1
    andi $s0, $v0, 0x3F
    beq $s0, $zero, .L80046248
     nop
    jal _exeque
     nop
.L80046248:
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    bne $v0, $zero, .L80046288
     nop
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    lw $v0, 0x0($v0)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L80046298
     nop
.L80046288:
    bne $s0, $zero, .L8004629C
     addu $v0, $s0, $zero
    j .L8004629C
     ori $v0, $zero, 0x1
.L80046298:
    addu $v0, $s0, $zero
.L8004629C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800462B0 set_alarm
.section .text.set_alarm, "ax", @progbits
.globl set_alarm
set_alarm:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal VSync
     addiu $a0, $zero, -0x1
    addiu $v0, $v0, 0xF0
    lui $at, %hi(D_80062D18)
    sw $v0, %lo(D_80062D18)($at)
    lui $at, %hi(D_80062D1C)
    sw $zero, %lo(D_80062D1C)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 800462E4 get_alarm
.section .text.get_alarm, "ax", @progbits
.globl get_alarm
get_alarm:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    jal VSync
     addiu $a0, $zero, -0x1
    lui $v1, %hi(D_80062D18)
    lw $v1, %lo(D_80062D18)($v1)
    nop
    slt $v1, $v1, $v0
    bne $v1, $zero, .L80046334
     nop
    lui $v1, %hi(D_80062D1C)
    lw $v1, %lo(D_80062D1C)($v1)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80062D1C)
    sw $v0, %lo(D_80062D1C)($at)
    lui $v0, 0xF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L8004643C
     nop
.L80046334:
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lui $a0, %hi(D_80010E64)
    addiu $a0, $a0, %lo(D_80010E64)
    lw $v0, 0x0($v1)
    lui $a1, %hi(D_80062D04)
    lw $a1, %lo(D_80062D04)($a1)
    lui $v0, %hi(D_80062CD8)
    lw $v0, %lo(D_80062CD8)($v0)
    lui $t0, %hi(D_80062D08)
    lw $t0, %lo(D_80062D08)($t0)
    lw $v0, 0x0($v0)
    subu $a1, $a1, $t0
    sw $v0, 0x10($sp)
    lui $v0, %hi(D_80062CE0)
    lw $v0, %lo(D_80062CE0)($v0)
    lw $a2, 0x0($v1)
    lw $a3, 0x0($v0)
    jal printf
     andi $a1, $a1, 0x3F
    lui $v0, %hi(D_80062CF4)
    addiu $v0, $v0, %lo(D_80062CF4)
    lw $a1, 0x0($v0)
    lui $a2, %hi(D_80062CF8)
    lw $a2, %lo(D_80062CF8)($a2)
    lui $a3, %hi(D_80062CFC)
    lw $a3, %lo(D_80062CFC)($a3)
    lui $a0, %hi(D_80010E98)
    addiu $a0, $a0, %lo(D_80010E98)
    jal printf
     nop
    jal SetIntrMask
     addu $a0, $zero, $zero
    lui $at, %hi(D_80062D08)
    sw $zero, %lo(D_80062D08)($at)
    lui $v1, %hi(D_80062D08)
    lw $v1, %lo(D_80062D08)($v1)
    lui $at, %hi(D_80062D14)
    sw $v0, %lo(D_80062D14)($at)
    lui $at, %hi(D_80062D04)
    sw $v1, %lo(D_80062D04)($at)
    lui $v1, %hi(D_80062CE0)
    lw $v1, %lo(D_80062CE0)($v1)
    ori $v0, $zero, 0x401
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CF0)
    lw $v1, %lo(D_80062CF0)($v1)
    nop
    lw $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x800
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lui $v0, 0x200
    sw $v0, 0x0($v1)
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lui $v0, 0x100
    sw $v0, 0x0($v1)
    lui $a0, %hi(D_80062D14)
    lw $a0, %lo(D_80062D14)($a0)
    jal SetIntrMask
     nop
    j .L80046440
     addiu $v0, $zero, -0x1
.L8004643C:
    addu $v0, $zero, $zero
.L80046440:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046450 _version
.section .text._version, "ax", @progbits
.globl _version
_version:
    lui $v1, 0x1000
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    ori $v1, $v1, 0x7
    sw $v1, 0x0($v0)
    lui $a1, %hi(D_80062CD0)
    lw $a1, %lo(D_80062CD0)($a1)
    lui $v1, 0xFF
    lw $v0, 0x0($a1)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800464FC
     lui $v1, 0xE100
    lui $v0, %hi(D_80062CD4)
    lw $v0, %lo(D_80062CD4)($v0)
    nop
    lw $v0, 0x0($v0)
    ori $v1, $v1, 0x1000
    andi $v0, $v0, 0x3FFF
    or $v0, $v0, $v1
    sw $v0, 0x0($a1)
    lui $v0, %hi(D_80062CD0)
    lw $v0, %lo(D_80062CD0)($v0)
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    lw $v0, 0x0($v0)
    nop
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0x1000
    bne $v0, $zero, .L800464DC
     andi $v0, $a0, 0x8
    j .L80046528
     addu $v0, $zero, $zero
.L800464DC:
    bne $v0, $zero, .L800464EC
     lui $v0, 0x2000
    j .L80046528
     ori $v0, $zero, 0x1
.L800464EC:
    ori $v0, $v0, 0x504
    sw $v0, 0x0($v1)
    j .L80046528
     ori $v0, $zero, 0x2
.L800464FC:
    andi $v0, $a0, 0x8
    beq $v0, $zero, .L80046524
     lui $a0, 0x900
    ori $a0, $a0, 0x1
    lui $v1, %hi(D_80062CD4)
    lw $v1, %lo(D_80062CD4)($v1)
    ori $v0, $zero, 0x4
    sw $a0, 0x0($v1)
    j .L80046528
     nop
.L80046524:
    ori $v0, $zero, 0x3
.L80046528:
    jr $ra
     nop

# @library main 80046530 func_80046530
.section .text.func_80046530, "ax", @progbits
.globl func_80046530
func_80046530:
    addiu $sp, $sp, -0x8
    beq $a2, $zero, .L80046550
     addiu $v0, $a2, -0x1
    addiu $v1, $zero, -0x1
.L80046540:
    sb $a1, 0x0($a0)
    addiu $v0, $v0, -0x1
    bne $v0, $v1, .L80046540
     addiu $a0, $a0, 0x1
.L80046550:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 8004655C GPU_cw
.section .text.GPU_cw, "ax", @progbits
.globl GPU_cw
GPU_cw:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x49

# @library main 8004656C GetTPage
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
    beq $v0, $v1, .L800465B8
     andi $v1, $s0, 0x3
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800465E0
     andi $v1, $s0, 0x3
.L800465B8:
    sll $v1, $v1, 9
    andi $v0, $s2, 0x3
    sll $v0, $v0, 7
    or $v1, $v1, $v0
    andi $v0, $s1, 0x300
    sra $v0, $v0, 3
    or $v1, $v1, $v0
    andi $v0, $s3, 0x3FF
    j .L80046610
     sra $v0, $v0, 6
.L800465E0:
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
.L80046610:
    or $v0, $v1, $v0
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @library main 80046634 GetClut
.section .text.GetClut, "ax", @progbits
.globl GetClut
GetClut:
    sll $v0, $a1, 6
    sra $a0, $a0, 4
    andi $a0, $a0, 0x3F
    or $v0, $v0, $a0
    jr $ra
     andi $v0, $v0, 0xFFFF

# @library main 8004664C DumpTPage
.section .text.DumpTPage, "ax", @progbits
.globl DumpTPage
DumpTPage:
    addiu $sp, $sp, -0x20
    sw $s0, 0x18($sp)
    sw $ra, 0x1C($sp)
    jal GetGraphType
     addu $s0, $a0, $zero
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L80046680
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800466C4
     andi $v0, $s0, 0xFFFF
.L80046680:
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
    lui $v1, %hi(D_80062BFC)
    lw $v1, %lo(D_80062BFC)($v1)
    andi $v0, $v0, 0x300
    jalr $v1
     sw $v0, 0x10($sp)
    j .L80046708
     nop
.L800466C4:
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
    lui $t0, %hi(D_80062BFC)
    lw $t0, %lo(D_80062BFC)($t0)
    addu $v1, $v1, $v0
    jalr $t0
     sw $v1, 0x10($sp)
.L80046708:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 8004671C DumpClut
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
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    sw $ra, 0x10($sp)
    jalr $v0
     srl $a2, $a2, 6
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 8004675C NextPrim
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

# @library main 80046778 IsEndPrim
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

# @library main 80046794 AddPrim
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

# @library main 800467D0 AddPrims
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

# @library main 8004680C CatPrim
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

# @library main 80046830 TermPrim
.section .text.TermPrim, "ax", @progbits
.globl TermPrim
TermPrim:
    lui $v1, 0xFF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    or $v0, $v0, $v1
    jr $ra
     sw $v0, 0x0($a0)

# @library main 80046848 SetSemiTrans
.section .text.SetSemiTrans, "ax", @progbits
.globl SetSemiTrans
SetSemiTrans:
    beq $a1, $zero, .L8004685C
     nop
    lbu $v0, 0x7($a0)
    j .L80046868
     ori $v0, $v0, 0x2
.L8004685C:
    lbu $v0, 0x7($a0)
    nop
    andi $v0, $v0, 0xFD
.L80046868:
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046870 SetShadeTex
.section .text.SetShadeTex, "ax", @progbits
.globl SetShadeTex
SetShadeTex:
    beq $a1, $zero, .L80046884
     nop
    lbu $v0, 0x7($a0)
    j .L80046890
     ori $v0, $v0, 0x1
.L80046884:
    lbu $v0, 0x7($a0)
    nop
    andi $v0, $v0, 0xFE
.L80046890:
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046898 SetPolyF3
.section .text.SetPolyF3, "ax", @progbits
.globl SetPolyF3
SetPolyF3:
    ori $v0, $zero, 0x4
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x20
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800468AC SetPolyFT3
.section .text.SetPolyFT3, "ax", @progbits
.globl SetPolyFT3
SetPolyFT3:
    ori $v0, $zero, 0x7
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x24
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800468C0 SetPolyG3
.section .text.SetPolyG3, "ax", @progbits
.globl SetPolyG3
SetPolyG3:
    ori $v0, $zero, 0x6
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x30
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800468D4 SetPolyGT3
.section .text.SetPolyGT3, "ax", @progbits
.globl SetPolyGT3
SetPolyGT3:
    ori $v0, $zero, 0x9
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x34
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800468E8 SetPolyF4
.section .text.SetPolyF4, "ax", @progbits
.globl SetPolyF4
SetPolyF4:
    ori $v0, $zero, 0x5
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x28
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800468FC SetPolyFT4
.section .text.SetPolyFT4, "ax", @progbits
.globl SetPolyFT4
SetPolyFT4:
    ori $v0, $zero, 0x9
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x2C
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046910 SetPolyG4
.section .text.SetPolyG4, "ax", @progbits
.globl SetPolyG4
SetPolyG4:
    ori $v0, $zero, 0x8
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x38
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046924 SetPolyGT4
.section .text.SetPolyGT4, "ax", @progbits
.globl SetPolyGT4
SetPolyGT4:
    ori $v0, $zero, 0xC
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x3C
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046938 SetSprt8
.section .text.SetSprt8, "ax", @progbits
.globl SetSprt8
SetSprt8:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x74
    jr $ra
     sb $v0, 0x7($a0)

# @library main 8004694C SetSprt16
.section .text.SetSprt16, "ax", @progbits
.globl SetSprt16
SetSprt16:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x7C
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046960 SetSprt
.section .text.SetSprt, "ax", @progbits
.globl SetSprt
SetSprt:
    ori $v0, $zero, 0x4
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x64
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046974 SetTile1
.section .text.SetTile1, "ax", @progbits
.globl SetTile1
SetTile1:
    ori $v0, $zero, 0x2
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x68
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046988 SetTile8
.section .text.SetTile8, "ax", @progbits
.globl SetTile8
SetTile8:
    ori $v0, $zero, 0x2
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x70
    jr $ra
     sb $v0, 0x7($a0)

# @library main 8004699C SetTile16
.section .text.SetTile16, "ax", @progbits
.globl SetTile16
SetTile16:
    ori $v0, $zero, 0x2
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x78
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800469B0 SetTile
.section .text.SetTile, "ax", @progbits
.globl SetTile
SetTile:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x60
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800469C4 SetLineF2
.section .text.SetLineF2, "ax", @progbits
.globl SetLineF2
SetLineF2:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x40
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800469D8 SetLineG2
.section .text.SetLineG2, "ax", @progbits
.globl SetLineG2
SetLineG2:
    ori $v0, $zero, 0x4
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x50
    jr $ra
     sb $v0, 0x7($a0)

# @library main 800469EC SetLineF3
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

# @library main 80046A0C SetLineG3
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

# @library main 80046A2C SetLineF4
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

# @library main 80046A4C SetLineG4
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

# @library main 80046A6C SetBlockFill
.section .text.SetBlockFill, "ax", @progbits
.globl SetBlockFill
SetBlockFill:
    ori $v0, $zero, 0x3
    sb $v0, 0x3($a0)
    ori $v0, $zero, 0x2
    jr $ra
     sb $v0, 0x7($a0)

# @library main 80046A80 SetPictureMove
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

# @library main 80046A9C MargePrim
.section .text.MargePrim, "ax", @progbits
.globl MargePrim
MargePrim:
    lbu $v0, 0x3($a0)
    lbu $v1, 0x3($a1)
    nop
    addu $v0, $v0, $v1
    addiu $v1, $v0, 0x1
    slti $v0, $v1, 0x21
    beq $v0, $zero, .L80046AC4
     addu $v0, $zero, $zero
    j .L80046AC8
     sb $v1, 0x3($a0)
.L80046AC4:
    addiu $v0, $zero, -0x1
.L80046AC8:
    jr $ra
     nop

# @library main 80046AD0 DumpDrawEnv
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
    lui $v1, %hi(D_80062BFC)
    lw $v1, %lo(D_80062BFC)($v1)
    lui $a0, %hi(D_80010ED8)
    addiu $a0, $a0, %lo(D_80010ED8)
    jalr $v1
     sw $v0, 0x10($sp)
    lh $a1, 0x8($s0)
    lh $a2, 0xA($s0)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    lui $a0, %hi(D_80010EF0)
    addiu $a0, $a0, %lo(D_80010EF0)
    jalr $v0
     nop
    lh $a1, 0xC($s0)
    lh $a2, 0xE($s0)
    lh $a3, 0x10($s0)
    lh $v0, 0x12($s0)
    lui $v1, %hi(D_80062BFC)
    lw $v1, %lo(D_80062BFC)($v1)
    lui $a0, %hi(D_80010F00)
    addiu $a0, $a0, %lo(D_80010F00)
    jalr $v1
     sw $v0, 0x10($sp)
    lbu $a1, 0x16($s0)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    lui $a0, %hi(D_80010F18)
    addiu $a0, $a0, %lo(D_80010F18)
    jalr $v0
     nop
    lbu $a1, 0x17($s0)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    lui $a0, %hi(D_80010F24)
    addiu $a0, $a0, %lo(D_80010F24)
    jalr $v0
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L80046BB0
     nop
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80046BF4
     nop
.L80046BB0:
    lui $a0, %hi(D_80010EB0)
    addiu $a0, $a0, %lo(D_80010EB0)
    lhu $v0, 0x14($s0)
    lui $v1, %hi(D_80062BFC)
    lw $v1, %lo(D_80062BFC)($v1)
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
    j .L80046C3C
     nop
.L80046BF4:
    lui $a0, %hi(D_80010EB0)
    addiu $a0, $a0, %lo(D_80010EB0)
    lhu $v0, 0x14($s0)
    lui $t0, %hi(D_80062BFC)
    lw $t0, %lo(D_80062BFC)($t0)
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
.L80046C3C:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046C50 DumpDispEnv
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
    lui $v1, %hi(D_80062BFC)
    lw $v1, %lo(D_80062BFC)($v1)
    lui $a0, %hi(D_80010F30)
    addiu $a0, $a0, %lo(D_80010F30)
    jalr $v1
     sw $v0, 0x10($sp)
    lh $a1, 0x8($s0)
    lh $a2, 0xA($s0)
    lh $a3, 0xC($s0)
    lh $v0, 0xE($s0)
    lui $v1, %hi(D_80062BFC)
    lw $v1, %lo(D_80062BFC)($v1)
    lui $a0, %hi(D_80010F4C)
    addiu $a0, $a0, %lo(D_80010F4C)
    jalr $v1
     sw $v0, 0x10($sp)
    lbu $a1, 0x10($s0)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    lui $a0, %hi(D_80010F68)
    addiu $a0, $a0, %lo(D_80010F68)
    jalr $v0
     nop
    lbu $a1, 0x11($s0)
    lui $v0, %hi(D_80062BFC)
    lw $v0, %lo(D_80062BFC)($v0)
    lui $a0, %hi(D_80010F74)
    addiu $a0, $a0, %lo(D_80010F74)
    jalr $v0
     nop
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046CFC OpenTIM
.section .text.OpenTIM, "ax", @progbits
.globl OpenTIM
OpenTIM:
    lui $at, %hi(D_80070690)
    sw $a0, %lo(D_80070690)($at)
    jr $ra
     addu $v0, $zero, $zero

# @library main 80046D0C ReadTIM
.section .text.ReadTIM, "ax", @progbits
.globl ReadTIM
ReadTIM:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(D_80070690)
    lw $a0, %lo(D_80070690)($a0)
    sw $ra, 0x14($sp)
    jal func_80047060
     addu $a1, $s0, $zero
    addu $v1, $v0, $zero
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L80046D5C
     sll $v1, $v1, 2
    lui $a0, %hi(D_80070690)
    lw $a0, %lo(D_80070690)($a0)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80070690)
    sw $v1, %lo(D_80070690)($at)
    j .L80046D60
     addu $v0, $s0, $zero
.L80046D5C:
    addu $v0, $zero, $zero
.L80046D60:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80046D74 OpenTMD
.section .text.OpenTMD, "ax", @progbits
.globl OpenTMD
OpenTMD:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(D_80070698)
    addiu $v0, $v0, %lo(D_80070698)
    lui $a2, %hi(D_8007069C)
    addiu $a2, $a2, %lo(D_8007069C)
    lui $a3, %hi(D_80070694)
    addiu $a3, $a3, %lo(D_80070694)
    sw $ra, 0x18($sp)
    jal func_80047180
     sw $v0, 0x10($sp)
    lui $at, %hi(D_800706A0)
    sw $v0, %lo(D_800706A0)($at)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80046DB4 ReadTMD
.section .text.ReadTMD, "ax", @progbits
.globl ReadTMD
ReadTMD:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(D_8007069C)
    lw $a0, %lo(D_8007069C)($a0)
    sw $ra, 0x14($sp)
    jal func_80047318
     addu $a1, $s0, $zero
    addu $a2, $v0, $zero
    bltz $a2, .L8004704C
     addu $v0, $zero, $zero
    lui $a1, %hi(D_80070694)
    lw $a1, %lo(D_80070694)($a1)
    lhu $v0, 0x70($s0)
    lui $a0, %hi(D_80070698)
    lw $a0, %lo(D_80070698)($a0)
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
    lui $v0, %hi(D_8007069C)
    lw $v0, %lo(D_8007069C)($v0)
    lhu $v1, 0x0($v1)
    addu $v0, $a2, $v0
    lui $at, %hi(D_8007069C)
    sw $v0, %lo(D_8007069C)($at)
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
.L8004704C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80047060 func_80047060
.section .text.func_80047060, "ax", @progbits
.globl func_80047060
func_80047060:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    lw $v1, 0x0($s0)
    ori $v0, $zero, 0x10
    beq $v1, $v0, .L80047094
     addiu $s0, $s0, 0x4
    j .L80047164
     addiu $v0, $zero, -0x1
.L80047094:
    lw $v0, 0x0($s0)
    addiu $s0, $s0, 0x4
    jal GetGraphDebug
     sw $v0, 0x0($s1)
    ori $s2, $zero, 0x2
    bne $v0, $s2, .L800470C0
     nop
    lui $a0, %hi(D_80010F80)
    addiu $a0, $a0, %lo(D_80010F80)
    jal printf
     ori $a1, $zero, 0x10
.L800470C0:
    jal GetGraphDebug
     nop
    bne $v0, $s2, .L800470E4
     nop
    lw $a1, 0x0($s1)
    lui $a0, %hi(D_80010F8C)
    addiu $a0, $a0, %lo(D_80010F8C)
    jal printf
     nop
.L800470E4:
    jal GetGraphDebug
     nop
    bne $v0, $s2, .L80047104
     nop
    lui $a0, %hi(D_80010F98)
    addiu $a0, $a0, %lo(D_80010F98)
    jal printf
     addu $a1, $s0, $zero
.L80047104:
    lw $v0, 0x0($s1)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L80047138
     addiu $v0, $s0, 0x4
    lw $v1, 0x0($s0)
    sw $v0, 0x4($s1)
    addiu $v0, $s0, 0xC
    sw $v0, 0x8($s1)
    srl $a0, $v1, 2
    sll $v0, $a0, 2
    j .L80047144
     addu $s0, $s0, $v0
.L80047138:
    addu $a0, $zero, $zero
    sw $zero, 0x4($s1)
    sw $zero, 0x8($s1)
.L80047144:
    lw $v0, 0x0($s0)
    addiu $v1, $s0, 0x4
    sw $v1, 0xC($s1)
    addiu $v1, $s0, 0xC
    sw $v1, 0x10($s1)
    srl $v0, $v0, 2
    addiu $v0, $v0, 0x2
    addu $v0, $a0, $v0
.L80047164:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80047180 func_80047180
.section .text.func_80047180, "ax", @progbits
.globl func_80047180
func_80047180:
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
    bne $v0, $s3, .L800471D8
     addiu $s2, $s0, 0xC
    lui $a0, %hi(D_80010FA8)
    addiu $a0, $a0, %lo(D_80010FA8)
    jal printf
     nop
.L800471D8:
    jal GetGraphDebug
     nop
    bne $v0, $s3, .L80047208
     nop
    sw $s1, 0x10($sp)
    lw $a1, 0x0($s0)
    lw $a2, 0x4($s0)
    lw $a3, 0x8($s0)
    lui $a0, %hi(D_80010FBC)
    addiu $a0, $a0, %lo(D_80010FBC)
    jal printf
     nop
.L80047208:
    jal GetGraphDebug
     nop
    bne $v0, $s3, .L8004723C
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
.L8004723C:
    jal GetGraphDebug
     nop
    bne $v0, $s3, .L80047270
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
.L80047270:
    jal GetGraphDebug
     nop
    bne $v0, $s3, .L800472AC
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
.L800472AC:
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

# @library main 80047318 func_80047318
.section .text.func_80047318, "ax", @progbits
.globl func_80047318
func_80047318:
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
    beq $v1, $a0, .L800481A4
     sw $v0, 0x0($s1)
    sltu $v0, $a0, $v1
    bne $v0, $zero, .L80047408
     lui $v0, 0x3501
    lui $v0, 0x2501
    ori $v0, $v0, 0x607
    beq $v1, $v0, .L80047974
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L800473C8
     lui $v0, 0x2901
    lui $v0, 0x2101
    ori $v0, $v0, 0x304
    beq $v1, $v0, .L80047804
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L800473B4
     lui $v0, 0x2400
    lui $v0, 0x2000
    ori $v0, $v0, 0x304
    beq $v1, $v0, .L800474AC
     lui $v0, 0xFDFF
    j .L80048464
     nop
.L800473B4:
    ori $v0, $v0, 0x507
    beq $v1, $v0, .L80047664
     lui $v0, 0xFDFF
    j .L80048464
     nop
.L800473C8:
    ori $v0, $v0, 0x305
    beq $v1, $v0, .L80047FD4
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L800473F4
     lui $v0, 0x2C00
    lui $v0, 0x2800
    ori $v0, $v0, 0x405
    beq $v1, $v0, .L80047BA4
     lui $v0, 0xFDFF
    j .L80048464
     nop
.L800473F4:
    ori $v0, $v0, 0x709
    beq $v1, $v0, .L80047DD4
     lui $v0, 0xFDFF
    j .L80048464
     nop
.L80047408:
    ori $v0, $v0, 0x809
    beq $v1, $v0, .L80047A8C
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L80047460
     lui $v0, 0x3901
    lui $v0, 0x3101
    ori $v0, $v0, 0x506
    beq $v1, $v0, .L800478BC
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L8004744C
     lui $v0, 0x3400
    lui $v0, 0x3000
    ori $v0, $v0, 0x406
    beq $v1, $v0, .L80047588
     lui $v0, 0xFDFF
    j .L80048464
     nop
.L8004744C:
    ori $v0, $v0, 0x609
    beq $v1, $v0, .L80047734
     lui $v0, 0xFDFF
    j .L80048464
     nop
.L80047460:
    ori $v0, $v0, 0x608
    beq $v1, $v0, .L800480BC
     sltu $v0, $v0, $v1
    bne $v0, $zero, .L8004748C
     lui $v0, 0x3C00
    lui $v0, 0x3800
    ori $v0, $v0, 0x508
    beq $v1, $v0, .L80047CBC
     lui $v0, 0xFDFF
    j .L80048464
     nop
.L8004748C:
    ori $v0, $v0, 0x80C
    beq $v1, $v0, .L80047ED4
     lui $v0, 0x3D01
    ori $v0, $v0, 0xA0C
    beq $v1, $v0, .L80048304
     lui $v0, 0xFDFF
    j .L80048464
     nop
.L800474AC:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800474D0
     nop
    lui $a0, %hi(D_8001102C)
    addiu $a0, $a0, %lo(D_8001102C)
    jal printf
     nop
.L800474D0:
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
    j .L80048480
     sh $v1, 0x74($s1)
.L80047588:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800475AC
     nop
    lui $a0, %hi(D_80011034)
    addiu $a0, $a0, %lo(D_80011034)
    jal printf
     nop
.L800475AC:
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
    j .L80048480
     sh $v1, 0x74($s1)
.L80047664:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047688
     nop
    lui $a0, %hi(D_8001103C)
    addiu $a0, $a0, %lo(D_8001103C)
    jal printf
     nop
.L80047688:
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
    j .L80048480
     sh $v1, 0x74($s1)
.L80047734:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047758
     nop
    lui $a0, %hi(D_80011044)
    addiu $a0, $a0, %lo(D_80011044)
    jal printf
     nop
.L80047758:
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
    j .L80048480
     sh $v1, 0x74($s1)
.L80047804:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047828
     nop
    lui $a0, %hi(D_8001104C)
    addiu $a0, $a0, %lo(D_8001104C)
    jal printf
     nop
.L80047828:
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
    j .L80048480
     sh $v1, 0x6C($s1)
.L800478BC:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800478E0
     nop
    lui $a0, %hi(D_80011050)
    addiu $a0, $a0, %lo(D_80011050)
    jal printf
     nop
.L800478E0:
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
    j .L80048480
     sh $v1, 0x6C($s1)
.L80047974:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047998
     nop
    lui $a0, %hi(D_80011054)
    addiu $a0, $a0, %lo(D_80011054)
    jal printf
     nop
.L80047998:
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
    j .L80048480
     sh $v1, 0x6C($s1)
.L80047A8C:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047AB0
     nop
    lui $a0, %hi(D_8001105C)
    addiu $a0, $a0, %lo(D_8001105C)
    jal printf
     nop
.L80047AB0:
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
    j .L80048480
     sb $v1, 0xE($s1)
.L80047BA4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047BC8
     nop
    lui $a0, %hi(D_80011064)
    addiu $a0, $a0, %lo(D_80011064)
    jal printf
     nop
.L80047BC8:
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
    j .L80048480
     sh $v1, 0x76($s1)
.L80047CBC:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047CE0
     nop
    lui $a0, %hi(D_8001106C)
    addiu $a0, $a0, %lo(D_8001106C)
    jal printf
     nop
.L80047CE0:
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
    j .L80048480
     sh $v1, 0x76($s1)
.L80047DD4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047DF8
     nop
    lui $a0, %hi(D_80011074)
    addiu $a0, $a0, %lo(D_80011074)
    jal printf
     nop
.L80047DF8:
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
    j .L80048480
     sh $v1, 0x76($s1)
.L80047ED4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047EF8
     nop
    lui $a0, %hi(D_8001107C)
    addiu $a0, $a0, %lo(D_8001107C)
    jal printf
     nop
.L80047EF8:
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
    j .L80048480
     sh $v1, 0x76($s1)
.L80047FD4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80047FF8
     nop
    lui $a0, %hi(D_80011084)
    addiu $a0, $a0, %lo(D_80011084)
    jal printf
     nop
.L80047FF8:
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
    j .L80048480
     sh $v1, 0x6E($s1)
.L800480BC:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800480E0
     nop
    lui $a0, %hi(D_80011088)
    addiu $a0, $a0, %lo(D_80011088)
    jal printf
     nop
.L800480E0:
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
    j .L80048480
     sh $v1, 0x6E($s1)
.L800481A4:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L800481C8
     nop
    lui $a0, %hi(D_8001108C)
    addiu $a0, $a0, %lo(D_8001108C)
    jal printf
     nop
.L800481C8:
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
    j .L80048480
     sh $v1, 0x6E($s1)
.L80048304:
    jal GetGraphDebug
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L80048328
     nop
    lui $a0, %hi(D_80011094)
    addiu $a0, $a0, %lo(D_80011094)
    jal printf
     nop
.L80048328:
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
    j .L80048480
     sb $v1, 0x12($s1)
.L80048464:
    ori $v0, $v0, 0xFFFF
    lw $a1, 0x0($s1)
    lui $a0, %hi(D_8001109C)
    addiu $a0, $a0, %lo(D_8001109C)
    jal printf
     and $a1, $a1, $v0
    addiu $v0, $zero, -0x1
.L80048480:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @library main 80048498 memset
.section .text.memset, "ax", @progbits
.globl memset
memset:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0x2B

# @library main 800484A8 BreakDraw
.section .text.BreakDraw, "ax", @progbits
.globl BreakDraw
BreakDraw:
    lui $a0, %hi(D_80062D28)
    lw $a0, %lo(D_80062D28)($a0)
    addiu $sp, $sp, -0x8
    lw $v0, 0x0($a0)
    lui $v1, 0x100
    and $v0, $v0, $v1
    beq $v0, $zero, .L80048534
     addu $v0, $zero, $zero
    lw $v0, 0x0($a0)
    ori $v1, $zero, 0x4
    andi $v0, $v0, 0x700
    srl $v0, $v0, 8
    bne $v0, $v1, .L80048534
     addiu $v0, $zero, -0x1
    lui $v1, 0xFEFF
    lw $v0, 0x0($a0)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lui $v0, %hi(D_80062D28)
    lw $v0, %lo(D_80062D28)($v0)
    lui $v1, %hi(D_80062D20)
    lw $v1, %lo(D_80062D20)($v1)
    lw $v0, 0x0($v0)
    nop
    sw $v0, 0x0($sp)
    lw $v0, 0x0($v1)
    lui $v1, 0xFF
    sw $v0, 0x0($sp)
    lw $v0, 0x0($sp)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    beq $v0, $v1, .L80048534
     addu $v0, $zero, $zero
    lw $v0, 0x0($sp)
.L80048534:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @library main 80048540 IsIdleGPU
.section .text.IsIdleGPU, "ax", @progbits
.globl IsIdleGPU
IsIdleGPU:
    lui $a2, %hi(D_80062D30)
    lw $a2, %lo(D_80062D30)($a2)
    addu $a1, $zero, $zero
    lw $v0, 0x0($a2)
    lui $v1, 0x400
    and $v0, $v0, $v1
    bne $v0, $zero, .L80048598
     addu $v0, $zero, $zero
    addu $v1, $a2, $zero
    lui $a2, 0x400
    addu $v0, $a1, $zero
.L8004856C:
    slt $v0, $a0, $v0
    beq $v0, $zero, .L80048580
     addiu $a1, $a1, 0x1
    j .L80048598
     addiu $v0, $zero, -0x1
.L80048580:
    lw $v0, 0x0($v1)
    nop
    and $v0, $v0, $a2
    beq $v0, $zero, .L8004856C
     addu $v0, $a1, $zero
    addu $v0, $zero, $zero
.L80048598:
    jr $ra
     nop

# @library main 800485A0 ContinueDraw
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
    lui $v1, %hi(D_80062D30)
    lw $v1, %lo(D_80062D30)($v1)
    ori $a2, $a2, 0x3
    lui $at, %hi(D_800965F3)
    sb $v0, %lo(D_800965F3)($at)
    sw $a0, 0x0($v1)
    lui $v0, %hi(D_80062D2C)
    lw $v0, %lo(D_80062D2C)($v0)
    lui $v1, 0xE200
    lw $v0, 0x0($v0)
    lui $a0, %hi(D_80062D30)
    lw $a0, %lo(D_80062D30)($a0)
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    lui $at, %hi(D_800965F4)
    sw $v0, %lo(D_800965F4)($at)
    sw $a2, 0x0($a0)
    lui $a2, 0x1000
    ori $a2, $a2, 0x4
    lui $v0, %hi(D_80062D2C)
    lw $v0, %lo(D_80062D2C)($v0)
    lui $v1, 0xE300
    lw $v0, 0x0($v0)
    lui $a0, %hi(D_80062D30)
    lw $a0, %lo(D_80062D30)($a0)
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    lui $at, %hi(D_800965F8)
    sw $v0, %lo(D_800965F8)($at)
    sw $a2, 0x0($a0)
    lui $a2, 0x1000
    ori $a2, $a2, 0x5
    lui $v0, %hi(D_80062D2C)
    lw $v0, %lo(D_80062D2C)($v0)
    lui $v1, 0xE400
    lw $v0, 0x0($v0)
    lui $a0, %hi(D_80062D30)
    lw $a0, %lo(D_80062D30)($a0)
    and $v0, $v0, $a1
    or $v0, $v0, $v1
    lui $v1, 0x7F
    lui $at, %hi(D_800965FC)
    sw $v0, %lo(D_800965FC)($at)
    sw $a2, 0x0($a0)
    lui $v0, %hi(D_80062D2C)
    lw $v0, %lo(D_80062D2C)($v0)
    ori $v1, $v1, 0xFFFF
    lw $v0, 0x0($v0)
    lui $a0, %hi(D_80062D30)
    lw $a0, %lo(D_80062D30)($a0)
    and $v0, $v0, $v1
    lui $v1, 0xE500
    or $v0, $v0, $v1
    lui $at, %hi(D_80096600)
    sw $v0, %lo(D_80096600)($at)
    lw $v0, 0x0($a0)
    lui $a0, 0xFF
    lui $v1, 0xE100
    ori $a0, $a0, 0xFFFF
    andi $v0, $v0, 0x7FF
    or $v0, $v0, $v1
    lui $at, %hi(D_80096604)
    sw $v0, %lo(D_80096604)($at)
    lw $v0, 0x0($t0)
    lui $v1, 0x8000
    and $v0, $v0, $a0
    or $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $a0
    beq $v0, $a0, .L80048720
     addu $a3, $t0, $zero
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $a0, 0x8000
.L800486EC:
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
    bne $v0, $v1, .L800486EC
     nop
.L80048720:
    beq $t1, $zero, .L80048750
     lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, %hi(D_800965F0)
    addiu $a1, $a1, %lo(D_800965F0)
    lui $v1, 0xFF00
    lw $v0, 0x0($a1)
    and $a0, $t1, $a0
    and $v0, $v0, $v1
    or $v0, $v0, $a0
    j .L8004877C
     sw $v0, 0x0($a1)
.L80048750:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a2, %hi(D_800965F0)
    addiu $a2, $a2, %lo(D_800965F0)
    lui $a0, 0xFF00
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a3)
    and $v1, $v1, $a0
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
.L8004877C:
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0x400
    ori $a1, $a1, 0x2
    lw $v1, 0x0($a3)
    lui $v0, 0xFF00
    and $v1, $v1, $v0
    lui $v0, %hi(D_800965F0)
    addiu $v0, $v0, %lo(D_800965F0)
    and $v0, $v0, $a0
    lui $a0, %hi(D_80062D30)
    lw $a0, %lo(D_80062D30)($a0)
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    sw $a1, 0x0($a0)
    lui $v0, %hi(D_80062D20)
    lw $v0, %lo(D_80062D20)($v0)
    nop
    sw $t0, 0x0($v0)
    lui $v0, %hi(D_80062D24)
    lw $v0, %lo(D_80062D24)($v0)
    lui $v1, 0x100
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80062D28)
    lw $v0, %lo(D_80062D28)($v0)
    ori $v1, $v1, 0x401
    sw $v1, 0x0($v0)
    jr $ra
     nop

# @library main 800487F0 func_800487F0
.section .text.func_800487F0, "ax", @progbits
.globl func_800487F0
func_800487F0:
    addu $t0, $a0, $zero
    addu $a2, $a1, $zero
    ori $v0, $zero, 0x2
    lui $a0, 0xFF
    lui $v1, %hi(D_80062D30)
    lw $v1, %lo(D_80062D30)($v1)
    ori $a0, $a0, 0xFFFF
    lui $at, %hi(D_800965F3)
    sb $v0, %lo(D_800965F3)($at)
    lw $v0, 0x0($v1)
    lui $v1, 0xE100
    lui $at, %hi(D_800965F8)
    sw $zero, %lo(D_800965F8)($at)
    andi $v0, $v0, 0x7FF
    or $v0, $v0, $v1
    lui $at, %hi(D_800965F4)
    sw $v0, %lo(D_800965F4)($at)
    lw $v0, 0x0($t0)
    lui $v1, 0x8000
    and $v0, $v0, $a0
    or $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    and $v0, $v0, $a0
    beq $v0, $a0, .L80048898
     addu $a3, $t0, $zero
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    lui $a0, 0x8000
.L80048864:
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
    bne $v0, $v1, .L80048864
     nop
.L80048898:
    beq $a2, $zero, .L800488C8
     lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, %hi(D_800965F0)
    addiu $a1, $a1, %lo(D_800965F0)
    lui $v1, 0xFF00
    lw $v0, 0x0($a1)
    and $a0, $a2, $a0
    and $v0, $v0, $v1
    or $v0, $v0, $a0
    j .L800488F4
     sw $v0, 0x0($a1)
.L800488C8:
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    lui $a2, %hi(D_800965F0)
    addiu $a2, $a2, %lo(D_800965F0)
    lui $a0, 0xFF00
    lw $v1, 0x0($a2)
    lw $v0, 0x0($a3)
    and $v1, $v1, $a0
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    sw $v1, 0x0($a2)
.L800488F4:
    lui $a0, 0xFF
    ori $a0, $a0, 0xFFFF
    lui $a1, 0x400
    ori $a1, $a1, 0x2
    lw $v1, 0x0($a3)
    lui $v0, 0xFF00
    and $v1, $v1, $v0
    lui $v0, %hi(D_800965F0)
    addiu $v0, $v0, %lo(D_800965F0)
    and $v0, $v0, $a0
    lui $a0, %hi(D_80062D30)
    lw $a0, %lo(D_80062D30)($a0)
    or $v1, $v1, $v0
    sw $v1, 0x0($a3)
    sw $a1, 0x0($a0)
    lui $v0, %hi(D_80062D20)
    lw $v0, %lo(D_80062D20)($v0)
    nop
    sw $t0, 0x0($v0)
    lui $v0, %hi(D_80062D24)
    lw $v0, %lo(D_80062D24)($v0)
    lui $v1, 0x100
    sw $zero, 0x0($v0)
    lui $v0, %hi(D_80062D28)
    lw $v0, %lo(D_80062D28)($v0)
    ori $v1, $v1, 0x401
    sw $v1, 0x0($v0)
    jr $ra
     nop

# @library main 80048968 _card_info
.section .text._card_info, "ax", @progbits
.globl _card_info
_card_info:
    addiu $t2, $zero, 0xA0
    jr $t2
     addiu $t1, $zero, 0xAB

# @library main 8004897C func_8004897C
.section .text.func_8004897C, "ax", @progbits
.globl func_8004897C
func_8004897C:
    jr $t2
     addiu $t1, $zero, 0xAC

# @library main 8004898C func_8004898C
.section .text.func_8004898C, "ax", @progbits
.globl func_8004898C
func_8004898C:
    jr $t2
     addiu $t1, $zero, 0xAD

# @library main 80048998 _card_clear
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

# @library main 800489D0 _card_write
.section .text._card_write, "ax", @progbits
.globl _card_write
_card_write:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x4E

# @library main 800489E0 _new_card
.section .text._new_card, "ax", @progbits
.globl _new_card
_new_card:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x50

# @library main 800489F0 InitCARD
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
    jal func_80048B34
     nop
    jal func_80048BEC
     nop
    jal ExitCriticalSection
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80048A44 StartCARD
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

# @library main 80048A7C StopCARD
.section .text.StopCARD, "ax", @progbits
.globl StopCARD
StopCARD:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StopCARD2
     nop
    jal func_80048BEC
     nop
    jal func_80048C7C
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @library main 80048AAC InitCARD2
.section .text.InitCARD2, "ax", @progbits
.globl InitCARD2
InitCARD2:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x4A

# @library main 80048ABC StartCARD2
.section .text.StartCARD2, "ax", @progbits
.globl StartCARD2
StartCARD2:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x4B

# @library main 80048ACC StopCARD2
.section .text.StopCARD2, "ax", @progbits
.globl StopCARD2
StopCARD2:
    addiu $t2, $zero, 0xB0
    jr $t2
     addiu $t1, $zero, 0x4C

# @library main 80048ADC func_80048ADC
.section .text.func_80048ADC, "ax", @progbits
.globl func_80048ADC
func_80048ADC:
    lui $v0, %hi(func_80048AF0)
    addiu $v0, $v0, %lo(func_80048AF0)
    jr $v0
     nop

# @library main 80048AF0 func_80048AF0
.section .text.func_80048AF0, "ax", @progbits
.globl func_80048AF0
func_80048AF0:
    lw $v0, 0x1074($v1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L80048B2C
     nop
.L80048B04:
    lw $v0, 0x1044($v1)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L80048B04
     nop
    lui $v0, %hi(D_80062EE4)
    lw $v0, %lo(D_80062EE4)($v0)
    nop
    jr $v0
     nop
.L80048B2C:
    jr $ra
     nop

# @library main 80048B34 func_80048B34
.section .text.func_80048B34, "ax", @progbits
.globl func_80048B34
func_80048B34:
    lui $at, %hi(D_80062EE0)
    sw $ra, %lo(D_80062EE0)($at)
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
    lui $t2, %hi(func_80048ADC)
    lui $t1, %hi(func_80048AF0)
    addiu $v0, $v1, 0x28
    addiu $t2, $t2, %lo(func_80048ADC)
    addiu $t1, $t1, %lo(func_80048AF0)
.L80048B88:
    lw $v1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addiu $v0, $v0, 0x4
    bne $t2, $t1, .L80048B88
     sw $v1, -0x4($v0)
    lui $at, %hi(D_80062EE4)
    jal FlushCache
     sw $v0, %lo(D_80062EE4)($at)
    lui $ra, %hi(D_80062EE0)
    lw $ra, %lo(D_80062EE0)($ra)
    nop
    jr $ra
     nop

# @library main 80048BBC func_80048BBC
.section .text.func_80048BBC, "ax", @progbits
.globl func_80048BBC
func_80048BBC:
    lui $t0, %hi(func_80048BBC)
    addiu $t0, $t0, %lo(func_80048BBC)
    jalr $t0
     nop
    nop
    nop
    addiu $t0, $zero, 0xC8
.L80048BD8:
    addiu $t0, $t0, -0x1
    bne $t0, $zero, .L80048BD8
     nop
    jr $ra
     nop

# @library main 80048BEC func_80048BEC
.section .text.func_80048BEC, "ax", @progbits
.globl func_80048BEC
func_80048BEC:
    lui $at, %hi(D_80062EE0)
    sw $ra, %lo(D_80062EE0)($at)
    jal EnterCriticalSection
     nop
    addiu $t2, $zero, 0xB0
    jalr $t2
     addiu $t1, $zero, 0x57
    lw $v0, 0x16C($v0)
    lui $t2, %hi(func_80048BBC)
    lui $t1, %hi(D_80048BD0)
    lw $v1, 0x9C8($v0)
    addiu $t2, $t2, %lo(func_80048BBC)
    addiu $t1, $t1, %lo(D_80048BD0)
.L80048C20:
    lw $v1, 0x9C8($v0)
    lw $t0, 0x0($t2)
    addiu $t2, $t2, 0x4
    sw $v1, -0x4($t2)
    addiu $v0, $v0, 0x4
    bne $t2, $t1, .L80048C20
     sw $t0, 0x9C4($v0)
    jal FlushCache
     nop
    lui $ra, %hi(D_80062EE0)
    lw $ra, %lo(D_80062EE0)($ra)
    nop
    jr $ra
     nop

# @library main 80048C58 func_80048C58
.section .text.func_80048C58, "ax", @progbits
.globl func_80048C58
func_80048C58:
    lui $t6, 0x32
    addiu $t6, $t6, -0x1
.L80048C60:
    bne $t6, $zero, .L80048C60
     addiu $t6, $t6, -0x1
    jr $ra
     nop

# @library main 80048C7C func_80048C7C
.section .text.func_80048C7C, "ax", @progbits
.globl func_80048C7C
func_80048C7C:
    lui $at, %hi(D_80062EF0)
    sw $ra, %lo(D_80062EF0)($at)
    jal EnterCriticalSection
     nop
    addiu $t2, $zero, 0xB0
    jalr $t2
     addiu $t1, $zero, 0x56
    lui $t2, %hi(D_80048CE4)
    lui $t1, %hi(D_80048CF0)
    lw $v0, 0x18($v0)
    addiu $t2, $t2, %lo(D_80048CE4)
    addiu $t1, $t1, %lo(D_80048CF0)
.L80048CAC:
    lw $v1, 0x0($t2)
    addiu $t2, $t2, 0x4
    addiu $v0, $v0, 0x4
    bne $t2, $t1, .L80048CAC
     sw $v1, 0x6C($v0)
    jal FlushCache
     nop
    jal ExitCriticalSection
     nop
    lui $ra, %hi(D_80062EF0)
    lw $ra, %lo(D_80062EF0)($ra)
    nop
    jr $ra
     nop
