# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800AD73C ApplyBarrierToDamage
# WHAT IT DOES: Halves the damage at a barrier and adds the action's bonus.
# HOW: The one barrier is for blows, the other for magic. The hit remembers that it was there. The bonus is a
#      percentage.
# Entry: the damage. Exit: the damage.
.section .text.ApplyBarrierToDamage, "ax", @progbits
.globl ApplyBarrierToDamage
ApplyBarrierToDamage:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v0, 0x6C($a1)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AD77C
     lui $v1, 0x2
    lw $v0, 0x228($a1)
    nop
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AD7A0
     nop
    lw $v0, 0x218($a1)
    j .L800AD79C
     ori $v0, $v0, 0x8000
.L800AD77C:
    lw $v0, 0x228($a1)
    lui $v1, 0x1
    and $v0, $v0, $v1
    beq $v0, $zero, .L800AD7A0
     nop
    lw $v0, 0x218($a1)
    nop
    ori $v0, $v0, 0x4000
.L800AD79C:
    sw $v0, 0x218($a1)
.L800AD7A0:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    andi $v0, $v0, 0xC000
    beq $v0, $zero, .L800AD7C8
     srl $v0, $a0, 31
    addu $v0, $a0, $v0
    sra $a0, $v0, 1
.L800AD7C8:
    lw $v0, 0xE8($v1)
    nop
    beq $v0, $zero, .L800AD7FC
     mult $a0, $v0
    mflo $v1
    lui $v0, 0x51EB
    ori $v0, $v0, 0x851F
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $a2
    sra $v0, $a2, 5
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
.L800AD7FC:
    jr $ra
     addu $v0, $a0, $zero

# @routine battle 800AD804 SpreadDamageOverTargets
# WHAT IT DOES: Lowers the damage of an attack on several targets.
# HOW: A repeated action does half. Else it is two thirds, unless there is one target, the target flags have
#      0x80, or the caller says it does not count.
# Entry: the damage, not 0 for no loss. Exit: the damage.
.section .text.SpreadDamageOverTargets, "ax", @progbits
.globl SpreadDamageOverTargets
SpreadDamageOverTargets:
    bne $a1, $zero, .L800AD844
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0xB8($v1)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L800AD840
     nop
    lw $v0, 0x50($v1)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800AD844
     nop
.L800AD840:
    ori $a1, $zero, 0x1
.L800AD844:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0xAC($v0)
    nop
    beq $v0, $zero, .L800AD868
     nop
    j .L800AD888
     sra $a0, $a0, 1
.L800AD868:
    bne $a1, $zero, .L800AD888
     lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    sll $v0, $a0, 1
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a2
    subu $a0, $a2, $v0
.L800AD888:
    jr $ra
     addu $v0, $a0, $zero

# @routine battle 800AD890 LowerDamageBySadness
# WHAT IT DOES: Lowers the damage a sad target takes.
# HOW: By three tenths.
# Entry: the damage. Exit: the damage.
.section .text.LowerDamageBySadness, "ax", @progbits
.globl LowerDamageBySadness
LowerDamageBySadness:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x228($v0)
    nop
    andi $v0, $v0, 0x10
    beq $v0, $zero, .L800AD8D4
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a1
    sra $v1, $a1, 2
    subu $v1, $v1, $v0
    subu $a0, $a0, $v1
.L800AD8D4:
    jr $ra
     addu $v0, $a0, $zero

# @routine battle 800AD8DC VaryDamage
# WHAT IT DOES: Varies the damage a little.
# HOW: Multiplies it by a random number from 3841 to 4096 over 4096. It is never less than 1.
# Entry: the damage. Exit: the damage.
.section .text.VaryDamage, "ax", @progbits
.globl VaryDamage
VaryDamage:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal BattleRandomByte
     addu $s0, $a0, $zero
    addiu $v0, $v0, 0xF01
    mult $s0, $v0
    mflo $v1
    sra $s0, $v1, 12
    bne $s0, $zero, .L800AD910
     addu $v0, $s0, $zero
    ori $s0, $zero, 0x1
    addu $v0, $s0, $zero
.L800AD910:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800AD924 SetNoDamage
# WHAT IT DOES: Rule: no damage.
# HOW: Marks the hit as one without a number.
# Entry: nothing. Exit: nothing.
.section .text.SetNoDamage, "ax", @progbits
.globl SetNoDamage
SetNoDamage:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x218($v1)
    nop
    ori $v0, $v0, 0x2
    jr $ra
     sw $v0, 0x218($v1)

# @routine battle 800AD944 CalcPhysicalDamage
# WHAT IT DOES: Rule: the damage of a blow.
# HOW: The attack value grows with the level, then come the target's defence and the power. A critical hit
#      doubles it and berserk adds half. The back row of the target halves it, and the attacker's own when the
#      weapon needs to be near. Then come defending, a hit from behind, frog, sadness, several targets and the
#      barrier. A small attacker does 1.
# Entry: nothing. Exit: nothing; the damage is in the work record.
.section .text.CalcPhysicalDamage, "ax", @progbits
.globl CalcPhysicalDamage
CalcPhysicalDamage:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x6C($v1)
    nop
    andi $v0, $v0, 0x2000
    bne $v0, $zero, .L800AD978
     nop
    lw $v0, 0x220($v1)
    nop
    ori $v0, $v0, 0x2
    sw $v0, 0x220($v1)
.L800AD978:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $a2, 0x4C($a1)
    lw $v0, 0x4($a1)
    nop
    mult $v0, $a2
    mflo $v1
    bgez $v1, .L800AD9A4
     nop
    addiu $v1, $v1, 0x1F
.L800AD9A4:
    addu $v0, $v0, $a2
    bgez $v0, .L800AD9B4
     sra $a0, $v1, 5
    addiu $v0, $v0, 0x1F
.L800AD9B4:
    sra $v0, $v0, 5
    mult $a0, $v0
    mflo $v1
    addu $a0, $v1, $a2
    lw $v1, 0x210($a1)
    ori $v0, $zero, 0x200
    subu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v1
    lw $v0, 0x48($a1)
    nop
    mult $v1, $v0
    mflo $a0
    bgez $a0, .L800AD9F4
     nop
    addiu $a0, $a0, 0x1FFF
.L800AD9F4:
    lw $v0, 0x220($a1)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800ADA0C
     sra $a0, $a0, 13
    sll $a0, $a0, 1
.L800ADA0C:
    lw $v0, 0xC8($a1)
    lui $v1, 0x80
    and $v0, $v0, $v1
    beq $v0, $zero, .L800ADA28
     sll $v0, $a0, 1
    addu $a0, $a0, $v0
    sra $a0, $a0, 1
.L800ADA28:
    lw $v1, 0x208($a1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F83E4)($at)
    lw $v1, 0x50($a1)
    andi $v0, $v0, 0x40
    andi $v1, $v1, 0x20
    bne $v1, $zero, .L800ADA74
     sltu $a2, $zero, $v0
    lw $v1, 0x28($a1)
    ori $v0, $zero, 0x20
    bne $v1, $v0, .L800ADAB4
     nop
.L800ADA74:
    lw $v0, 0x0($a1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800ADAB8
     nop
    j .L800ADAB8
     ori $a2, $zero, 0x1
.L800ADAB4:
    addu $a2, $zero, $zero
.L800ADAB8:
    beq $a2, $zero, .L800ADAC8
     srl $v0, $a0, 31
    addu $v0, $a0, $v0
    sra $a0, $v0, 1
.L800ADAC8:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v0, 0x208($a1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800ADB14
     srl $v0, $a0, 31
    addu $v0, $a0, $v0
    sra $a0, $v0, 1
.L800ADB14:
    lw $v0, 0x234($a1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800ADB44
     nop
    lui $at, %hi(D_800F83F2)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F83F2)($at)
    nop
    mult $a0, $v0
    mflo $a3
    sra $a0, $a3, 3
.L800ADB44:
    lw $v0, 0xC8($a1)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800ADB5C
     nop
    sra $a0, $a0, 2
.L800ADB5C:
    jal LowerDamageBySadness
     nop
    addu $a0, $v0, $zero
    jal SpreadDamageOverTargets
     addu $a1, $zero, $zero
    jal ApplyBarrierToDamage
     addu $a0, $v0, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v1, 0xC8($v1)
    nop
    andi $v1, $v1, 0x1000
    beq $v1, $zero, .L800ADB9C
     addu $a0, $v0, $zero
    addu $a0, $zero, $zero
.L800ADB9C:
    jal VaryDamage
     nop
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lw $ra, 0x10($sp)
    sw $v0, 0x214($v1)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800ADBBC CalcMagicDamage
# WHAT IT DOES: Rule: the damage of magic.
# HOW: Six times the magic value and the level together, then the target's defence and the power, sadness,
#      several targets, unless the magic always hits all, and the barrier.
# Entry: nothing. Exit: nothing.
.section .text.CalcMagicDamage, "ax", @progbits
.globl CalcMagicDamage
CalcMagicDamage:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x4C($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x210($a1)
    addu $v0, $v0, $v1
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x200
    subu $v0, $v0, $a0
    mult $v1, $v0
    mflo $v1
    lw $v0, 0x48($a1)
    nop
    mult $v1, $v0
    lw $v0, 0x50($a1)
    nop
    andi $s0, $v0, 0xC
    xori $v0, $s0, 0x4
    mflo $v1
    bgez $v1, .L800ADC28
     sltiu $s0, $v0, 0x1
    addiu $v1, $v1, 0x1FFF
.L800ADC28:
    jal LowerDamageBySadness
     sra $a0, $v1, 13
    addu $a0, $v0, $zero
    jal SpreadDamageOverTargets
     addu $a1, $s0, $zero
    jal ApplyBarrierToDamage
     addu $a0, $v0, $zero
    jal VaryDamage
     addu $a0, $v0, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    sw $v0, 0x214($v1)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800ADC70 CalcShareOfPoints
# WHAT IT DOES: Rule: a share of the HP or MP the target has.
# HOW: The power counts in 32nds. A repeated action takes half.
# Entry: nothing. Exit: nothing.
.section .text.CalcShareOfPoints, "ax", @progbits
.globl CalcShareOfPoints
CalcShareOfPoints:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x6C($v1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800ADCC0
     nop
    lw $v1, 0x208($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F840C)
    addu $at, $at, $v0
    lw $a0, %lo(D_800F840C)($at)
    j .L800ADCE8
     nop
.L800ADCC0:
    lw $v1, 0x208($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F8408)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F8408)($at)
.L800ADCE8:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v0, 0x48($a1)
    nop
    mult $a0, $v0
    mflo $v1
    bgez $v1, .L800ADD10
     nop
    addiu $v1, $v1, 0x1F
.L800ADD10:
    lw $v0, 0xAC($a1)
    nop
    beq $v0, $zero, .L800ADD24
     sra $a0, $v1, 5
    sra $a0, $v1, 6
.L800ADD24:
    jr $ra
     sw $a0, 0x214($a1)

# @routine battle 800ADD2C CalcShareOfMaxPoints
# WHAT IT DOES: Rule: a share of the most HP or MP the target can have.
# HOW: The power counts in 32nds. A repeated action takes half.
# Entry: nothing. Exit: nothing.
.section .text.CalcShareOfMaxPoints, "ax", @progbits
.globl CalcShareOfMaxPoints
CalcShareOfMaxPoints:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x6C($v1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800ADD7C
     nop
    lw $v1, 0x208($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v0
    lw $a0, %lo(D_800F8410)($at)
    j .L800ADDA4
     nop
.L800ADD7C:
    lw $v1, 0x208($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F840A)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F840A)($at)
.L800ADDA4:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $v0, 0x48($a1)
    nop
    mult $a0, $v0
    mflo $v1
    bgez $v1, .L800ADDCC
     nop
    addiu $v1, $v1, 0x1F
.L800ADDCC:
    lw $v0, 0xAC($a1)
    nop
    beq $v0, $zero, .L800ADDE0
     sra $a0, $v1, 5
    sra $a0, $v1, 6
.L800ADDE0:
    jr $ra
     sw $a0, 0x214($a1)

# @routine battle 800ADDE8 CalcHealing
# WHAT IT DOES: Rule: the points a cure gives.
# HOW: Six times the magic value and the level together, and 22 times the power. The defence does not count.
# Entry: nothing. Exit: nothing.
.section .text.CalcHealing, "ax", @progbits
.globl CalcHealing
CalcHealing:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0x4C($a0)
    lw $v1, 0x4($a0)
    nop
    addu $v0, $v0, $v1
    sll $a1, $v0, 1
    lw $v1, 0x48($a0)
    addu $a1, $a1, $v0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $a0, $a0, $v1
    addu $a0, $a0, $a1
    sll $a0, $a0, 1
    jal SpreadDamageOverTargets
     addu $a1, $zero, $zero
    jal ApplyBarrierToDamage
     addu $a0, $v0, $zero
    jal VaryDamage
     addu $a0, $v0, $zero
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lw $ra, 0x10($sp)
    sw $v0, 0x214($v1)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800ADE5C CalcFixedDamage
# WHAT IT DOES: Rule: a fixed damage.
# HOW: Twenty times the power.
# Entry: nothing. Exit: nothing.
.section .text.CalcFixedDamage, "ax", @progbits
.globl CalcFixedDamage
CalcFixedDamage:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x48($a0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jr $ra
     sw $v0, 0x214($a0)

# @routine battle 800ADE84 CalcPowerAgainstDefence
# WHAT IT DOES: Rule: the power against the target's defence alone.
# HOW: The power times 512 less the defence, over 32, varied a little.
# Entry: nothing. Exit: nothing.
.section .text.CalcPowerAgainstDefence, "ax", @progbits
.globl CalcPowerAgainstDefence
CalcPowerAgainstDefence:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    ori $v0, $zero, 0x200
    sw $ra, 0x10($sp)
    lw $a0, 0x210($v1)
    lw $v1, 0x48($v1)
    subu $v0, $v0, $a0
    mult $v1, $v0
    mflo $v1
    bgez $v1, .L800ADEB8
     nop
    addiu $v1, $v1, 0x1F
.L800ADEB8:
    jal VaryDamage
     sra $a0, $v1, 5
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    lw $ra, 0x10($sp)
    sw $v0, 0x214($v1)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800ADED8 SetFullRecovery
# WHAT IT DOES: Rule: full recovery.
# HOW: Sets it as the element's result; a target that turns the attack round dies.
# Entry: nothing. Exit: nothing.
.section .text.SetFullRecovery, "ax", @progbits
.globl SetFullRecovery
SetFullRecovery:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    nop
    lw $v0, 0x230($v1)
    nop
    andi $v0, $v0, 0x40
    bne $v0, $zero, .L800ADEFC
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x80
.L800ADEFC:
    jr $ra
     sw $v0, 0x230($v1)

# @routine battle 800ADF04 CalcThrownWeaponDamage
# WHAT IT DOES: Rule: the damage of a thrown weapon.
# HOW: As a blow, with twice the thrown weapon's power as the attack value.
# Entry: nothing. Exit: nothing.
.section .text.CalcThrownWeaponDamage, "ax", @progbits
.globl CalcThrownWeaponDamage
CalcThrownWeaponDamage:
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $v0, 0xD8($v1)
    nop
    sll $v0, $v0, 1
    jal CalcPhysicalDamage
     sw $v0, 0x4C($v1)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800ADF38 CalcDamageSharedByTargets
# WHAT IT DOES: Rule: the power is shared out among the targets.
# HOW: Divides it by their number and rounds up.
# Entry: nothing. Exit: nothing.
.section .text.CalcDamageSharedByTargets, "ax", @progbits
.globl CalcDamageSharedByTargets
CalcDamageSharedByTargets:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lw $a0, 0x18($v0)
    jal CountBits
     nop
    addu $v1, $v0, $zero
    beq $v1, $zero, .L800ADFA8
     addu $a0, $zero, $zero
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v0, 0x48($v0)
    nop
    addiu $v0, $v0, -0x1
    addu $v0, $v0, $v1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800ADF8C
     nop
    break 7
.L800ADF8C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800ADFA4
     lui $at, 0x8000
    bne $v0, $at, .L800ADFA4
     nop
    break 6
.L800ADFA4:
    mflo $a0
.L800ADFA8:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lw $ra, 0x10($sp)
    sw $a0, 0x214($v0)
    jr $ra
     addiu $sp, $sp, 0x18

# @routine battle 800ADFC0 CalcAttackerHpDamage
# WHAT IT DOES: Rule: as much damage as the attacker has HP.
# HOW: Takes the HP its gauge shows.
# Entry: nothing. Exit: nothing.
.section .text.CalcAttackerHpDamage, "ax", @progbits
.globl CalcAttackerHpDamage
CalcAttackerHpDamage:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x0($a0)
    nop
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BF4)
    addu $at, $at, $v0
    lhu $v0, %lo(D_800F5BF4)($at)
    jr $ra
     sw $v0, 0x214($a0)

# @routine battle 800ADFF4 CalcAttackerLostHpDamage
# WHAT IT DOES: Rule: as much damage as the attacker has lost HP.
# HOW: The most HP less those its gauge shows.
# Entry: nothing. Exit: nothing.
.section .text.CalcAttackerLostHpDamage, "ax", @progbits
.globl CalcAttackerLostHpDamage
CalcAttackerLostHpDamage:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $a0, 0x0($a1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5BF4)
    addu $at, $at, $v0
    lhu $a0, %lo(D_800F5BF4)($at)
    lui $at, %hi(D_800F8410)
    addu $at, $at, $v1
    lw $v0, %lo(D_800F8410)($at)
    nop
    subu $v0, $v0, $a0
    jr $ra
     sw $v0, 0x214($a1)

# @routine battle 800AE050 EmptyDamageRuleA
# WHAT IT DOES: Rule: nothing, the first of six empty ones.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.EmptyDamageRuleA, "ax", @progbits
.globl EmptyDamageRuleA
EmptyDamageRuleA:
    jr $ra
     nop

# @routine battle 800AE058 EmptyDamageRuleB
# WHAT IT DOES: Rule: nothing, the second of six empty ones.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.EmptyDamageRuleB, "ax", @progbits
.globl EmptyDamageRuleB
EmptyDamageRuleB:
    jr $ra
     nop

# @routine battle 800AE060 EmptyDamageRuleC
# WHAT IT DOES: Rule: nothing, the third of six empty ones.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.EmptyDamageRuleC, "ax", @progbits
.globl EmptyDamageRuleC
EmptyDamageRuleC:
    jr $ra
     nop

# @routine battle 800AE068 EmptyDamageRuleD
# WHAT IT DOES: Rule: nothing, the fourth of six empty ones.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.EmptyDamageRuleD, "ax", @progbits
.globl EmptyDamageRuleD
EmptyDamageRuleD:
    jr $ra
     nop

# @routine battle 800AE070 EmptyDamageRuleE
# WHAT IT DOES: Rule: nothing, the fifth of six empty ones.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.EmptyDamageRuleE, "ax", @progbits
.globl EmptyDamageRuleE
EmptyDamageRuleE:
    jr $ra
     nop

# @routine battle 800AE078 EmptyDamageRuleF
# WHAT IT DOES: Rule: nothing, the last of six empty ones.
# HOW: Returns at once.
# Entry: nothing. Exit: nothing.
.section .text.EmptyDamageRuleF, "ax", @progbits
.globl EmptyDamageRuleF
EmptyDamageRuleF:
    jr $ra
     nop

# @routine battle 800AE080 CalcDiceDamage
# WHAT IT DOES: Rule: the damage of a throw of dice.
# HOW: One die for each ten levels, from two to six. The sum of the eyes counts a hundredfold, once more for
#      every die that shows the same number. The dice are noted for the picture, two in a byte, 15 for none.
# Entry: nothing. Exit: nothing.
.section .text.CalcDiceDamage, "ax", @progbits
.globl CalcDiceDamage
CalcDiceDamage:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    lui $v1, 0x6666
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    lw $v0, 0x4($v0)
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $t0
    sra $v1, $t0, 2
    subu $s1, $v1, $v0
    slti $v0, $s1, 0x2
    beq $v0, $zero, .L800AE0D0
     slti $v0, $s1, 0x7
    ori $s1, $zero, 0x2
    slti $v0, $s1, 0x7
.L800AE0D0:
    bne $v0, $zero, .L800AE0DC
     ori $v1, $zero, 0xFF
    ori $s1, $zero, 0x6
.L800AE0DC:
    ori $s0, $zero, 0x3
    lui $v0, %hi(D_80163777)
    addiu $v0, $v0, %lo(D_80163777)
.L800AE0E8:
    sb $v1, 0x0($v0)
    addiu $s0, $s0, -0x1
    bgez $s0, .L800AE0E8
     addiu $v0, $v0, -0x1
    addu $s0, $zero, $zero
    blez $s1, .L800AE194
     addu $s2, $zero, $zero
.L800AE104:
    jal BattleRandomBelow
     ori $a0, $zero, 0x6
    addu $a0, $v0, $zero
    sll $v0, $s0, 2
    addiu $v1, $sp, 0x10
    addu $v0, $v0, $v1
    sw $a0, 0x0($v0)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $a0
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L800AE168
     srl $v0, $s0, 31
    addu $v0, $s0, $v0
    sra $v0, $v0, 1
    lui $at, %hi(slotResults)
    addu $at, $at, $v0
    lbu $v1, %lo(slotResults)($at)
    sll $a0, $a0, 4
    andi $v1, $v1, 0xF
    or $a0, $a0, $v1
    lui $at, %hi(slotResults)
    addu $at, $at, $v0
    sb $a0, %lo(slotResults)($at)
    j .L800AE180
     nop
.L800AE168:
    addu $v0, $s0, $v0
    sra $v0, $v0, 1
    ori $v1, $a0, 0xF0
    lui $at, %hi(slotResults)
    addu $at, $at, $v0
    sb $v1, %lo(slotResults)($at)
.L800AE180:
    jal NextRandomStream
     addiu $s0, $s0, 0x1
    slt $v0, $s0, $s1
    bne $v0, $zero, .L800AE104
     nop
.L800AE194:
    addu $a2, $zero, $zero
    addu $s0, $zero, $zero
    addiu $a3, $sp, 0x10
.L800AE1A0:
    addu $a1, $zero, $zero
    blez $s1, .L800AE1D4
     addu $a0, $zero, $zero
    addu $v1, $a3, $zero
.L800AE1B0:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $s0, .L800AE1C4
     nop
    addiu $a0, $a0, 0x1
.L800AE1C4:
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $s1
    bne $v0, $zero, .L800AE1B0
     addiu $v1, $v1, 0x4
.L800AE1D4:
    slt $v0, $a2, $a0
    beq $v0, $zero, .L800AE1E4
     nop
    addu $a2, $a0, $zero
.L800AE1E4:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x6
    bne $v0, $zero, .L800AE1A0
     sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 3
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    mult $v0, $a2
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    mflo $s2
    sw $s2, 0x214($v0)
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine battle 800AE234 CalcEscapeCountDamage
# WHAT IT DOES: Rule: as much damage as the party has run away from battles.
# HOW: Puts the count together from its two bytes in the save data.
# Entry: nothing. Exit: nothing.
.section .text.CalcEscapeCountDamage, "ax", @progbits
.globl CalcEscapeCountDamage
CalcEscapeCountDamage:
    lui $v0, %hi(D_8009D2A3)
    lbu $v0, %lo(D_8009D2A3)($v0)
    lui $v1, %hi(D_8009D2A2)
    lbu $v1, %lo(D_8009D2A2)($v1)
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    sll $v0, $v0, 8
    addu $v1, $v1, $v0
    jr $ra
     sw $v1, 0x214($a0)

# @routine battle 800AE25C CalcAllButOneHp
# WHAT IT DOES: Rule: leaves the target 1 HP.
# HOW: The damage is one less than its HP.
# Entry: nothing. Exit: nothing.
.section .text.CalcAllButOneHp, "ax", @progbits
.globl CalcAllButOneHp
CalcAllButOneHp:
    lui $a0, %hi(currentAttack)
    lw $a0, %lo(currentAttack)($a0)
    nop
    lw $v1, 0x208($a0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F840C)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F840C)($at)
    nop
    addiu $v0, $v0, -0x1
    jr $ra
     sw $v0, 0x214($a0)

# @routine battle 800AE2A0 CalcPlayTimeDamage
# WHAT IT DOES: Rule: the time played as a number.
# HOW: The hours times 100 and the minutes.
# Entry: nothing. Exit: nothing.
.section .text.CalcPlayTimeDamage, "ax", @progbits
.globl CalcPlayTimeDamage
CalcPlayTimeDamage:
    lui $v0, %hi(play_seconds)
    addiu $v0, $v0, %lo(play_seconds)
    lw $v1, 0x0($v0)
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    multu $v1, $v0
    lui $v0, 0x8888
    mfhi $a2
    ori $v0, $v0, 0x8889
    srl $a1, $a2, 5
    mult $a1, $v0
    sra $v0, $a1, 31
    mfhi $a2
    addu $a0, $a2, $a1
    sra $a0, $a0, 5
    subu $a0, $a0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $a1, $a1, $v0
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    addu $v1, $v1, $a1
    jr $ra
     sw $v1, 0x214($v0)

# @routine battle 800AE318 CalcKillCountDamage
# WHAT IT DOES: Rule: ten points for every enemy the target has killed.
# HOW: Only a party member has such a count.
# Entry: nothing. Exit: nothing.
.section .text.CalcKillCountDamage, "ax", @progbits
.globl CalcKillCountDamage
CalcKillCountDamage:
    lui $a1, %hi(currentAttack)
    lw $a1, %lo(currentAttack)($a1)
    nop
    lw $a0, 0x208($a1)
    nop
    slti $v0, $a0, 0x3
    beq $v0, $zero, .L800AE360
     addu $v1, $zero, $zero
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E60)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F5E60)($at)
    nop
    lhu $v1, 0x24($v0)
.L800AE360:
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jr $ra
     sw $v0, 0x214($a1)

# @routine battle 800AE378 CalcMateriaCountDamage
# WHAT IT DOES: Rule: 1111 points for every materia the target wears.
# HOW: Counts the eight places of the weapon and of the armour.
# Entry: nothing. Exit: nothing.
.section .text.CalcMateriaCountDamage, "ax", @progbits
.globl CalcMateriaCountDamage
CalcMateriaCountDamage:
    lui $v0, %hi(currentAttack)
    lw $v0, %lo(currentAttack)($v0)
    nop
    lw $v1, 0x208($v0)
    nop
    slti $v0, $v1, 0x3
    beq $v0, $zero, .L800AE3FC
     addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    addiu $a2, $zero, -0x1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E60)
    addu $at, $at, $v0
    lw $v1, %lo(D_800F5E60)($at)
.L800AE3C0:
    nop
    lw $v0, 0x40($v1)
    nop
    beq $v0, $a2, .L800AE3D8
     nop
    addiu $a0, $a0, 0x1
.L800AE3D8:
    lw $v0, 0x60($v1)
    nop
    beq $v0, $a2, .L800AE3EC
     nop
    addiu $a0, $a0, 0x1
.L800AE3EC:
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x8
    bne $v0, $zero, .L800AE3C0
     addiu $v1, $v1, 0x4
.L800AE3FC:
    sll $v0, $a0, 3
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $v1, %hi(currentAttack)
    lw $v1, %lo(currentAttack)($v1)
    subu $v0, $v0, $a0
    jr $ra
     sw $v0, 0x214($v1)
